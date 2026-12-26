/* CRSF output for ELRSHOP (replaces the servo PWM outputs). Included by elrs_follow.h.
 *
 * One "RC channels packed" frame is sent for every RC packet received. Nothing is sent while
 * the link is lost, so the flight controller detects the failsafe itself.
 * Wire CRSF_TX_PIN to the RX pad of a flight controller UART. */
#include "driver/uart.h"

#define CRSF_TX_PIN 1      /* pin "1" of the Waveshare ESP32-S3-Zero */
#define CRSF_BAUD   420000
#define CRSF_UART   UART_NUM_1

static bool crsf_ready;

static bool crsf_begin(void) {
    if (crsf_ready) return true;
    if (!burst_gpio_claim(CRSF_TX_PIN)) return false;
    const uart_config_t config = {
        .baud_rate = CRSF_BAUD,
        .data_bits = UART_DATA_8_BITS,
        .parity = UART_PARITY_DISABLE,
        .stop_bits = UART_STOP_BITS_1,
        .flow_ctrl = UART_HW_FLOWCTRL_DISABLE,
        .source_clk = UART_SCLK_DEFAULT,
    };
    /* TX only; the driver still wants an RX buffer larger than the FIFO. */
    crsf_ready = uart_driver_install(CRSF_UART, 256, 0, 0, NULL, 0) == ESP_OK &&
                 uart_param_config(CRSF_UART, &config) == ESP_OK &&
                 uart_set_pin(CRSF_UART, CRSF_TX_PIN, UART_PIN_NO_CHANGE, UART_PIN_NO_CHANGE,
                              UART_PIN_NO_CHANGE) == ESP_OK;
    return crsf_ready;
}

/* Channel values arrive as pulse lengths in us; zero means not received yet. */
static void crsf_packet(const uint16_t us[ELRS_CHANNELS]) {
    uint8_t frame[26] = {0xC8, 24, 0x16}; /* address, length, frame type */
    uint32_t bits = 0;
    unsigned count = 0, at = 3;
    for (unsigned i = 0; i < 16; i++) {
        unsigned value = 992;               /* centre */
        const unsigned from = i == 13 ? 4 : i; /* like ELRS 4, channel 14 repeats the arm state */
        if (from < ELRS_CHANNELS && us[from])
            value = ((unsigned)(us[from] - 988) * (1811 - 172) + 512) / 1024 + 172;
        bits |= (uint32_t)value << count;
        count += 11;
        while (count >= 8) {
            frame[at++] = (uint8_t)bits;
            bits >>= 8;
            count -= 8;
        }
    }
    uint8_t crc = 0; /* CRC8 DVB-S2 over type and payload */
    for (unsigned i = 2; i < 25; i++) {
        crc ^= frame[i];
        for (unsigned b = 0; b < 8; b++) crc = (uint8_t)(crc & 0x80 ? crc << 1 ^ 0xD5 : crc << 1);
    }
    frame[25] = crc;
    /* Goes straight into the hardware FIFO, which sends it while captures mask interrupts. */
    (void)uart_tx_chars(CRSF_UART, (const char *)frame, sizeof(frame));
}

/* ExpressLRS 4.x flight link rules on 2.4 GHz: packet CRC and hop sequence. Portable C. */
#pragma once

#include <stdbool.h>
#include <stdint.h>

#define ELRS_HOPS         240
#define ELRS_SYNC_CHANNEL 40
#define ELRS_CHANNELS     12

/* uid is bytes 2 to 5 of the binding UID. Channel n is at 2400.4 + n MHz. */
void elrs_hop_sequence(const uint8_t uid[4], uint8_t sequence[ELRS_HOPS]);
/* CRC check. Every packet but a sync packet is keyed with the packet counter (nonce). */
bool elrs_check(const uint8_t data[8], const uint8_t uid[4], uint8_t nonce);
/* Pulse lengths in us from an RC packet, as an ExpressLRS receiver computes them. A packet holds
 * channels 1 to 5 (5 is the arm state) and at most one other, which depends on the nonce in Wide
 * switch mode. The rest of us[] keeps its values. */
void elrs_channels(const uint8_t data[8], uint8_t nonce, bool hybrid, uint16_t us[ELRS_CHANNELS]);
/* The same in CRSF units, 172 to 1811. They are never 0. */
void elrs_channels_crsf(const uint8_t data[8], uint8_t nonce, bool hybrid, uint16_t crsf[ELRS_CHANNELS]);
/* Makes the telemetry packet with link statistics for the given packet counter: link quality in
 * percent, signal strength as a positive number of dB below 1 mW, signal to noise ratio. */
void elrs_link_stats(uint8_t data[8], const uint8_t uid[4], uint8_t nonce, unsigned quality,
                     unsigned weakness_dbm, int snr_db);

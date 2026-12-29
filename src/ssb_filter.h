// SPDX-License-Identifier: MIT
#ifndef SSB_FILTER_H
#define SSB_FILTER_H

enum { SSB_SAMPLE_RATE = 16000, SSB_TAPS = 2049 };
typedef enum { SSB_USB, SSB_LSB } SsbSideband;
typedef enum { SSB_HIGH_4000, SSB_HIGH_5000, SSB_HIGH_6000 } SsbProfile;
typedef struct { float i, q; } SsbIQ;
typedef struct {
    SsbIQ taps[SSB_TAPS], delay[SSB_TAPS];
    unsigned head;
} SsbFilter;

/* Initialize one instance per path. Lower edge 50 Hz, group delay 64 ms. */
void ssb_init(SsbFilter *state, SsbProfile profile, SsbSideband side);
SsbIQ ssb_transmit(SsbFilter *state, float sample);
float ssb_receive(SsbFilter *state, SsbIQ sample);
#endif

// SPDX-License-Identifier: MIT
#include "ssb_filter.h"
#include <math.h>

void ssb_init(SsbFilter *state, SsbProfile profile, SsbSideband side)
{
    const int mid = SSB_TAPS / 2;
    const double pi = acos(-1.0);
    const double upper = profile == SSB_HIGH_6000 ? 6000 :
                         profile == SSB_HIGH_5000 ? 5000 : 4000;
    *state = (SsbFilter){0};
    state->taps[mid].i = (float)((upper - 50) / SSB_SAMPLE_RATE);
    /* Integrate the complex passband and mirror the positive lags. */
    for (int lag = 1; lag <= mid; ++lag) {
        double phase = 2 * pi * lag / SSB_SAMPLE_RATE;
        double cosine = cos(pi * lag / mid);
        double blackman = 0.34 + cosine * (0.5 + 0.16 * cosine);
        double scale = blackman / (2 * pi * lag);
        float real = (float)(scale * (sin(upper * phase) - sin(50 * phase)));
        float imag = (float)(scale * (cos(50 * phase) - cos(upper * phase)));
        if (side == SSB_LSB) imag = -imag;
        state->taps[mid + lag] = (SsbIQ){real, imag};
        state->taps[mid - lag] = (SsbIQ){real, -imag};
    }
}

static SsbIQ filter_sample(SsbFilter *state, SsbIQ sample)
{
    state->head = state->head ? state->head - 1 : SSB_TAPS - 1;
    state->delay[state->head] = sample;
    unsigned pos = state->head;
    double real = 0, imag = 0;
    for (unsigned tap = 0; tap < SSB_TAPS; ++tap) {
        SsbIQ value = state->delay[pos];
        SsbIQ weight = state->taps[tap];
        real += value.i * weight.i - value.q * weight.q;
        imag += value.q * weight.i + value.i * weight.q;
        if (++pos == SSB_TAPS) pos = 0;
    }
    return (SsbIQ){(float)real, (float)imag};
}

SsbIQ ssb_transmit(SsbFilter *state, float sample)
{
    return filter_sample(state, (SsbIQ){2 * sample, 0});
}

float ssb_receive(SsbFilter *state, SsbIQ sample)
{
    return filter_sample(state, sample).i;
}

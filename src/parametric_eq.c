// SPDX-License-Identifier: MIT
#include "parametric_eq.h"
#include <math.h>

bool eq_init(ParametricEq *eq, unsigned rate, unsigned count)
{
    if (!eq || rate < 12000 || rate > 192000 || (count != 5 && count != 10))
        return false;
    *eq = (ParametricEq){.rate = rate, .count = count};
    return true;
}

bool eq_set(ParametricEq *eq, unsigned index, double hz, double db, double q)
{
    if (!eq || index >= eq->count || !isfinite(hz) || !isfinite(db) ||
        !isfinite(q) || hz < 40 || hz > 6000 || hz >= eq->rate / 2.0 ||
        fabs(db) > 18 || q < 0.05 || q > 10)
        return false;

    /* Bilinear transform of a peaking section, prewarped at its center. */
    double k = tan(acos(-1.0) * hz / eq->rate);
    double amplitude = pow(10.0, db / 40);
    double pole = k / (q * amplitude);
    double zero = k * amplitude / q;
    double base = 1 + k * k;
    double scale = 1 / (base + pole);
    double middle = 2 * (k * k - 1) * scale;
    eq->bands[index] = (EqBand){
        .numerator = {(base + zero) * scale, middle, (base - zero) * scale},
        .denominator = {middle, (base - pole) * scale},
        .active = db != 0
    };
    return true;
}

void eq_bypass(ParametricEq *eq, bool bypass)
{
    if (eq->bypass == bypass) return;
    eq->bypass = bypass;
    for (unsigned i = 0; i < eq->count; ++i) {
        EqBand *band = &eq->bands[i];
        band->input[0] = band->input[1] = 0;
        band->output[0] = band->output[1] = 0;
    }
}

double eq_process(ParametricEq *eq, double sample)
{
    if (eq->bypass) return sample;
    for (unsigned i = 0; i < eq->count; ++i) {
        EqBand *band = &eq->bands[i];
        if (!band->active) continue;
        double result = sample * band->numerator[0];
        for (unsigned j = 0; j < 2; ++j)
            result += band->input[j] * band->numerator[j + 1]
                    - band->output[j] * band->denominator[j];
        band->input[1] = band->input[0];
        band->output[1] = band->output[0];
        band->input[0] = sample;
        band->output[0] = result;
        sample = result;
    }
    return sample;
}

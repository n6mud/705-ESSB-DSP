// SPDX-License-Identifier: MIT
#ifndef PARAMETRIC_EQ_H
#define PARAMETRIC_EQ_H
#include <stdbool.h>

typedef struct {
    double numerator[3], denominator[2];
    double input[2], output[2];
    bool active;
} EqBand;

typedef struct {
    unsigned rate, count;
    EqBand bands[10];
    bool bypass;
} ParametricEq;

/* Start flat. Use a separate instance per channel and edit between blocks. */
bool eq_init(ParametricEq *eq, unsigned rate, unsigned count);
/* Zero-based index. Gain is in dB, Q is dimensionless. Invalid edits leave
   the previous settings intact. Successful edits reset that band's history. */
bool eq_set(ParametricEq *eq, unsigned index, double hz, double db, double q);
void eq_bypass(ParametricEq *eq, bool bypass);
double eq_process(ParametricEq *eq, double sample);
#endif

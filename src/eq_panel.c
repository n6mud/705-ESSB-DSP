// SPDX-License-Identifier: MIT
#include "eq_panel.h"
#include <math.h>

static double limit(double value, double low, double high)
{
    return fmax(low, fmin(high, value));
}

static double ceiling_hz(const EqPanel *panel)
{
    return panel->dsp.rate == 12000 ? 5999 : 6000;
}

bool panel_bands(EqPanel *panel, unsigned count)
{
    if (count == panel->dsp.count) return true;
    bool bypass = panel->dsp.bypass;
    if (!eq_init(&panel->dsp, panel->dsp.rate, count)) return false;
    panel->selected = 0;
    for (unsigned i = 0; i < count; ++i) {
        PanelSetting band = panel->profiles[count == 10][i];
        eq_set(&panel->dsp, i, band.hz, band.db, band.q);
    }
    panel_bypass(panel, bypass);
    return true;
}

bool panel_init(EqPanel *panel, unsigned rate)
{
    if (!panel || rate < 12000 || rate > 192000) return false;
    *panel = (EqPanel){0};
    panel->dsp.rate = rate;
    const double centers[] = {60, 100, 160, 250, 400, 630, 1000, 1600, 2800, 4800};
    for (unsigned i = 0; i < 10; ++i) {
        panel->profiles[1][i] = (PanelSetting){centers[i], 0, 1};
        if (i % 2) panel->profiles[0][i / 2] = panel->profiles[1][i];
    }
    return panel_bands(panel, 10);
}

double panel_read(const EqPanel *panel, unsigned index, PanelField field)
{
    if (index >= panel->dsp.count) return NAN;
    PanelSetting band = panel->profiles[panel->dsp.count == 10][index];
    switch (field) {
    case PANEL_BAND: return panel->selected;
    case PANEL_HZ: return band.hz;
    case PANEL_DB: return band.db;
    case PANEL_Q: return band.q;
    default: return NAN;
    }
}

bool panel_set(EqPanel *panel, PanelField field, double value)
{
    if (!isfinite(value)) return false;
    unsigned i = panel->selected;
    PanelSetting *slot = &panel->profiles[panel->dsp.count == 10][i];
    PanelSetting next = *slot;
    switch (field) {
    case PANEL_BAND:
        panel->selected = (unsigned)limit(round(value), 0, panel->dsp.count - 1);
        return true;
    case PANEL_HZ: next.hz = limit(round(value), 40, ceiling_hz(panel)); break;
    case PANEL_DB: next.db = round(limit(value, -18, 18) * 2) / 2; break;
    case PANEL_Q: next.q = round(limit(value, .05, 10) * 20) / 20; break;
    default: return false;
    }
    if (next.hz == slot->hz && next.db == slot->db && next.q == slot->q)
        return true;
    if (!eq_set(&panel->dsp, i, next.hz, next.db, next.q)) return false;
    *slot = next;
    return true;
}

void panel_turn(EqPanel *panel, PanelField field, int steps)
{
    double increment = field == PANEL_DB ? .5 : field == PANEL_Q ? .05 : 1;
    panel_set(panel, field, panel_read(panel, panel->selected, field) + steps * increment);
}

void panel_drag(EqPanel *panel, double x, double y)
{
    if (!isfinite(x) || !isfinite(y)) return;
    panel_set(panel, PANEL_HZ, 40 * pow(150, limit(x, 0, 1)));
    panel_set(panel, PANEL_DB, 18 - 36 * limit(y, 0, 1));
}

void panel_bypass(EqPanel *panel, bool bypass)
{
    eq_bypass(&panel->dsp, bypass);
}

/* Evaluate each section on the unit circle without touching audio history. */
double panel_response(const EqPanel *panel, double hz)
{
    if (panel->dsp.bypass) return 0;
    double angle = 2 * acos(-1.0) * hz / panel->dsp.rate;
    double c = cos(angle), s = sin(angle), db = 0;
    for (unsigned i = 0; i < panel->dsp.count; ++i) {
        const EqBand *band = &panel->dsp.bands[i];
        if (!band->active) continue;
        const double *b = band->numerator, *a = band->denominator;
        double top = hypot((b[0] + b[2]) * c + b[1], (b[0] - b[2]) * s);
        double bottom = hypot((1 + a[1]) * c + a[0], (1 - a[1]) * s);
        db += 20 * log10(top / bottom);
    }
    return db;
}

// SPDX-License-Identifier: MIT
#ifndef EQ_PANEL_H
#define EQ_PANEL_H
#include "parametric_eq.h"

typedef enum { PANEL_BAND, PANEL_HZ, PANEL_DB, PANEL_Q } PanelField;
typedef struct { double hz, db, q; } PanelSetting;
typedef struct {
    ParametricEq dsp;
    PanelSetting profiles[2][10];
    unsigned selected;
} EqPanel;

bool panel_init(EqPanel *panel, unsigned rate);
bool panel_bands(EqPanel *panel, unsigned count);
double panel_read(const EqPanel *panel, unsigned index, PanelField field);
bool panel_set(EqPanel *panel, PanelField field, double value);
void panel_turn(EqPanel *panel, PanelField field, int steps);
/* Normalized plot coordinates, origin top left. Drag the selected band. */
void panel_drag(EqPanel *panel, double x, double y);
double panel_response(const EqPanel *panel, double hz);
void panel_bypass(EqPanel *panel, bool bypass);
#endif

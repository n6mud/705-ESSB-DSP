// SPDX-License-Identifier: MIT
#include "eq_panel.h"

static EqPanel panel;
EqPanel *start(void)
{
    panel_init(&panel, 48000);
    return &panel;
}

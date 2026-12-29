// SPDX-License-Identifier: MIT
#include "eq_panel.h"
#include <math.h>
#include <stdio.h>

#define CHECK(expr) do { if (!(expr)) { fprintf(stderr, "Failed: %s\n", #expr); return 1; } } while (0)

int main(void)
{
    EqPanel panel;
    CHECK(panel_init(&panel, 48000));
    panel_turn(&panel, PANEL_BAND, 20);
    CHECK(panel.selected == 9);
    panel_turn(&panel, PANEL_DB, 12);
    panel_turn(&panel, PANEL_Q, 3);
    CHECK(panel_read(&panel, 9, PANEL_Q) == 1.15);
    CHECK(panel_set(&panel, PANEL_HZ, 1000));

    double power = 0;
    for (int i = 0; i < 4800; ++i) {
        double out = eq_process(&panel.dsp, sin(acos(-1.0) * i / 24));
        if (i >= 2400) power += out * out;
    }
    double measured = 10 * log10(power / 1200);
    CHECK(fabs(measured - 6) < 1e-6);
    CHECK(fabs(panel_response(&panel, 1000) - measured) < 1e-6);
    panel_bypass(&panel, true);
    CHECK(panel_response(&panel, 1000) == 0);
    CHECK(eq_process(&panel.dsp, .5) == .5);
    CHECK(panel_bands(&panel, 5));
    CHECK(panel.dsp.bypass && panel.selected == 0);
    panel_drag(&panel, 0, 1);
    CHECK(panel_read(&panel, 0, PANEL_HZ) == 40);
    CHECK(panel_read(&panel, 0, PANEL_DB) == -18);
    CHECK(panel_bands(&panel, 10));
    CHECK(panel_read(&panel, 9, PANEL_DB) == 6);
    CHECK(panel_init(&panel, 12000));
    panel_drag(&panel, 1, 0);
    CHECK(panel_read(&panel, 0, PANEL_HZ) == 5999);
    CHECK(panel_read(&panel, 0, PANEL_DB) == 18);
    puts("EQ panel tests passed");
    return 0;
}

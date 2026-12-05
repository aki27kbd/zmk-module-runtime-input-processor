/* SPDX-License-Identifier: MIT */
#include <assert.h>
#include <stdio.h>
#include "temp_layer_typing_guard.h"

static unsigned checks;
#define CHECK(x) do { assert(x); checks++; } while (0)

int main(void) {
    struct temp_layer_typing_guard s = {0};
    CHECK(temp_layer_typing_allows(&s, 1000, 600, 50, 0));
    temp_layer_typing_edge(&s, false, true, 1000);
    CHECK(s.held == 1);
    CHECK(!temp_layer_typing_allows(&s, 10000, 600, 50, 1000));
    /* Duplicate notifications must not strand the keyboard in held state. */
    temp_layer_typing_edge(&s, true, true, 10010);
    CHECK(s.held == 1);
    temp_layer_typing_edge(&s, true, false, 10020);
    CHECK(s.held == 0);
    for (int delay = 0; delay < 600; delay++) {
        CHECK(!temp_layer_typing_allows(&s, 10020 + delay, 600, 50, 1000));
    }
    CHECK(temp_layer_typing_allows(&s, 10620, 600, 50, 1000));
    /* A longer Studio setting still wins over the firmware minimum. */
    CHECK(!temp_layer_typing_allows(&s, 11019, 600, 1000, 1000));
    CHECK(temp_layer_typing_allows(&s, 11020, 600, 1000, 1000));
    /* Two held positions, including a mouse binding with no keycode event. */
    temp_layer_typing_edge(&s, false, true, 12000);
    temp_layer_typing_edge(&s, false, true, 12010);
    temp_layer_typing_edge(&s, true, false, 12020);
    CHECK(s.held == 1);
    CHECK(!temp_layer_typing_allows(&s, 14000, 600, 50, 1000));
    temp_layer_typing_edge(&s, true, false, 14010);
    CHECK(!temp_layer_typing_allows(&s, 14609, 600, 50, 1000));
    CHECK(temp_layer_typing_allows(&s, 14610, 600, 50, 1000));
    /* Rechecking queued work after a new physical edge must reject it. */
    temp_layer_typing_edge(&s, false, true, 14611);
    CHECK(!temp_layer_typing_allows(&s, 14612, 600, 50, 1000));
    /* Zero opts out of the new policy and retains the original idle check. */
    CHECK(temp_layer_typing_allows(&s, 14612, 0, 50, 1000));
    CHECK(!temp_layer_typing_allows(&s, 14612, 0, 50, 14600));
    printf("TEMP_LAYER_TYPING_GUARD_PASS assertions=%u\n", checks);
    return 0;
}

/* SPDX-License-Identifier: MIT */
#pragma once
#include <stdbool.h>
#include <stdint.h>

struct temp_layer_typing_guard {
    bool seen;
    unsigned held;
    int64_t last_activity;
};

/* Call under the caller's lock, with the previous physical position state. */
static inline void temp_layer_typing_edge(struct temp_layer_typing_guard *s,
                                         bool was_down, bool down, int64_t now) {
    if (!was_down && down) { s->held++; }
    if (was_down && !down && s->held) { s->held--; }
    s->seen = true;
    s->last_activity = now;
}

static inline bool temp_layer_typing_allows(const struct temp_layer_typing_guard *s,
                                            int64_t now, uint32_t minimum_idle_ms,
                                            uint32_t configured_idle_ms,
                                            int64_t last_keypress) {
    if (last_keypress && now - last_keypress < configured_idle_ms) { return false; }
    if (!minimum_idle_ms) { return true; }
    uint32_t idle = minimum_idle_ms > configured_idle_ms ? minimum_idle_ms : configured_idle_ms;
    return s->held == 0 && (!s->seen || now - s->last_activity >= idle);
}

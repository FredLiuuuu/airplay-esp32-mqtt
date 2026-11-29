// SPDX-FileCopyrightText: 2026 airplay-esp32 contributors
// SPDX-License-Identifier: GPL-3.0-or-later

#pragma once

#include <stddef.h>
#include <stdint.h>

/**
 * Write a short, log-safe summary of an RTSP request body into out:
 * "<len> B" followed by its printable ASCII runs of 3 or more characters
 * (the key and string names of a binary plist), separated by '|'.
 * Never writes past out_size and always NUL-terminates (out_size > 0).
 * Returns the number of characters written, excluding the NUL.
 */
size_t rtsp_body_summary(const uint8_t *body, size_t body_len, char *out,
                         size_t out_size);

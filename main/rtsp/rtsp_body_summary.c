// SPDX-FileCopyrightText: 2026 airplay-esp32 contributors
// SPDX-License-Identifier: GPL-3.0-or-later

#include "rtsp_body_summary.h"

#include <stdio.h>

#define MIN_RUN 3

static int printable(uint8_t c) {
  return c >= 0x20 && c < 0x7f && c != '|';
}

size_t rtsp_body_summary(const uint8_t *body, size_t body_len, char *out,
                         size_t out_size) {
  if (!out || out_size == 0) {
    return 0;
  }
  int n = snprintf(out, out_size, "%zu B", body ? body_len : (size_t)0);
  size_t pos = (n < 0) ? 0 : (size_t)n;
  if (pos >= out_size) {
    pos = out_size - 1;
    out[pos] = '\0';
    return pos;
  }
  if (!body) {
    return pos;
  }

  char sep = ' ';
  size_t i = 0;
  while (i < body_len && pos + 1 < out_size) {
    if (!printable(body[i])) {
      i++;
      continue;
    }
    size_t start = i;
    while (i < body_len && printable(body[i])) {
      i++;
    }
    if (i - start < MIN_RUN) {
      continue;
    }
    out[pos++] = sep;
    sep = '|';
    for (size_t k = start; k < i && pos + 1 < out_size; k++) {
      out[pos++] = (char)body[k];
    }
  }
  out[pos] = '\0';
  return pos;
}

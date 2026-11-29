// SPDX-FileCopyrightText: 2026 airplay-esp32 contributors
// SPDX-License-Identifier: GPL-3.0-or-later

#include "rtsp_body_summary.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static int failures;

static void expect(const char *name, const uint8_t *body, size_t len,
                   size_t out_size, const char *want) {
  char out[256];
  memset(out, 'X', sizeof(out));
  size_t n = rtsp_body_summary(body, len, out, out_size);
  int ok = strcmp(out, want) == 0 && n == strlen(want);
  // nothing may be written past out_size
  for (size_t k = out_size; k < sizeof(out); k++) {
    ok = ok && out[k] == 'X';
  }
  if (!ok) {
    fprintf(stderr, "FAIL %s: got \"%s\" (%zu), want \"%s\"\n", name, out, n,
            want);
    failures++;
  }
}

int main(void) {
  // bplist-shaped body: printable runs of >= 3 chars survive, binary and
  // short runs are dropped.
  static const uint8_t plist[] = {
      'b',  'p',  'l', 'i', 's', 't', '0', '0',  0xd1, 0x01, 0x02, 0x5f,
      0x10, 0x15, 'l', 'o', 'u', 'd', 'n', 'e',  's',  's',  0x09, 'o',
      'n',  0x08, 'v', 'a', 'l', 'u', 'e', 0x00, 0x23, 0xc0, 0x10};
  expect("plist", plist, sizeof(plist), 200, "35 B bplist00|loudness|value");

  expect("empty", (const uint8_t *)"", 0, 200, "0 B");
  expect("null body", NULL, 5, 200, "0 B");

  // '|' in the body must not fake a separator
  static const uint8_t pipe[] = {'a', 'b', 'c', '|', 'd', 'e', 'f'};
  expect("pipe", pipe, sizeof(pipe), 200, "7 B abc|def");

  // truncation: never past out_size, always terminated
  expect("trunc", plist, sizeof(plist), 12, "35 B bplist");
  expect("tiny", plist, sizeof(plist), 3, "35");
  expect("one", plist, sizeof(plist), 1, "");

  // all binary
  static const uint8_t bin[] = {0x00, 0x01, 0xff, 0x80, 0x7f};
  expect("binary", bin, sizeof(bin), 200, "5 B");

  if (failures) {
    fprintf(stderr, "%d failure(s)\n", failures);
    return EXIT_FAILURE;
  }
  puts("rtsp_body_summary: all tests passed");
  return 0;
}

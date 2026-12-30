/**
 * @file test-elf-image.c
 * @brief Unit tests for unw_elf_image
 */
/*
 * This file is part of libunwind - a platform-independent unwind library.
 *   Copyright 2026 Stephen M. Webb <stephen.webb@bregmasoft.ca>
 *
 * Permission is hereby granted, free of charge, to any person obtaining a copy
 * of this software and associated documentation files (the "Software"), to
 * deal in the Software without restriction, including without limitation the
 * rights to use, copy, modify, merge, publish, distribute, sublicense, and/or
 * sell copies of the Software, and to permit persons to whom the Software is
 * furnished to do so, subject to the following conditions:
 *
 * The above copyright notice and this permission notice shall be included in
 * all copies or substantial portions of the Software.
 *
 * THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
 * IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
 * FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
 * AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
 * LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING
 * FROM, OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS
 * IN THE SOFTWARE.
 */
#include "unw_test.h"

#include "unw_elf_image.h"

/* Case 1.1.2 from-file: file not found */
static void
test_map_from_file_not_found ()
{
  unw_elf_image_t ei = {NULL, 0 };
  bool result = unw_elf_image_map_from_file ("/not_a_directory/no_such_file", &ei);

  UNW_TEST_ASSERT (result == false, "unexpected result: %d", result);
  UNW_TEST_ASSERT (ei.addr == NULL && ei.size == 0, "ELF image unexpectedly changed");
}

/* Case 1.1.3 from-file: file found, error while loading */
static void
test_map_from_file_error_loading ()
{
  unw_elf_image_t ei = {NULL, 0 };
  UNW_TEST_CHECK(false, "Test needs to be written.");
}

/* Case 1.1.4 from-file: file found, not an ELF file */
static void
test_map_from_file_not_elf ()
{
  static const char *target_file = "test-elf-image-target114";
  unw_elf_image_t ei = {NULL, 0 };
  bool result = unw_elf_image_map_from_file (target_file, &ei);

  UNW_TEST_CHECK(result == false, "Unexpected PASS loading '%s'.", target_file);
}

/* Case 1.1.5 from-file: file found, ELF magic but header is truncated */
static void
test_map_from_file_header_truncated ()
{
  static const char *target_file = "test-elf-image-target114";
  unw_elf_image_t ei = {NULL, 0 };
  bool result = unw_elf_image_map_from_file (target_file, &ei);

  UNW_TEST_CHECK(result == false, "Unexpected PASS loading '%s'.", target_file);
}

/* Test `unw_elf_image_map_from_file()` */
static void
test_map_from_file ()
{
  test_map_from_file_not_found ();
  test_map_from_file_error_loading ();
  test_map_from_file_not_elf ();
  test_map_from_file_header_truncated ();
}

/* --------------------- */

/* Case 1.1.2 from-file: file not found */
static void
test_map_from_address_span_bad_address ()
{
  unw_elf_image_t ei = {NULL, 0 };
  UNW_TEST_CHECK(false, "Test needs to be written.");
}

/* Test `unw_elf_image_map_from_address_span()` */
static void
test_map_from_address_span ()
{
  test_map_from_address_span_bad_address ();
}

/* --------------------- */

/* Test `unw_elf_image_iterate_phdr()` */
static void
test_iterate_over_phdrs ()
{
  UNW_TEST_CHECK(false, "Test needs to be written.");
}

/* --------------------- */

/* Test `unw_elf_image_iterate_phdr()` */
static void
test_iterate_over_shdrs ()
{
  UNW_TEST_CHECK(false, "Test needs to be written.");
}

/* --------------------- */

int main (int argc, char *argv[])
{
  test_map_from_file ();
  test_map_from_address_span ();

  test_iterate_over_phdrs ();
  test_iterate_over_shdrs ();

  return UNW_TEST_EXIT_PASS;
}

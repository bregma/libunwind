/**
 * @file unw_elf_image.h
 * @brief Internal ELF image wrapper.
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
#ifndef include_unw_elf_image_h
#define include_unw_elf_image_h

#include "libunwind_i.h"

typedef unsigned char *unw_addr_t;

/**
 * Storgae for an in-memory ELF image,
 *
 * This structure tracks a memory span holding an ELF image.
 */
typedef struct unw_elf_image
{
  unw_addr_t  addr;
  size_t      size;
} unw_elf_image_t;


bool unw_elf_image_map_from_file (const char *path, unw_elf_image_t *ei);
bool unw_elf_image_map_from_address_span (unw_addr_space_t as, unw_addr_t addr, size_t size, unw_elf_image_t *ei);
bool unw_elf_image_unmap (unw_elf_image_t *ei);

int unw_elf_image_iterate_phdr(int (*callback)(Elf_W(Phdr) *, void *arg), void* arg);
int unw_elf_image_iterate_shdr(int (*callback)(Elf_W(Shdr) *, void *arg), void* arg);

#endif /* include_unw_elf_image_h */

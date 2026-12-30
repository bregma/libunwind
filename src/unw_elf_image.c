/**
 * @file unw_elf_image.c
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
#include "unw_elf_image.h"

#define UNW_ELF_HEADER_MIN_SIZE sizeof (Elf_W (Ehdr))

/**
 * Check an elf image for minimum sanity.
 * @param[in] ei  Pointer to an ELF image.
 *
 * @returns true if the ELF image is minimally valid, false otherwise.
 *
 * The definition of "minimal validity: is that the image is that it starts
 * with the required ELF magic, has the required ELF version, and is at least
 * as large as an ELF header.
 */
static bool
_elf_image_is_valid (const unw_elf_image_t *ei)
{
  if (ei->size < UNW_ELF_HEADER_MIN_SIZE)
    {
      return 0;
    }

  return (memcmp (ei->addr, ELFMAG, SELFMAG) == 0
          && ((uint8_t *)ei->addr)[EI_CLASS] == UNW_ELF_CLASS
          && ((uint8_t *)ei->addr)[EI_VERSION] == EV_CURRENT);
}

/**
 * Loads an ELF image from a named file.
 * @param[out]  Pointer to an elf image to receive the loaded data.
 * @param[in]   Path of file to load.
 *
 * @returns true on success, false otherwise.
 *
 * On success, the ELF image is loaded in memory.
 *
 * On error, the contents of `ei` remain unchanged.
 */
bool
unw_elf_image_map_from_file (const char *path, unw_elf_image_t *ei)
{
  int fd = open (path, O_RDONLY | O_CLOEXEC);
  if (fd < 0)
    {
      return false;
    }

  struct stat stat;
  if (fstat (fd, &stat) < 0)
    {
      close (fd);
      return false;
    }

  unw_elf_image_t new_ei = { NULL, stat.st_size };
  new_ei.addr = mmap (NULL, new_ei.size, PROT_READ, MAP_PRIVATE, fd, 0);
  close (fd);
  if (new_ei.addr == MAP_FAILED)
    {
      return false;
    }

  if (!_elf_image_is_valid (&new_ei))
    {
      munmap (new_ei.addr, new_ei.size);
      return false;
    }

  *ei = new_ei;
  return true;
}

bool
unw_elf_image_map_from_address_span (unw_addr_space_t as, unw_addr_t addr, size_t size, unw_elf_image_t *ei)
{
  return false;
}

bool
unw_elf_image_unmap (unw_elf_image_t *ei)
{
  return false;
}

int
unw_elf_image_iterate_phdr(int (*callback)(Elf_W(Phdr) *, void *arg), void* arg)
{
  return 0;
}

int
unw_elf_image_iterate_dhdr(int (*callback)(Elf_W(Shdr) *, void *arg), void* arg)
{
  return 0;
}



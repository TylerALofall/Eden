/* NOTE 101 - THE TUNNEL MAP v1.2 | KCT LIB | WORKFLOW 1 copy of glibc 2.44 stdlib/stdc_count_ones_ull.c, modified to pass our compiler; the original is REFUSED (kct/workflow/WORKFLOW_stdc_count_ones.txt) */
/* Count ones for unsigned long long int.
   Copyright (C) 2024-2026 Free Software Foundation, Inc.
   This file is part of the GNU C Library.

   The GNU C Library is free software; you can redistribute it and/or
   modify it under the terms of the GNU Lesser General Public
   License as published by the Free Software Foundation; either
   version 2.1 of the License, or (at your option) any later version.

   The GNU C Library is distributed in the hope that it will be useful,
   but WITHOUT ANY WARRANTY; without even the implied warranty of
   MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the GNU
   Lesser General Public License for more details.

   You should have received a copy of the GNU Lesser General Public
   License along with the GNU C Library; if not, see
   <https://www.gnu.org/licenses/>.  */

/* Modified by the KCT lineage (Kimi, Claude, Tyler), 2026-11-19: the #include of stdbit.h removed (nothing is needed); the name written plainly instead of (NAME); the type unsigned long long int written as unsigned long (64 bits on this machine; our compiler has no long long); the body counts the one bits itself instead of calling the stdbit.h macro of the same name.  */

unsigned int
stdc_count_ones_ull (unsigned long x)
{
  unsigned int n;
  n = 0;
  while (x != 0)
    {
      n = n + (x & 1);
      x = x >> 1;
    }
  return n;
}

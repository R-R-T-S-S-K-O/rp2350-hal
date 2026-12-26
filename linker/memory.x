/*
 * SPDX-License-Identifier: MPL-2.0
 *
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at https://mozilla.org/MPL/2.0/.
 */

MEMORY
{
  FLASH : ORIGIN = 0x10000000, LENGTH = 4096K
  SRAM0 : ORIGIN = 0x21000000, LENGTH = 64K
  SRAM1 : ORIGIN = 0x21010000, LENGTH = 64K
  SRAM2 : ORIGIN = 0x21020000, LENGTH = 64K
  SRAM3 : ORIGIN = 0x21030000, LENGTH = 64K
  SRAM4 : ORIGIN = 0x21040000, LENGTH = 64K
  SRAM5 : ORIGIN = 0x21050000, LENGTH = 64K
  SRAM6 : ORIGIN = 0x21060000, LENGTH = 64K
  SRAM7 : ORIGIN = 0x21070000, LENGTH = 64K
  SRAM8 : ORIGIN = 0x20080000, LENGTH = 4K
  SRAM9 : ORIGIN = 0x20081000, LENGTH = 4K

  UART0 : ORIGIN = 0x40070000, LENGTH = 64K
  UART1 : ORIGIN = 0x40078000, LENGTH = 64K
}

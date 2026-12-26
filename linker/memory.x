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
  SRAM0 : ORIGIN = 0x20000000, LENGTH = 64K
  SRAM1 : ORIGIN = 0x20010000, LENGTH = 64K
  SRAM2 : ORIGIN = 0x20020000, LENGTH = 64K
  SRAM3 : ORIGIN = 0x20030000, LENGTH = 64K
  SRAM4 : ORIGIN = 0x20040000, LENGTH = 64K
  SRAM5 : ORIGIN = 0x20050000, LENGTH = 64K
  SRAM6 : ORIGIN = 0x20060000, LENGTH = 64K
  SRAM7 : ORIGIN = 0x20070000, LENGTH = 64K
  SRAM8 : ORIGIN = 0x20080000, LENGTH = 4K
  SRAM9 : ORIGIN = 0x20081000, LENGTH = 4K
}

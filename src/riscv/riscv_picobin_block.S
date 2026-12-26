/*
 * SPDX-License-Identifier: MPL-2.0
 *
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at https://mozilla.org/MPL/2.0/.
 */

.section .picobin_block, "a"
.global _picobin_block
.balign 32

.equ PICOBIN_BLOCK_MARKER_START, 0xffffded3
.equ PICOBIN_BLOCK_MARKER_END,   0xab123579

_picobin_block:
    .word PICOBIN_BLOCK_MARKER_START

    .byte  0x42
    .byte  0x01
    .hword 0x1101

    .byte  0x44
    .byte  0x03
    .hword 0x00
    .word  _start
    .word  _stack_top

    .byte  0xff
    .hword (_picobin_block_end - _picobin_block - 16) / 4
    .byte  0x00

    .word  0

    .word  PICOBIN_BLOCK_MARKER_END
_picobin_block_end:
.size _picobin_block, . - _picobin_block

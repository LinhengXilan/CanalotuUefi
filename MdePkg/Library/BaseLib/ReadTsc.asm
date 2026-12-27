; @file Library/BaseLib/ReadTsc.cpp
; @author LinhengXilan
; @version 0.0.0.10
; @date 2026-12-27
;
; @Brief AsmReadTsc function
; 
; @copyright Copyright (c) 2006, Intel Corporation. All rights reserved.<BR>
;            Copyright (c) 2026 LinhengXilan.
;            SPDX-License-Identifier: BSD-2-Clause-Patent


; UINT64 EFIAPI AsmReadTsc();
global AsmReadTsc

[section .text]
AsmReadTsc:
	rdtsc
	shl		rdx, 0x20
	or		rax, rdx
	ret
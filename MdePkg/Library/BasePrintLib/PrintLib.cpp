/**
 * @file Library/BasePrintLib/PrintLib.cpp
 * @author LinhengXilan
 * @version 0.0.0.2
 * @date 2026-12-5
 *
 * @brief 基础打印库实例实现。
 *
 * @copyright Copyright (c) 2006 - 2018, Intel Corporation. All rights reserved.<BR>
 *            Copyright (c) 2026 LinhengXilan.
 */

#include "PrintLibInternal.h"

CONSTEXPR VOID ASSERT_UNICODE_BUFFER(CONST VOID* Buffer) { ASSERT((reinterpret_cast<UINTN>(Buffer) & 0x01) == 0); }

UINTN EFIAPI UnicodeVSPrint(OUT CHAR16* StartOfBuffer, IN UINTN BufferSize, IN CONST CHAR16* FormatString, IN VA_LIST Marker)
{
	ASSERT_UNICODE_BUFFER(StartOfBuffer);
	ASSERT_UNICODE_BUFFER(FormatString);
	return BasePrintLibSPrintMarker(reinterpret_cast<CHAR8*>(StartOfBuffer), BufferSize >> 1, FORMAT_UNICODE | OUTPUT_UNICODE, (CHAR8*)FormatString, Marker, NULL);
}
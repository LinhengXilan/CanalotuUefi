/**
 * @file Library/BasePrintLib/PrintLib.cpp
 * @author LinhengXilan
 * @version 0.0.0.8
 * @date 2026-12-13
 *
 * @brief 基础打印库实例实现。
 *
 * @copyright Copyright (c) 2006 - 2018, Intel Corporation. All rights reserved.<BR>
 *            Copyright (c) 2026 LinhengXilan.
 */

#include "PrintLibInternal.h"

constexpr VOID ASSERT_UNICODE_BUFFER(const VOID* Buffer) { ASSERT((reinterpret_cast<UINTN>(Buffer) & 0x01) == 0); }

UINTN EFIAPI UnicodeVSPrint(OUT CHAR16* StartOfBuffer, IN UINTN BufferSize, IN const CHAR16* FormatString, IN VA_LIST Marker)
{
	ASSERT_UNICODE_BUFFER(StartOfBuffer);
	ASSERT_UNICODE_BUFFER(FormatString);
	return BasePrintLibSPrintMarker(reinterpret_cast<CHAR8*>(StartOfBuffer), BufferSize >> 1, FORMAT_UNICODE | OUTPUT_UNICODE, (CHAR8*)FormatString, Marker, NULL);
}
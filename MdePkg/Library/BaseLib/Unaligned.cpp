/** 
 * @file Library/BaseLib/Unaligned.cpp
 * @author LinhengXilan
 * @version 0.0.0.8
 * @date 2026-12-13
 * 
 * @brief BaseLib的非对齐访问函数。
 *
 * @copyright Copyright (c) 2006 - 2010, Intel Corporation. All rights reserved.<BR>
 *            Copyright (c) 2026 LinhengXilan.
 *            SPDX-License-Identifier: BSD-2-Clause-Patent
 */

#include "BaseLibInternals.h"

#pragma pack(1)
union MISALIGNED
{
	UINT16 Val16;
	UINT32 Val32;
	UINT64 Val64;
};
#pragma pack()

UINT16 EFIAPI ReadUnaligned16(IN const VOID* Buffer)
{
	ASSERT(Buffer != NULL);
	return static_cast<const MISALIGNED*>(Buffer)->Val16;
}

UINT32 EFIAPI ReadUnaligned32(IN const VOID* Buffer)
{
	ASSERT(Buffer != NULL);
	return static_cast<const MISALIGNED*>(Buffer)->Val32;
}
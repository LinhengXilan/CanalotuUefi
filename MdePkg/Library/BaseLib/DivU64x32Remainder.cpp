/**
 * @file Library/BaseLib/DivU64x32Remainder.cpp
 * @author LinhengXilan
 * @version 0.0.0.2
 * @date 2026-12-5
 *
 * @brief 数学辅助函数。
 *
 * @copyright Copyright (c) 2006 - 2008, Intel Corporation. All rights reserved.<BR>
 *            Copyright (c) 2026 LinhengXilan.
 *            SPDX-License-Identifier: BSD-2-Clause-Patent
 */

#include "BaseLibInternals.h"

UINT64 EFIAPI DivU64x32Remainder(IN UINT64 Dividend, IN UINT32 Divisor, OUT UINT32* Remainder OPTIONAL)
{
	ASSERT(Divisor != 0);
	return InternalMathDivRemU64x32(Dividend, Divisor, Remainder);
}
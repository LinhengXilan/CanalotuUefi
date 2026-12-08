/**
 * @file Library/BaseLib/Math64.cpp
 * @author LinhengXilan
 * @version 0.0.0.6
 * @date 2026-12-8
 * 
 * @brief 需要编译器提供64位算术支持的数学辅助函数。
 *
 * @copyright Copyright (c) 2006 - 2010, Intel Corporation. All rights reserved.<BR>
 *            Copyright (c) 2026 LinhengXilan.
 *            SPDX-License-Identifier: BSD-2-Clause-Patent
 */

#include "BaseLibInternals.h"

UINT64 EFIAPI InternalMathDivRemU64x32(IN UINT64 Dividend, IN UINT32 Divisor, OUT UINT32* Remainder OPTIONAL)
{
    if (Remainder != NULL)
    {
        *Remainder = static_cast<UINT32>(Dividend % Divisor);
    }
    return Dividend / Divisor;
}
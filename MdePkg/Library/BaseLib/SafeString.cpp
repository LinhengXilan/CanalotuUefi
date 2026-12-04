/**
 * @file Library/BaseLib/SafeString.cpp
 * @author LinhengXilan
 * @version 0.0.0.2
 * @date 2026-12-5
 * 
 * @brief 安全字符串函数。
 *
 * @copyright Copyright (c) 2014 - 2019, Intel Corporation. All rights reserved.<BR>
 *            Copyright (c) 2026 LinhengXilan.
 *            SPDX-License-Identifier: BSD-2-Clause-Patent
 */

#include "BaseLibInternals.h"

UINTN EFIAPI StrnLenS(IN CONST CHAR16* String, IN UINTN MaxSize)
{
    ASSERT((reinterpret_cast<UINTN>(String) & BIT0) == 0);
    // 如果String为空指针或MaxSize为0，则StrnLenS函数返回0。
    if (String == NULL || MaxSize == 0)
    {
        return 0;
    }
    // 否则，StrnLenS函数返回终止空字符之前的字符数。
    // 如果String的前MaxSize个字符中没有空字符，则StrnLenS返回MaxSize。
    // StrnLenS最多只访问String的前MaxSize个字符。
    UINTN Length = 0;
    while (String[Length] != 0)
    {
        if (Length >= MaxSize - 1)
        {
            return MaxSize;
        }
        Length++;
    }
    return Length;
}

UINTN EFIAPI AsciiStrnLenS(IN CONST CHAR8* String, IN UINTN MaxSize)
{
    // 如果String为空指针或MaxSize为0，则AsciiStrnLenS函数返回0。
    if (String == NULL || MaxSize == 0) {
        return 0;
    }
    // 否则，AsciiStrnLenS函数返回终止空字符之前的字符数。
    // 如果String的前MaxSize个字符中没有空字符，则AsciiStrnLenS返回MaxSize。
    // AsciiStrnLenS最多只访问String的前MaxSize个字符。
    UINTN Length = 0;
    while (String[Length] != 0)
    {
        if (Length >= MaxSize - 1)
        {
            return MaxSize;
        }
        Length++;
    }
    return Length;
}
/**
 * @file ProcessorBind.h
 * @author LinhengXilan
 * @version 0.0.0.1
 * @date 2026-11-29
 *
 * @brief 处理器或编译器的特定定义和x64（Intel 64, AMD64）类型。
 *
 * @copyright Copyright (c) 2006 - 2019, Intel Corporation. All rights reserved.<BR>
 *            Copyright (c) 2026 LinhengXilan.
 *            SPDX-License-Identifier: BSD-2-Clause-Patent
 */

#ifndef __PROCESSORBIND_H__
#define __PROCESSORBIND_H__

/**
 * @brief 8字节无符号值
 */
using UINT64 = unsigned long long;

/**
 * @brief 8字节有符号值
 */
using INT64 = long long;

/**
 * @brief 4字节无符号值
 */
using UINT32 = unsigned int;

/**
 * @brief 4字节有符号值
 */
using INT32 = int;

/**
 * @brief 2字节无符号值
 */
using UINT16 = unsigned short;

/**
 * @brief 2字节有符号值
 */
using INT16 = short;

/**
 * @brief 1字节无符号值
 */
using UINT8 = unsigned char;

/**
 * @brief 1字节有符号值
 */
using INT8 = signed char;

/**
 * @brief 1字节字符
 */
using CHAR8 = char;

/**
 * @brief 2字节字符。
 *  除非另有指定，所有字符串都以Unicode 2.1和ISO/IEC 10646标准定义的UTF-16编码格式存储。
 */
using CHAR16 = UINT16;

/**
 * @brief 逻辑布尔值。
 *  用1字节存储0作为FALSE或存储1作为TRUE。
 *  其他值未定义。
 */
using BOOLEAN = UINT8;

/**
 * @brief 本机宽度的无符号值。
 *  在支持的32位处理器指令上为4个字节，在支持的64位处理器指令上占用8个字节。
 */
using UINTN = UINT64;

/**
 * @brief 本机宽度的有符号值。
 *  在支持的32位处理器指令上为4个字节，在支持的64位处理器指令上占用8个字节。
 */
using INTN = INT64;

/**
 * @brief A value of native width with the highest bit set.
 */
#define MAX_BIT 0x8000000000000000ull

/**
 * @brief A value of native width with the two highest bits set.
 */
#define MAX_2_BITS  0xC000000000000000ULL

#define EFIAPI __cdecl

#endif
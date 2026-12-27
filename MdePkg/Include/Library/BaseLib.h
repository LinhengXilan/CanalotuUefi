/**
 * @file Include/Library/BaseLib.h
 * @author LinhengXilan
 * @version 0.0.0.10
 * @date 2026-12-27
 * 
 * @brief 提供字符串函数、链表函数、数学函数、同步函数、文件路径函数以及CPU架构相关函数。
 *
 * @copyright Copyright (c) 2006 - 2021, Intel Corporation. All rights reserved.<BR>
 *            Portions copyright (c) 2008 - 2009, Apple Inc. All rights reserved.<BR>
 *            Copyright (c) Microsoft Corporation.<BR>
 *            Portions Copyright (c) 2020, Hewlett Packard Enterprise Development LP. All rights reserved.<BR>
 *            Portions Copyright (c) 2022, Loongson Technology Corporation Limited. All rights reserved.<BR>
 *            Copyright (c) 2023 - 2024, Arm Limited. All rights reserved.<BR>
 *            Copyright (c) 2026 LinhengXilan.
 *            SPDX-License-Identifier: BSD-2-Clause-Patent
 */

#ifndef __LIBRARY_BASELIB_H__
#define __LIBRARY_BASELIB_H__

#include <Uefi/UefiBaseType.h>

/* vvv 字符串服务 vvv */

/**
 * @brief 返回以Null结尾的Unicode字符串的长度。\n
 *        此函数与C11中定义的strlen_s类似。
 *
 * @note 如果String未按16位边界对齐，则触发ASSERT()。
 *
 * @param [in]  String   指向以Null结尾的Unicode字符串的指针。
 * @param [in]  MaxSize  目标Unicode字符的最大数量，包括结尾的空字符。
 *
 * @retval 0        如果String为NULL。
 * @retval MaxSize  如果String的前MaxSize个字符中没有空字符。
 * @return 出现在结尾空字符之前的字符数量。
 */
UINTN EFIAPI StrnLenS(IN const CHAR16* String, IN UINTN MaxSize);

/**
 * @brief 返回以Null结尾的ASCII字符串的长度。\n
 *        此函数与C11中定义的strlen_s类似。
 *
 * @param [in]  String   指向以Null结尾的ASCII字符串的指针。
 * @param [in]  MaxSize  目标ASCII字符的最大数量，包括结尾的空字符。
 *
 * @retval 0        如果String为NULL。
 * @retval MaxSize  如果String的前MaxSize个字符中没有空字符。
 * @return 出现在结尾空字符之前的字符数量。
 */
UINTN EFIAPI AsciiStrnLenS(IN const CHAR8* String, IN UINTN MaxSize);

/**
 * @brief 将一个64位无符号整数除以一个32位无符号整数，并生成一个64位无符号结果和一个可选的32位无符号余数。\n
 *        此函数将64位无符号值Dividend除以32位无符号值Divisor，并生成64位无符号商。\n
 *        如果Remainder不为NULL，则通过Remainder返回32位无符号余数。\n
 *        此函数返回64位无符号商。
 *
 * @note 如果Divisor为0，则触发ASSERT()。
 *
 * @param [in]  Dividend   一个64位无符号值。
 * @param [in]  Divisor    一个32位无符号值。
 * @param [out] Remainder  指向一个32位无符号值的指针。此参数是可选的，可以为NULL。
 *
 * @return 返回值为Dividend / Divisor。
 */
UINT64 EFIAPI DivU64x32Remainder(IN UINT64 Dividend, IN UINT32 Divisor, OUT UINT32* Remainder OPTIONAL);

/**
 * @brief 从可能未对齐的内存中读取一个16位值。\n
 *        此函数返回Buffer所指向的16位值。\n
 *        该函数保证读操作不会产生对齐错误。
 *
 * @note 如果Buffer为NULL，则触发ASSERT()。
 *
 * @param [in] Buffer 指向可能未对齐的16位值的指针。
 *
 * @return 从Buffer读取的16位值。
 */
UINT16 EFIAPI ReadUnaligned16(IN const VOID* Buffer);

/**
 * @brief 从可能未对齐的内存中读取一个32位值。\n
 *        此函数返回Buffer所指向的32位值。\n
 *        该函数保证读操作不会产生对齐错误。
 *
 * @note 如果Buffer为NULL，则触发ASSERT()。
 *
 * @param [in] Buffer 指向可能未对齐的32位值的指针。
 *
 * @return 从Buffer读取的32位值。
 */
UINT32 EFIAPI ReadUnaligned32(IN const VOID* Buffer);

/* vvv 汇编函数入口 vvv */
extern "C"
{
	/**
	 * @brief Reads the current value of Time Stamp Counter (TSC).
	 *
	 * @note Reads and returns the current value of TSC.\n
	 *       This function is only available on IA-32 and x64.
	 *
	 * @return The current value of TSC
	 *
	 */
	UINT64 EFIAPI AsmReadTsc();
}

#endif
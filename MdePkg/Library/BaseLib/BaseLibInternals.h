/**
 * @file Library/BaseLib/BaseLibInternals.h
 * @author LinhengXilan
 * @version 0.0.0.6
 * @date 2026-12-8
 * 
 * @brief BaseLib中内部函数的声明。
 *
 * @copyright Copyright (c) 2006 - 2019, Intel Corporation. All rights reserved.<BR>
 *            Copyright (c) 2026 LinhengXilan.
 *            SPDX-License-Identifier: BSD-2-Clause-Patent
 */

#ifndef _BASELIB_BASELIBINTERNALS_H_
#define _BASELIB_BASELIBINTERNALS_H_

#include <Base.h>
#include <Library/DebugLib.h>

/**
 * @brief 将64位无符号整数除以32位无符号整数，并生成64位无符号结果和可选的32位无符号余数。\n
 *        本函数将64位无符号值Dividend除以32位无符号值Divisor，并生成64位无符号商。\n
 *        如果Remainder不为NULL，则在该参数中返回32位无符号余数。\n
 *        本函数返回64位无符号商。
 *
 * @param [in]            Dividend  64位无符号值。
 * @param [in]            Divisor   32位无符号值。
 * @param [out, optional] Remainder 指向32位无符号值的指针。此参数为可选参数，可以为NULL。
 *
 * @return 返回Dividend / Divisor。
 */
UINT64 EFIAPI InternalMathDivRemU64x32(IN UINT64 Dividend, IN UINT32  Divisor, OUT UINT32* Remainder OPTIONAL);

#endif
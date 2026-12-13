/**
 * @file Library/BasePrintLib/PrintLibInternal.h
 * @author LinhengXilan
 * @version 0.0.0.8
 * @date 2026-12-13
 *
 * @brief 基础打印库实例的内部函数定义。
 *
 * @copyright Copyright (c) 2006 - 2018, Intel Corporation. All rights reserved.<BR>
 *            Copyright (c) 2026 LinhengXilan.
 *            SPDX-License-Identifier: BSD-2-Clause-Patent
 */

#ifndef _BASEPRINTLIB_PRINTLIBINTERNAL_H_
#define _BASEPRINTLIB_PRINTLIBINTERNAL_H_

#include <Base.h>
#include <Library/PrintLib.h>
#include <Library/DebugLib.h>
#include <Library/CanalotuPcdLib.h>
#include <Library/BaseLib.h>

/**
 * @brief 打印原语。
 */
constexpr UINTN PREFIX_SIGN         = BIT1;
constexpr UINTN PREFIX_BLANK        = BIT2;
constexpr UINTN LONG_TYPE           = BIT4;
constexpr UINTN OUTPUT_UNICODE      = BIT6;
constexpr UINTN FORMAT_UNICODE      = BIT8;
constexpr UINTN PAD_TO_WIDTH        = BIT9;
constexpr UINTN ARGUMENT_UNICODE    = BIT10;
constexpr UINTN PRECISION           = BIT11;
constexpr UINTN ARGUMENT_REVERSED   = BIT12;
constexpr UINTN COUNT_ONLY_NO_PRINT = BIT13;
constexpr UINTN UNSIGNED_TYPE       = BIT14;

/**
 * @struct TIME（时间结构体）
 *
 * @brief 记录日期和时间信息。
 */
struct TIME
{
    UINT16 Year;
    UINT8 Month;
    UINT8 Day;
    UINT8 Hour;
    UINT8 Minute;
    UINT8 Second;
    UINT8 Pad1;
    UINT32 Nanosecond;
    INT16 TimeZone;
    UINT8 Daylight;
    UINT8 Pad2;
};

/**
 * @brief 将数字转换为Buffer中的字符串的内部函数。\n
 *        打印工作函数，把十进制或十六进制数字转换为Buffer中的ASCII字符串。
 *
 * @param [in, out] Buffer 用于存放Value的ASCII字符串的位置。
 * @param [in]      Value  要转换为Buffer中十进制或十六进制字符串的值。
 * @param [in]      Radix  数值的基数。
 *
 * @return 指向已用ASCII字符串填充的缓冲区末尾的指针。
 */
CHAR8* BasePrintLibValueToString(IN OUT CHAR8* Buffer, IN INT64 Value, IN UINTN Radix);

/**
 * @brief 基于以Null结尾的格式字符串和可变参数列表，在输出缓冲区中生成以Null结尾的字符串的工作函数。\n
 *        VSPrint函数，用于处理格式并将结果放入Buffer。\n
 *        由于使用了VA_LIST，本例程允许可变参数例程嵌套。\n
 *        因此这是主要的打印工作例程。
 *
 * @param [out] StartOfBuffer 用于存放对Format解析结果的字符缓冲区。
 * @param [in]  BufferSize    要放入缓冲区的最大字符数。\n
 *                            零表示不限制。
 * @param [in]  Flags         初始标志值。\n
 *                            只能设置FORMAT_UNICODE和OUTPUT_UNICODE。
 * @param [in]  FormatString  以Null结尾的格式字符串。
 * @param [in]  ...           可变参数列表。
 *
 * @return 打印的字符数。
 */
UINTN EFIAPI BasePrintLibSPrint(OUT CHAR8* StartOfBuffer, IN UINTN BufferSize, IN UINTN Flags, IN const CHAR8* FormatString, ...);

/**
 * @brief 将字符放入Buffer的内部函数。\n
 *        将ASCII或Unicode字符放入Buffer的内部函数。
 *
 * @param [out] Buffer    用于存放Unicode或ASCII字符串的缓冲区。
 * @param [in]  EndBuffer 输入Buffer的末尾。不会在该位置之后放置任何字符。
 * @param [in]  Length    要放入Buffer的字符数。（负值表示不填充缓冲区。）
 * @param [in]  Character 要放入Buffer的字符。
 * @param [in]  Increment Buffer中字符的步进值。
 *
 * @return 填充了输入Character的Buffer。
 */
CHAR8* BasePrintLibFillBuffer(OUT CHAR8* Buffer, IN CHAR8* EndBuffer, IN INTN Length, IN UINTN Character, IN INTN Increment);

/**
 * @brief 基于以Null结尾的格式字符串和VA_LIST参数列表，在输出缓冲区中生成以Null结尾的字符串的工作函数。\n
 *        VSPrint函数，用于处理格式并将结果放入Buffer。\n
 *        由于使用了VA_LIST，本例程允许可变参数例程嵌套。\n
 *        因此这是主要的打印工作例程。
 *
 * @note 如果Flags中设置了COUNT_ONLY_NO_PRINT，则根本不会修改Buffer。
 *
 * @param [out]          Buffer         用于存放对Format解析结果的字符缓冲区。
 * @param [in]           BufferSize     要放入缓冲区的最大字符数。
 * @param [in]           Flags          初始标志值。\n
 *                                      只能设置FORMAT_UNICODE、OUTPUT_UNICODE和COUNT_ONLY_NO_PRINT。
 * @param [in]           Format         以Null结尾的格式字符串。
 * @param [in, optional] VaListMarker   在处理Format时使用的VA_LIST风格可变参数列表。
 * @param [in, optional] BaseListMarker 在处理Format时使用的BASE_LIST风格可变参数列表。
 *
 * @return 打印的字符数，不包括Null终止符。\n
 *         如果设置了COUNT_ONLY_NO_PRINT，返回值相同，但不修改Buffer。
 */
UINTN BasePrintLibSPrintMarker(OUT CHAR8* Buffer, IN UINTN BufferSize, IN UINTN Flags, IN const CHAR8* Format, IN VA_LIST VaListMarker OPTIONAL, IN BASE_LIST BaseListMarker OPTIONAL);

#endif
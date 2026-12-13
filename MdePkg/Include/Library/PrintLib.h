/**
 * @file Include/Library/PrintLib.h
 * @author LinhengXilan
 * @version 0.0.0.8
 * @date 2026-12-13
 *
 * @brief 提供将格式化字符串打印到缓冲区的服务。\n
 *        支持Unicode与ASCII字符串的所有组合。
 *
 * @copyright Copyright (c) 2006 - 2018, Intel Corporation. All rights reserved.<BR>
 *            Copyright (c) 2026 LinhengXilan.
 *            SPDX-License-Identifier: BSD-2-Clause-Patent
 *
 * @note 打印库函数提供了一种生成格式化输出字符串的简单方法。\n
 *       许多输出函数使用格式字符串来描述如何格式化可变参数的输出。\n
 *       格式字符串由普通文本和参数描述符组成。\n
 *       普通文本与参数描述符的混合方式没有任何限制。\n
 *       必须对格式字符串的内容执行以下行尾（EOL）转换：\n
 *           - '\\r' 转换为 '\\r'\n
 *           - '\\r\\n' 转换为 '\\r\\n'\n
 *           - '\\n' 转换为 '\\r\\n'\n
 *           - '\\n\\r' 转换为 '\\r\\n'\n
 *
 *       这不符合sprint()的ANSI C标准。\n
 *       参数描述符的格式如下所述。\n
 *       某些格式类型遵循sprint()的ANSI C标准，另一些则不遵循。\n
 *       下面说明这些例外情况。\n
 *           格式：%[flags][width][.precision]type\n
 *
 *       [flags]（标志）：\n
 *         - -\n
 *             字段左对齐。\n
 *             如果未指定该标志，则字段右对齐。\n
 *         - space（空格）\n
 *             在数字前添加一个空格字符。仅对X、x和d类型有效。\n
 *         - +\n
 *             在数字前添加一个加号字符。仅对X、x和d类型有效。\n
 *             如果同时指定了space和 +，则忽略space。\n
 *         - 0\n
 *             在数字左侧用0字符填充。\n
 *             仅对X、x和d类型有效。\n
 *         - ,\n
 *             在数字的每3位数字之间插入一个逗号。\n
 *             仅对d类型有效。\n
 *             如果同时指定了0，则忽略0。\n
 *         - L, l\n
 *             被打印的数字为UINT64大小。\n
 *             仅对X、x和d类型有效。\n
 *             如果未指定该标志，则被打印的数字为int大小。\n
 *         - 注意：所有无效标志均被忽略。\n
 *
 *       [width]（宽度）：\n
 *         - *\n
 *             字段宽度由参数列表中的一个UINTN参数指定。\n
 *         - number（数字）\n
 *             以十进制值指定的数字表示字段的宽度。\n
 *         - 注意：如果未指定 [width]，则假定字段宽度为0。\n
 *
 *       [.precision]（精度）：\n
 *         - *\n
 *             字段精度由参数列表中的一个UINTN参数指定。\n
 *         - number（数字）\n
 *             以十进制值指定的数字表示字段的精度。\n
 *         - 注意：如果未指定 [.precision]，则假定精度为0。\n
 *
 *       type（类型）：\n
 *         - %\n
 *             打印一个 %%。\n
 *         - c\n
 *             参数为一个Unicode字符。\n
 *             只要确保参数的位8..15置为0，也可以使用该类型打印ASCII字符。\n
 *         - x\n
 *             参数为一个无符号十六进制数。\n
 *             使用的字符为0..9和A..F。\n
 *             如果未指定 'L' 标志，则假定参数为int大小。\n
 *             这不符合ANSI C。\n
 *         - X\n
 *             参数为一个无符号十六进制数，且数字用零填充。\n
 *             这等效于格式字符串 "0x"。\n
 *             如果未指定 'L' 标志，则假定参数为int大小。\n
 *             这不符合ANSI C。\n
 *         - d\n
 *             参数为一个有符号十进制数。\n
 *             如果未指定 'L' 标志，则假定参数为int大小。\n
 *         - u\n
 *             参数为一个无符号十进制数。\n
 *             如果未指定 'L' 标志，则假定参数为int大小。\n
 *         - p\n
 *             参数为一个 (VOID *)类型的指针，以无符号十六进制数形式打印。\n
 *             使用的字符为0..9和A..F。\n
 *         - a\n
 *             参数为一个指向ASCII字符串的指针。\n
 *             这不符合ANSI C。\n
 *         - S, s\n
 *             参数为一个指向Unicode字符串的指针。\n
 *             这不符合ANSI C。\n
 *         - g\n
 *             参数为一个指向GUID结构的指针。\n
 *             GUID按XXXXXXXX-XXXX-XXXX-XXXX-XXXXXXXXXXXX格式打印。\n
 *             这不符合ANSI C。\n
 *         - t\n
 *             参数为一个指向EFI_TIME结构的指针。\n
 *             时间和日期按 "mm/dd/yyyy hh:mm" 格式打印，其中mm为补零的月份，dd为补零的日，yyyy为补零的年份，hh为补零的小时，mm为补零的分钟。\n
 *             这不符合ANSI C。\n
 *         - r\n
 *             参数为一个RETURN_STATUS值。\n
 *             该值按下表转换为字符串。\n
 *             这不符合ANSI C。\n
 *               - RETURN_SUCCESS映射为 "Success"\n
 *               - RETURN_LOAD_ERROR映射为 "Load Error"\n
 *               - RETURN_INVALID_PARAMETER映射为 "Invalid Parameter"\n
 *               - RETURN_UNSUPPORTED映射为 "Unsupported"\n
 *               - RETURN_BAD_BUFFER_SIZE映射为 "Bad Buffer Size"\n
 *               - RETURN_BUFFER_TOO_SMALL映射为 "Buffer Too Small"\n
 *               - RETURN_NOT_READY映射为 "Not Ready"\n
 *               - RETURN_DEVICE_ERROR映射为 "Device Error"\n
 *               - RETURN_WRITE_PROTECTED映射为 "Write Protected"\n
 *               - RETURN_OUT_OF_RESOURCES映射为 "Out of Resources"\n
 *               - RETURN_VOLUME_CORRUPTED映射为 "Volume Corrupt"\n
 *               - RETURN_VOLUME_FULL映射为 "Volume Full"\n
 *               - RETURN_NO_MEDIA映射为 "No Media"\n
 *               - RETURN_MEDIA_CHANGED映射为 "Media changed"\n
 *               - RETURN_NOT_FOUND映射为 "Not Found"\n
 *               - RETURN_ACCESS_DENIED映射为 "Access Denied"\n
 *               - RETURN_NO_RESPONSE映射为 "No Response"\n
 *               - RETURN_NO_MAPPING映射为 "No mapping"\n
 *               - RETURN_TIMEOUT映射为 "Time out"\n
 *               - RETURN_NOT_STARTED映射为 "Not started"\n
 *               - RETURN_ALREADY_STARTED映射为 "Already started"\n
 *               - RETURN_ABORTED映射为 "Aborted"\n
 *               - RETURN_ICMP_ERROR映射为 "ICMP Error"\n
 *               - RETURN_TFTP_ERROR映射为 "TFTP Error"\n
 *               - RETURN_PROTOCOL_ERROR映射为 "Protocol Error"\n
 *               - RETURN_WARN_UNKNOWN_GLYPH映射为 "Warning Unknown Glyph"\n
 *               - RETURN_WARN_DELETE_FAILURE映射为 "Warning Delete Failure"\n
 *               - RETURN_WARN_WRITE_FAILURE映射为 "Warning Write Failure"\n
 *               - RETURN_WARN_BUFFER_TOO_SMALL映射为 "Warning Buffer Too Small"
 */

#ifndef __LIBRARY_PRINTLIB_H__
#define __LIBRARY_PRINTLIB_H__

#include <Uefi/UefiBaseType.h>

/**
 * @brief 定义编码十进制、十六进制、GUID或TIME值并包含NULL终止符所需的最大字符数。
 *
 * @note 十进制字符串最大长度   = 28\n
 *       示例："-9,223,372,036,854,775,808"\n
 *       十六进制字符串最大长度 = 17\n
 *       示例："FFFFFFFFFFFFFFFF"\n
 *       GUID最大长度          = 37\n
 *       示例："00000000-0000-0000-0000-000000000000"\n
 *       TIME最大长度          = 18\n
 *       示例："12/12/2006  12:12"
 */
constexpr UINT8 MAXIMUM_VALUE_CHARACTERS = 38;

/**
 * @brief UnicodeValueToString()和AsciiValueToString()中使用的标志位掩码值。
 */
constexpr UINTN LEFT_JUSTIFY = 0x01;
constexpr UINTN COMMA_TYPE   = 0x08;
constexpr UINTN PREFIX_ZERO  = 0x20;
constexpr UINTN RADIX_HEX    = 0x80;

/**
 * @brief 根据以NULL结尾的Unicode格式字符串和VA_LIST参数列表，在输出缓冲区中生成以NULL结尾的Unicode字符串。\n
 *        本函数类似于C11中定义的vsnprintf_s。\n
 *        在由StartOfBuffer和BufferSize指定的输出缓冲区中生成以NULL结尾的Unicode字符串。\n
 *        该Unicode字符串通过解析由FormatString指定的格式字符串生成。\n
 *        根据格式字符串的内容，从由Marker指定的可变参数列表中提取参数。\n
 *        返回生成的输出缓冲区中的Unicode字符数，不包括NULL终止符。
 *
 * @note 如果StartOfBuffer未按16位边界对齐，则触发ASSERT()。\n
 *       如果FormatString未按16位边界对齐，则触发ASSERT()。\n
 *       如果BufferSize > 1且StartOfBuffer为NULL，则触发ASSERT()。\n
 *       此外，输出缓冲区保持不变，并返回0。\n
 *       如果BufferSize > 1且FormatString为NULL，则触发ASSERT()。\n
 *       此外，输出缓冲区保持不变，并返回0。\n
 *       如果PcdMaximumUnicodeStringLength不为零，且BufferSize > (PcdMaximumUnicodeStringLength * sizeof (CHAR16) + 1)，则触发ASSERT()。\n
 *       此外，输出缓冲区保持不变，并返回0。\n
 *       如果PcdMaximumUnicodeStringLength不为零，且FormatString包含的Unicode字符数（不包括NULL终止符）超过PcdMaximumUnicodeStringLength，则触发ASSERT()。\n
 *       此外，输出缓冲区保持不变，并返回0。\n
 *       如果BufferSize为0或1，则输出缓冲区保持不变，并返回0。
 *
 * @param [out] StartOfBuffer 指向用于存放所生成的以NULL结尾的Unicode字符串的输出缓冲区。
 * @param [in]  BufferSize    由StartOfBuffer指定的输出缓冲区的大小（以字节为单位）。
 * @param [in]  FormatString  以NULL结尾的Unicode格式字符串。
 * @param [in]  Marker        用于可变参数列表的VA_LIST标记。
 *
 * @return 返回生成的输出缓冲区中的Unicode字符数，不包括NULL终止符。
 */
UINTN EFIAPI UnicodeVSPrint(OUT CHAR16* StartOfBuffer, IN UINTN BufferSize, IN const CHAR16* FormatString, IN VA_LIST Marker);

#endif
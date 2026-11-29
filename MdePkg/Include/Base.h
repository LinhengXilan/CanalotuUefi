/**
 * @file Base.h
 * @author LinhengXilan
 * @version 0.0.0.1
 * @date 2026-11-29
 * 
 * @brief MdePkg中base类型模块的根包含文件。
 *        这是任何base类型模块的包含文件。
 *        base模块只使用通过这个包含文件定义的类型并且能轻松移植到X64环境。
 *        MdePkg中有一组的基础库，可用于实现基础模块。
 *  
 * @copyright Copyright (c) 2006 - 2021, Intel Corporation. All rights reserved.<BR>
 *            Portions copyright (c) 2008 - 2009, Apple Inc. All rights reserved.<BR>
 *            Copyright (c) 2026 LinhengXilan.
 *            SPDX-License-Identifier: BSD-2-Clause-Patent
 */

#ifndef __BASE_H__
#define __BASE_H__

#include <ProcessorBind.h>

/**
 * @brief
 *  包含唯一标识符值的128位缓冲区。
 *  除非另有说明，否则按64位边界对齐。
 */
struct GUID
{
	UINT32 Data1;
	UINT16 Data2;
	UINT16 Data3;
	UINT8 Data4[8];
};

/**
 * @brief 所有执行阶段通用的状态码。
 */
using RETURN_STATUS = UINTN;

/**
 * @brief 基准是只读的。
 */
#define CONST const

/**
 * @brief 基准的作用域为当前文件或函数。
 */
#define STATIC static

/**
 * @brief 表达式的值可在编译期计算
 */
#define CONSTEXPR constexpr

/**
 * @brief 未声明类型。
 */
using VOID = void;

/**
 * @brief 将数据传递给函数。
 */
#define IN

/**
 * @brief 函数返回了数据。
 */
#define OUT

/**
 * @brief 将参数传递给函数是可选的，如果未提供值，则传递NULL。
 */
#define OPTIONAL

/**
 * @brief 生成一个最高位被置位的RETURN_STATUS错误码。
 *
 * @param [in] StatusCode 要转换为错误码的状态码值。
 *                        必须在0x00000000..0x7FFFFFFF范围内。
 *
 * @return 将StatusCode的最高位置位后得到的值。
 */
CONSTEXPR RETURN_STATUS ENCODE_ERROR(CONST UINT64 StatusCode) { return MAX_BIT | StatusCode; }

/**
 * @brief 生成一个最高位被清零的RETURN_STATUS警告码。
 *
 * @param [in] StatusCode 要转换为警告码的状态码值。
 *                        必须在0x00000000..0x7FFFFFFF范围内。
 *
 * @return StatusCode的最高位被清零后的值。
 */
CONSTEXPR RETURN_STATUS ENCODE_WARNING(CONST UINT64 StatusCode) { return StatusCode; }

/**
 * @brief 判断指定的RETURN_STATUS状态码是否为错误码。
 *
 * @param [in] StatusCode 要评估的状态码值。
 *
 * @retval TRUE  StatusCode的最高位已置位。
 * @retval FALSE StatusCode的最高位已清零。
 */
CONSTEXPR BOOLEAN RETURN_ERROR(UINT64 StatusCode) { return StatusCode >= MAX_BIT; }

/**
 * @brief 操作已成功完成。
 */
CONSTEXPR RETURN_STATUS RETURN_SUCCESS = 0;

/**
 * @brief 映像加载失败。
 */
CONSTEXPR RETURN_STATUS RETURN_LOAD_ERROR = ENCODE_ERROR(1);

/**
 * @brief 参数不正确。
 */
CONSTEXPR RETURN_STATUS RETURN_INVALID_PARAMETER = ENCODE_ERROR(2);

/**
 * @brief 不支持该操作。
 */
CONSTEXPR RETURN_STATUS RETURN_UNSUPPORTED = ENCODE_ERROR(3);

/**
 * @brief 缓冲区的大小不符合请求要求。
 */
CONSTEXPR RETURN_STATUS RETURN_BAD_BUFFER_SIZE = ENCODE_ERROR(4);

/**
 * @brief 缓冲区不够大，无法容纳所请求的数据。\n
 *        发生此错误时，所需的缓冲区大小将在相应参数中返回。
 */
CONSTEXPR RETURN_STATUS RETURN_BUFFER_TOO_SMALL = ENCODE_ERROR(5);

/**
 * @brief 返回时没有待处理的数据。
 */
CONSTEXPR RETURN_STATUS RETURN_NOT_READY = ENCODE_ERROR(6);

/**
 * @brief 物理设备在尝试执行操作时报告了错误。
 */
CONSTEXPR RETURN_STATUS RETURN_DEVICE_ERROR = ENCODE_ERROR(7);

/**
 * @brief 无法写入该设备。
 */
CONSTEXPR RETURN_STATUS RETURN_WRITE_PROTECTED = ENCODE_ERROR(8);

/**
 * @brief 资源已耗尽。
 */
CONSTEXPR RETURN_STATUS RETURN_OUT_OF_RESOURCES = ENCODE_ERROR(9);

/**
 * @brief 检测到文件系统不一致，导致操作失败。
 */
CONSTEXPR RETURN_STATUS RETURN_VOLUME_CORRUPTED = ENCODE_ERROR(10);

/**
 * @brief 文件系统上没有更多空间。
 */
CONSTEXPR RETURN_STATUS RETURN_VOLUME_FULL = ENCODE_ERROR(11);

/**
 * @brief 设备中没有任何介质可用于执行操作。
 */
CONSTEXPR RETURN_STATUS RETURN_NO_MEDIA = ENCODE_ERROR(12);

/**
 * @brief 自上次访问以来，设备中的介质已发生变化。
 */
CONSTEXPR RETURN_STATUS RETURN_MEDIA_CHANGED = ENCODE_ERROR(13);

/**
 * @brief 未找到该项。
 */
CONSTEXPR RETURN_STATUS RETURN_NOT_FOUND = ENCODE_ERROR(14);

/**
 * @brief 访问被拒绝。
 */
CONSTEXPR RETURN_STATUS RETURN_ACCESS_DENIED = ENCODE_ERROR(15);

/**
 * @brief 未找到服务器，或服务器未响应该请求。
 */
CONSTEXPR RETURN_STATUS RETURN_NO_RESPONSE = ENCODE_ERROR(16);

/**
 * @brief 该设备的映射不存在。
 */
CONSTEXPR RETURN_STATUS RETURN_NO_MAPPING = ENCODE_ERROR(17);

/**
 * @brief 超时时间已过。
 */
CONSTEXPR RETURN_STATUS RETURN_TIMEOUT = ENCODE_ERROR(18);

/**
 * @brief 该协议尚未启动。
 */
CONSTEXPR RETURN_STATUS RETURN_NOT_STARTED = ENCODE_ERROR(19);

/**
 * @brief 该协议已经启动。
 */
CONSTEXPR RETURN_STATUS RETURN_ALREADY_STARTED = ENCODE_ERROR(20);

/**
 * @brief 操作已中止。
 */
CONSTEXPR RETURN_STATUS RETURN_ABORTED = ENCODE_ERROR(21);

/**
 * @brief 网络操作期间发生了ICMP错误。
 */
CONSTEXPR RETURN_STATUS RETURN_ICMP_ERROR = ENCODE_ERROR(22);

/**
 * @brief 网络操作期间发生了TFTP错误。
 */
CONSTEXPR RETURN_STATUS RETURN_TFTP_ERROR = ENCODE_ERROR(23);

/**
 * @brief 网络操作期间发生了协议错误。
 */
CONSTEXPR RETURN_STATUS RETURN_PROTOCOL_ERROR = ENCODE_ERROR(24);

/**
 * @brief 函数遇到了与调用者请求的版本不兼容的内部版本。
 */
CONSTEXPR RETURN_STATUS RETURN_INCOMPATIBLE_VERSION = ENCODE_ERROR(25);

/**
 * @brief 由于安全违规，该函数未被执行。
 */
CONSTEXPR RETURN_STATUS RETURN_SECURITY_VIOLATION = ENCODE_ERROR(26);

/**
 * @brief 检测到CRC错误。
 */
CONSTEXPR RETURN_STATUS RETURN_CRC_ERROR = ENCODE_ERROR(27);

/**
 * @brief 已到达介质的开头或结尾。
 */
CONSTEXPR RETURN_STATUS RETURN_END_OF_MEDIA = ENCODE_ERROR(28);

/**
 * @brief 已到达文件末尾。
 */
CONSTEXPR RETURN_STATUS RETURN_END_OF_FILE = ENCODE_ERROR(31);

/**
 * @brief 指定的语言无效。
 */
CONSTEXPR RETURN_STATUS RETURN_INVALID_LANGUAGE = ENCODE_ERROR(32);

/**
 * @brief 数据的安全状态未知或已受损，必须更新或替换数据以恢复有效的安全状态。
 */
CONSTEXPR RETURN_STATUS RETURN_COMPROMISED_DATA = ENCODE_ERROR(33);

/**
 *  存在地址冲突的地址分配。
 */
CONSTEXPR RETURN_STATUS RETURN_IP_ADDRESS_CONFLICT = ENCODE_ERROR(34);

/**
 * @brief 网络操作期间发生了HTTP错误。
 */
CONSTEXPR RETURN_STATUS RETURN_HTTP_ERROR = ENCODE_ERROR(35);

/**
 * @brief 字符串包含一个或多个设备无法呈现的字符，这些字符已被跳过。
 */
CONSTEXPR RETURN_STATUS RETURN_WARN_UNKNOWN_GLYPH = ENCODE_WARNING(1);

/**
 *  句柄已关闭，但文件未被删除。
 */
CONSTEXPR RETURN_STATUS RETURN_WARN_DELETE_FAILURE = ENCODE_WARNING(2);

/**
 * @brief 句柄已关闭，但文件数据未被正确刷新。
 */
CONSTEXPR RETURN_STATUS RETURN_WARN_WRITE_FAILURE = ENCODE_WARNING(3);

/**
 * @brief 结果缓冲区太小，数据已被截断为缓冲区大小。
 */
CONSTEXPR RETURN_STATUS RETURN_WARN_BUFFER_TOO_SMALL = ENCODE_WARNING(4);

/**
 * @brief 数据未在本地策略为此类数据规定的时间范围内更新。
 */
CONSTEXPR RETURN_STATUS RETURN_WARN_STALE_DATA = ENCODE_WARNING(5);

/**
 * @brief 结果缓冲区包含符合UEFI规范的文件系统。
 */
CONSTEXPR RETURN_STATUS RETURN_WARN_FILE_SYSTEM = ENCODE_WARNING(6);

/**
 * @brief 该操作将跨越系统重置进行处理。
 */
CONSTEXPR RETURN_STATUS RETURN_WARN_RESET_REQUIRED = ENCODE_WARNING(7);

#endif
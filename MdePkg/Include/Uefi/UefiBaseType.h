/**
 * @file Include/Uefi/UefiBaseType.h
 * @author LinhengXilan
 * @version 0.0.0.7
 * @date 2026-12-9
 * 
 * @brief 定义在UEFI中用到的数据类型和常量。
 * 
 * @copyright Copyright (c) 2006 - 2021, Intel Corporation. All rights reserved.<BR>
 *            Portions copyright (c) 2011 - 2016, ARM Ltd. All rights reserved.<BR>
 *            Copyright (c) 2020, Hewlett Packard Enterprise Development LP. All rights reserved.<BR>
 *            Copyright (c) 2022, Loongson Technology Corporation Limited. All rights reserved.<BR>
 *            Copyright (c) 2026 LinhengXilan.
 *            SPDX-License-Identifier: BSD-2-Clause-Patent
 */
  
#ifndef __UEFI_UEFIBASETYPE_H__
#define __UEFI_UEFIBASETYPE_H__

#include <Base.h>

/**
 * @brief 包含唯一标识符值的128位缓冲区。
 */
using EFI_GUID = GUID;

/**
 * @brief EFI API的函数返回状态。
 */
using EFI_STATUS = RETURN_STATUS;

/**
 * @brief 一组相关的接口。
 */
using EFI_HANDLE = VOID*;

/**
 * @brief 事件结构的句柄。
 */
using EFI_EVENT = VOID*;

/**
 * @brief 任务优先级。
 */
using EFI_TPL = UINTN;

/**
 * @brief 64位物理内存地址。
 */
using EFI_PHYSICAL_ADDRESS = UINT64;

/**
 * @brief 64位虚拟内存地址。
 */
using EFI_VIRTUAL_ADDRESS = UINT64;

/**
 * @brief EFI时间抽象：\n
 *        年：      1900 - 9999\n
 *        月：      1 - 12\n
 *        日：      1 - 31\n
 *        时：      0 - 23\n
 *        分：      0 - 59\n
 *        秒：      0 - 59\n
 *        纳秒：    0 - 999,999,999\n
 *        时区：    -1440到1440或2047
 */
struct EFI_TIME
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
 * @brief EFI_STATUS的枚举。
 */
constexpr EFI_STATUS EFI_SUCCESS              = RETURN_SUCCESS;
constexpr EFI_STATUS EFI_LOAD_ERROR           = RETURN_LOAD_ERROR;
constexpr EFI_STATUS EFI_INVALID_PARAMETER    = RETURN_INVALID_PARAMETER;
constexpr EFI_STATUS EFI_UNSUPPORTED          = RETURN_UNSUPPORTED;
constexpr EFI_STATUS EFI_BAD_BUFFER_SIZE      = RETURN_BAD_BUFFER_SIZE;
constexpr EFI_STATUS EFI_BUFFER_TOO_SMALL     = RETURN_BUFFER_TOO_SMALL;
constexpr EFI_STATUS EFI_NOT_READY            = RETURN_NOT_READY;
constexpr EFI_STATUS EFI_DEVICE_ERROR         = RETURN_DEVICE_ERROR;
constexpr EFI_STATUS EFI_WRITE_PROTECTED      = RETURN_WRITE_PROTECTED;
constexpr EFI_STATUS EFI_OUT_OF_RESOURCES     = RETURN_OUT_OF_RESOURCES;
constexpr EFI_STATUS EFI_VOLUME_CORRUPTED     = RETURN_VOLUME_CORRUPTED;
constexpr EFI_STATUS EFI_VOLUME_FULL          = RETURN_VOLUME_FULL;
constexpr EFI_STATUS EFI_NO_MEDIA             = RETURN_NO_MEDIA;
constexpr EFI_STATUS EFI_MEDIA_CHANGED        = RETURN_MEDIA_CHANGED;
constexpr EFI_STATUS EFI_NOT_FOUND            = RETURN_NOT_FOUND;
constexpr EFI_STATUS EFI_ACCESS_DENIED        = RETURN_ACCESS_DENIED;
constexpr EFI_STATUS EFI_NO_RESPONSE          = RETURN_NO_RESPONSE;
constexpr EFI_STATUS EFI_NO_MAPPING           = RETURN_NO_MAPPING;
constexpr EFI_STATUS EFI_TIMEOUT              = RETURN_TIMEOUT;
constexpr EFI_STATUS EFI_NOT_STARTED          = RETURN_NOT_STARTED;
constexpr EFI_STATUS EFI_ALREADY_STARTED      = RETURN_ALREADY_STARTED;
constexpr EFI_STATUS EFI_ABORTED              = RETURN_ABORTED;
constexpr EFI_STATUS EFI_ICMP_ERROR           = RETURN_ICMP_ERROR;
constexpr EFI_STATUS EFI_TFTP_ERROR           = RETURN_TFTP_ERROR;
constexpr EFI_STATUS EFI_PROTOCOL_ERROR       = RETURN_PROTOCOL_ERROR;
constexpr EFI_STATUS EFI_INCOMPATIBLE_VERSION = RETURN_INCOMPATIBLE_VERSION;
constexpr EFI_STATUS EFI_SECURITY_VIOLATION   = RETURN_SECURITY_VIOLATION;
constexpr EFI_STATUS EFI_CRC_ERROR            = RETURN_CRC_ERROR;
constexpr EFI_STATUS EFI_END_OF_MEDIA         = RETURN_END_OF_MEDIA;
constexpr EFI_STATUS EFI_END_OF_FILE          = RETURN_END_OF_FILE;
constexpr EFI_STATUS EFI_INVALID_LANGUAGE     = RETURN_INVALID_LANGUAGE;
constexpr EFI_STATUS EFI_COMPROMISED_DATA     = RETURN_COMPROMISED_DATA;
constexpr EFI_STATUS EFI_IP_ADDRESS_CONFLICT  = RETURN_IP_ADDRESS_CONFLICT;
constexpr EFI_STATUS EFI_HTTP_ERROR           = RETURN_HTTP_ERROR;

constexpr EFI_STATUS EFI_WARN_UNKNOWN_GLYPH    = RETURN_WARN_UNKNOWN_GLYPH;
constexpr EFI_STATUS EFI_WARN_DELETE_FAILURE   = RETURN_WARN_DELETE_FAILURE;
constexpr EFI_STATUS EFI_WARN_WRITE_FAILURE    = RETURN_WARN_WRITE_FAILURE;
constexpr EFI_STATUS EFI_WARN_BUFFER_TOO_SMALL = RETURN_WARN_BUFFER_TOO_SMALL;
constexpr EFI_STATUS EFI_WARN_STALE_DATA       = RETURN_WARN_STALE_DATA;
constexpr EFI_STATUS EFI_WARN_FILE_SYSTEM      = RETURN_WARN_FILE_SYSTEM;
constexpr EFI_STATUS EFI_WARN_RESET_REQUIRED   = RETURN_WARN_RESET_REQUIRED;

constexpr EFI_STATUS EFIERR(UINT64 StatusCode) { return ENCODE_ERROR(StatusCode); }
constexpr BOOLEAN EFI_ERROR(EFI_STATUS Status) { return RETURN_ERROR(Status); }

#endif
/**
 * @file Include/Guid/FileInfo.h
 * @author LinhengXilan
 * @version 0.0.0.7
 * @date 2026-12-9
 * 
 * @brief 提供一个GUID和一种数据结构，可与EFI_FILE_PROTOCOL.SetInfo()和EFI_FILE_PROTOCOL.GetInfo()配合使用，以设置或获取通用的文件信息。\n
 *        该GUID定义在UEFI规范中。
 *
 * @copyright Copyright (c) 2006 - 2018, Intel Corporation. All rights reserved.<BR>
 *            Copyright (c) 2026 LinhengXilan.
 *            SPDX-License-Identifier: BSD-2-Clause-Patent
 */

#ifndef __GUID_FILEINFO_H__
#define __GUID_FILEINFO_H__

#include <Uefi/UefiBaseType.h>
inline constexpr EFI_GUID EFI_FILE_INFO_ID = { 0x09576E92, 0x6D3F, 0x11D2,{ 0x8E, 0x39, 0x0, 0xA0, 0xC9, 0x69, 0x72, 0x3B } };

struct EFI_FILE_INFO
{
	UINT64 Size; ///< EFI_FILE_INFO结构体的大小，包括以Null结尾的FileName字符串。
	UINT64 FileSize; ///< 文件的大小（以字节为单位）。
	UINT64 PhysicalSize; ///< 该文件在文件系统卷上占用的物理空间大小。
	EFI_TIME CreateTime; ///< 文件的创建时间。
	EFI_TIME LastAccessTime; ///< 文件最后一次被访问的时间。
	EFI_TIME ModificationTime; ///< 文件内容最后一次被修改的时间。
	UINT64 Attribute; ///< 文件的属性位。
	CHAR16 FileName[1]; ///< 以Null结尾的文件名。
	                    ///< 对于根目录，该名称为空字符串。
};

inline EFI_GUID gEfiFileInfoGuid = EFI_FILE_INFO_ID;

#endif
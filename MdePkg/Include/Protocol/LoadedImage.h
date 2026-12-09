/**
 * @file Include/Protocol/LoadedImage.h
 * @author LinhengXilan
 * @version 0.0.0.7
 * @date 2026-12-9
 *
 * @brief UEFI 2.0中定义的Loaded Image协议。
 *        每个EFI驱动和应用程序在被加载时都会收到一个映像句柄。\n
 *        该映像句柄将包含一个Loaded Image协议。
 *
 * @copyright Copyright (c) 2006 - 2018, Intel Corporation. All rights reserved.<BR>
 *            Copyright (c) 2026 LinhengXilan.
 *            SPDX-License-Identifier: BSD-2-Clause-Patent
 */

#ifndef __PROTOCOL_LOADEDIMAGE_H__
#define __PROTOCOL_LOADEDIMAGE_H__

#include <Uefi.h>

inline constexpr EFI_GUID EFI_LOADED_IMAGE_PROTOCOL_GUID = { 0x5B1B31A1, 0x9562, 0x11D2,{ 0x8E, 0x3F, 0x00, 0xA0, 0xC9, 0x69, 0x72, 0x3B } };

struct EFI_LOADED_IMAGE_PROTOCOL
{
    UINT32 Revision; ///< 定义EFI_LOADED_IMAGE_PROTOCOL结构体的修订版本。\n
                     ///< 所有未来的修订版本都将向后兼容当前修订版本。
    EFI_HANDLE ParentHandle; ///< 父映像的映像句柄。如果该映像直接从固件的启动管理器加载，则为NULL。
    EFI_SYSTEM_TABLE* SystemTable; ///< 该映像的EFI系统表指针。

    /* vvv 映像的源位置 vvv */
    EFI_HANDLE DeviceHandle; ///< 从中加载该EFI映像的设备句柄。
    EFI_DEVICE_PATH_PROTOCOL* FilePath; ///< 指向DeviceHandle特有的文件路径部分的指针，该EFI映像即从此处加载。
    VOID* Reserved; ///< 保留字段。请勿使用。

    /* vvv 映像的加载选项 vvv */
    UINT32 LoadOptionsSize; ///< LoadOptions的大小（以字节为单位）。
    VOID* LoadOptions;    ///< 指向该映像二进制加载选项的指针。

    /* vvv 映像的加载位置 vvv */
    VOID* ImageBase; ///< 加载该映像的基地址。
    UINT64 ImageSize; ///< 已加载映像的大小（以字节为单位）。
    EFI_MEMORY_TYPE ImageCodeType; ///< 代码段加载时使用的内存类型。
    EFI_MEMORY_TYPE ImageDataType; ///< 数据段加载时使用的内存类型。
    EFI_IMAGE_UNLOAD Unload;
};

inline EFI_GUID gEfiLoadedImageProtocolGuid = EFI_LOADED_IMAGE_PROTOCOL_GUID;

#endif
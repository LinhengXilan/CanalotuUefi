/**
 * @file Include/Protocol/DevicePath.h
 * @author LinhengXilan
 * @version 0.0.0.7
 * @date 2026-12-9
 *
 * @brief UEFI 2.0规范中定义的设备路径协议。\n
 *        从软件的角度来看，设备路径表示通往设备的编程路径。\n
 *        该路径在每次引导之间必须保持不变，因此不能包含PCI总线号这类每次引导都会变化的内容。
 * 
 * @copyright Copyright (c) 2006 - 2018, Intel Corporation. All rights reserved.<BR>
 *            Copyright (c) 2026 LinhengXilan.
 *            SPDX-License-Identifier: BSD-2-Clause-Patent
 */

#ifndef __PROTOCOL_DEVICEPATH_H__
#define __PROTOCOL_DEVICEPATH_H__

#include <Uefi/UefiBaseType.h>

constexpr EFI_GUID EFI_DEVICE_PATH_PROTOCOL_GUID = { 0x9576e91, 0x6d3f, 0x11d2,{ 0x8e, 0x39, 0x0, 0xa0, 0xc9, 0x69, 0x72, 0x3b } };

#pragma pack(1)

/**
 * @brief 此协议可用于任何设备句柄，以获取关于物理设备或逻辑设备的通用路径/位置信息。\n
 *        如果句柄在逻辑上不对应物理设备，则该句柄不一定支持设备路径协议。\n
 *        设备路径描述了该句柄所对应设备的位置。\n
 *        设备路径的大小可由组成设备路径的各结构体确定。
 */
struct EFI_DEVICE_PATH_PROTOCOL
{
	UINT8 Type; ///< 0x01硬件设备路径。\n
                ///< 0x02 ACPI设备路径。\n
                ///< 0x03消息设备路径。\n
                ///< 0x04介质设备路径。\n
                ///< 0x05 BIOS启动规范设备路径。\n
                ///< 0x7F硬件设备路径结束。
	UINT8 SubType; ///< 随Type而异。\n
                   ///< 0xFF结束整个设备路径，或0x01结束设备路径的此实例并开始新的设备路径。
	UINT8 Length[2];///< 特定的设备路径数据。Type和SubType定义数据的类型。数据大小包含在Length中。
};

#pragma pack()

inline EFI_GUID gEfiDevicePathProtocolGuid = EFI_DEVICE_PATH_PROTOCOL_GUID;

#endif
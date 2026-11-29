/**
 * @file Protocol/DevicePath.h
 * @author LinhengXilan
 * @version 0.0.0.1
 * @date 2026-11-29
 *
 * @brief UEFI 2.0中定义的设备路径协议。
 *        从软件的角度来看，设备路径表示到设备的编程路径。
 *        路径必须从引导到引导都保持不变，因此它不能包含从引导到启动变化的PCI总线号等内容。
 * 
 * @copyright Copyright (c) 2006 - 2018, Intel Corporation. All rights reserved.<BR>
 *            Copyright (c) 2026 LinhengXilan.
 *            SPDX-License-Identifier: BSD-2-Clause-Patent
 */

#ifndef __PROTOCOL_DEVICEPATH_H__
#define __PROTOCOL_DEVICEPATH_H__

#include <Uefi/UefiBaseType.h>

#pragma pack(1)

/**
  This protocol can be used on any device handle to obtain generic path/location
  information concerning the physical device or logical device. If the handle does
  not logically map to a physical device, the handle may not necessarily support
  the device path protocol. The device path describes the location of the device
  the handle is for. The size of the Device Path can be determined from the structures
  that make up the Device Path.
**/
struct EFI_DEVICE_PATH_PROTOCOL
{
	UINT8 Type;///< 0x01 Hardware Device Path.
                    ///< 0x02 ACPI Device Path.
                    ///< 0x03 Messaging Device Path.
                    ///< 0x04 Media Device Path.
                    ///< 0x05 BIOS Boot Specification Device Path.
                    ///< 0x7F End of Hardware Device Path.
	UINT8 SubType;///< Varies by Type
                    ///< 0xFF End Entire Device Path, or
                    ///< 0x01 End This Instance of a Device Path and start a new
                    ///< Device Path.
	UINT8 Length[2];///< Specific Device Path data. Type and Sub-Type define
                      ///< type of data. Size of data is included in Length.
};

using EFI_DEVICE_PATH = EFI_DEVICE_PATH_PROTOCOL;

#pragma pack()

#endif
/** 
 * @file Include/Uefi/UefiMultiPhase.h
 * @author LinhengXilan
 * @version 0.0.0.2
 * @date 2026-12-5
 * 
 * @brief 本文件包含UEFI中引入的、将在PEI和DXE阶段使用的一些定义。
 *  
 * @copyright Copyright (c) 2006 - 2018, Intel Corporation. All rights reserved.<BR>
 *            Copyright (c) 2026 LinhengXilan.
 *            SPDX-License-Identifier: BSD-2-Clause-Patent
 */

#ifndef __UEFI_UEFIMULTIPHASE_H__
#define __UEFI_UEFIMULTIPHASE_H__

#include <Uefi/UefiBaseType.h>

struct EFI_TABLE_HEADER
{
	UINT64 Signature; ///< 一个64位的签名，用于标识其后表格的类型。
					  ///< 已为EFI系统表、EFI启动服务表和EFI运行时服务表生成了唯一签名。
	UINT32 Revision; ///< 本表所遵循的EFI规范的修订版本。
					 ///< 该字段的高16位包含主要修订值，低16位包含次要修订值。
					 ///< 次要修订值限制在00至99的范围内。
	UINT32 HeaderSize; ///< 包括EFI_TABLE_HEADER在内的整个表的大小（以字节为单位）。
	UINT32 CRC32; ///< 整个表的32位循环冗余校验码（CRC）。
				  ///< 这个值是通过将该字段设置为0，然后计算HeaderSize字节的32位循环冗余校验（CRC）来得到的。
	UINT32 Reserved; ///< 保留字段，必须设置为0。
};

enum EFI_RESET_TYPE
{
	EfiResetCold, ///< 用于触发全系统重置。这将系统内的所有电路设置为初始状态。
				  ///< 这种重置与系统操作异步，并且不考虑循环边界。
				  ///< EfiResetCold相当于系统电源重启。
	EfiResetWarm, ///< 用于触发系统范围的初始化。
				  ///< 复位成功后，处理器被置为初始状态，挂起的周期不会被破坏。
				  ///< 如果系统不支持此重置类型，则必须执行EfiResetCold。
	EfiResetShutdown, ///< 用于触发进入与ACPI G2/S5或G3状态等效的电源状态。
					  ///< 如果系统不支持此重置类型，则重新启动系统时，它应表现出EfiResetCold的属性。
	EfiResetPlatformSpecific ///< 用于触发全系统重置。
							 ///< 重置的确切类型由传递给ResetData的以NULL结尾的Unicode字符串后面的EFI_GUID定义。
							 ///< 如果平台无法识别ResetData中的EFI_GUID，则平台必须选择支持的重置类型来执行。
							 ///< 平台可以可选地记录发生的任何非正常重置的参数。
};

/**
 * @enum EFI_MEMORY_TYPE
 * 
 * @brief UEFI中引入的内存类型的枚举。
 */
enum EFI_MEMORY_TYPE : UINT32{
	EfiReservedMemoryType, ///< 未使用。
	EfiLoaderCode, ///< 已加载应用程序的代码部分。
				   ///< （注意：UEFI OS加载器属于UEFI应用程序。）
	EfiLoaderData, ///< 已加载应用程序的数据部分，同时也是应用程序分配池内存时
				   ///< 默认使用的数据分配类型。
	EfiBootServicesCode, ///< 已加载的BootServices驱动程序的代码部分。
	EfiBootServicesData, ///< 已加载的BootServices驱动程序的数据部分，以及BootServices驱动程序用于分配池内存的默认数据分配类型。
	EfiRuntimeServicesCode, ///< 已加载的运行时服务RuntimeServices驱动程序的代码部分。
	EfiRuntimeServicesData, ///< 已加载的运行时服务RuntimeServices驱动程序的数据部分，同时也是运行时服务驱动程序分配池内存时默认使用的数据分配类型。
	EfiConventionalMemory, ///< 空闲（未分配）内存。
	EfiUnusableMemory, ///< 已检测出错误的内存。
	EfiACPIReclaimMemory, ///< 存放ACPI表的内存。
	EfiACPIMemoryNVS, ///< 保留给固件使用的地址空间。
	EfiMemoryMappedIO, ///< 系统固件用来请求OS将某个内存映射I/O区域映射到虚拟地址，以便EFI运行时服务能够访问它。
	EfiMemoryMappedIOPortSpace, ///< 系统内存映射I/O区域，处理器用它把内存周期转换为I/O周期。
	EfiPalCode, ///< 固件为属于处理器的代码所保留的地址空间。
	EfiPersistentMemory, ///< 行为与EfiConventionalMemory相同的内存区域，但它同时支持字节可寻址的非易失性存储。
	EfiUnacceptedMemoryType, ///< 描述一段尚未被底层隔离架构的相应调用所接受（accept）的系统内存。
	EfiMaxMemoryType,

	/*
     * +-------------------------------------------+
     * | 0..(EfiMaxMemoryType - 1)    - 普通内存类型 |
     * +-------------------------------------------+
     * | EfiMaxMemoryType..0x6FFFFFFF - 无效        |
     * +-------------------------------------------+
     * | 0x70000000..0x7FFFFFFF       - OEM保留    |
     * +-------------------------------------------+
     * | 0x80000000..0xFFFFFFFF       - OS保留     |
     * +-------------------------------------------+
     */
	MEMORY_TYPE_OEM_RESERVED_MIN = 0x70000000,
	MEMORY_TYPE_OEM_RESERVED_MAX = 0x7FFFFFFF,
	MEMORY_TYPE_OS_RESERVED_MIN = 0x80000000,
	MEMORY_TYPE_OS_RESERVED_MAX = 0xFFFFFFFF
};

#endif
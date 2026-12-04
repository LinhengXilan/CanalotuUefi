/**
 * @file Library/UefiBootServicesTableLib/UefiBootServicesTableLib.cpp
 * @author LinhengXilan
 * @version 0.0.0.2
 * @date 2026-12-5
 *
 * @brief 本库在构造函数中从EFI系统表中获取EFI_BOOT_SERVICES指针。
 *
 * @copyright Copyright (c) 2006 - 2018, Intel Corporation. All rights reserved.<BR>
 *            Copyright (c) 2026 LinhengXilan.
 *            SPDX-License-Identifier: BSD-2-Clause-Patent
 */

#include <Uefi.h>
#include <Library/UefiBootServicesTableLib.h>
#include <Library/DebugLib.h>

EFI_HANDLE gImageHandle = NULL;
EFI_SYSTEM_TABLE* gST = NULL;
EFI_BOOT_SERVICES* gBS = NULL;

/**
 * @brief 构造函数缓存启动服务表的指针。
 *
 * @note 构造函数通过系统表缓存启动服务表的指针。\n
 *       如果系统表指针为NULL，则触发ASSERT()。\n
 *       如果启动服务表指针为NULL，则触发ASSERT()。\n
 *       该函数始终返回EFI_SUCCESS。
 *
 * @param [in] ImageHandle  固件为EFI映像分配的句柄。
 * @param [in] SystemTable  指向EFI系统表的指针。
 *
 * @retval EFI_SUCCESS 构造函数始终返回EFI_SUCCESS。
 *
 */
EFI_STATUS EFIAPI UefiBootServicesTableLibConstructor(IN EFI_HANDLE ImageHandle, IN EFI_SYSTEM_TABLE* SystemTable)
{
	// 缓存映像句柄
	gImageHandle = ImageHandle;
	ASSERT(gImageHandle != NULL);

	// 缓存EFI系统表指针
	gST = SystemTable;
	ASSERT(gST != NULL);

	// 缓存EFI启动服务表指针
	gBS = SystemTable->BootServices;
	ASSERT(gBS != NULL);

	return EFI_SUCCESS;
}
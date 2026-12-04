/**
 * @file Include/Library/UefiBootServicesTableLib.h
 * @author LinhengXilan
 * @version 0.0.0.2
 * @date 2026-12-5
 *
 * @brief 提供获取指向EFI启动服务表指针的服务。\n
 *        仅适用于DXE和UEFI模块类型。
 *
 * @copyright Copyright (c) 2006 - 2008, Intel Corporation. All rights reserved.<BR>
 *            Copyright (c) 2026 LinhengXilan.
 *            SPDX-License-Identifier: BSD-2-Clause-Patent
 */

#ifndef __LIBRARY_UEFIBOOTSERVICESTABLELIB_H__
#define __LIBRARY_UEFIBOOTSERVICESTABLELIB_H__

#include <Uefi.h>

/**
 * @brief 缓存映像句柄。
 */
extern EFI_HANDLE gImageHandle;

/**
 * @brief 缓存指向EFI系统表的指针。
 */
extern EFI_SYSTEM_TABLE* gST;

/**
 * @brief 指向EFI启动服务表的指针。
 */
extern EFI_BOOT_SERVICES* gBS;

/**
 * @brief 构造函数缓存启动服务表的指针。
 *
 * @note 构造函数通过系统表缓存启动服务表的指针。\n
 *       如果系统表的指针为NULL，则会触发ASSERT()。\n
 *       如果启动服务表的指针为NULL，则会触发ASSERT()。\n
 *       它始终返回EFI_SUCCESS。
 *
 * @param [in] ImageHandle 固件为EFI映像分配的句柄。
 * @param [in] SystemTable 指向EFI系统表的指针。
 *
 * @retval EFI_SUCCESS 构造函数始终返回EFI_SUCCESS。
 */
EFI_STATUS EFIAPI UefiBootServicesTableLibConstructor(IN EFI_HANDLE ImageHandle, IN EFI_SYSTEM_TABLE* SystemTable);

#endif
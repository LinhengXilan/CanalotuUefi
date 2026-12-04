/**
 * @file Library/UefiApplicationEntryPoint/UefiApplicationEntryPoint.cpp
 * @author LinhengXilan
 * @version 0.0.0.2
 * @date 2026-12-5
 *
 * @brief UEFI应用程序的入口点库实例。
 *
 * @copyright Copyright (c) 2007 - 2018, Intel Corporation. All rights reserved.<BR>
 *            Copyright (c) 2026 LinhengXilan.
 *            SPDX-License-Identifier: BSD-2-Clause-Patent
 */

#include <Uefi.h>
#include <Library/UefiApplicationEntryPoint.h>
#include <Library/UefiBootServicesTableLib.h>

EFI_STATUS EFIAPI _ModuleEntryPoint(IN EFI_HANDLE ImageHandle, IN EFI_SYSTEM_TABLE* SystemTable)
{
    EFI_STATUS  Status;

    if CONSTEXPR (_gUefiDriverRevision != 0)
    {
        // 确保平台的EFI/UEFI规范版本不低于应用程序的EFI/UEFI规范版本。
        if (SystemTable->Hdr.Revision < _gUefiDriverRevision)
        {
            return EFI_INCOMPATIBLE_VERSION;
        }
    }

    // 调用所有库的构造函数。
    ProcessLibraryConstructorList(ImageHandle, SystemTable);

    // 调用模块的入口点
    Status = ProcessModuleEntryPointList(ImageHandle, SystemTable);

    // 处理所有库的析构函数。
    ProcessLibraryDestructorList(ImageHandle, SystemTable);

    // 返回驱动入口点返回的状态码
    return Status;
}
/**
 * @file Include/Library/UefiApplicationEntrypoint.h
 * @author LinhengXilan
 * @version 0.0.0.2
 * @date 2026-12-5
 *
 * @brief UEFI应用程序的模块入口点库。
 *
 * @copyright Copyright (c) 2007 - 2018, Intel Corporation. All rights reserved.<BR>
 *            Copyright (c) 2026 LinhengXilan.
 *            SPDX-License-Identifier: BSD-2-Clause-Patent
 */

#ifndef __LIBRARY_UEFIAPPLICATIONENTRYPOINT_H__
#define __LIBRARY_UEFIAPPLICATIONENTRYPOINT_H__

#include <Uefi.h>

CONSTEXPR UINT32 _gUefiDriverRevision = EFI_2_70_SYSTEM_TABLE_REVISION;

/**
 * @brief 自动生成的函数，用于调用模块所有依赖库的库构造函数。\n
 *        本函数必须由_ModuleEntryPoint()调用。\n
 *        本函数为模块所依赖的库实例集合调用对应的库构造函数集合。\n
 *        这既包括模块直接依赖的库实例，也包括模块通过其他库间接依赖的库实例。\n
 *        本函数由构建工具自动生成，这些构建工具负责收集库实例集合、确定其中哪些库实例具有构造函数，并根据每个库实例自身的依赖关系按正确顺序调用这些库构造函数。
 *
 * @param [in] ImageHandle UEFI应用程序的映像句柄。
 * @param [in] SystemTable 指向EFI系统表的指针。
 */
VOID EFIAPI ProcessLibraryConstructorList(IN EFI_HANDLE ImageHandle, IN EFI_SYSTEM_TABLE* SystemTable);

/**
 * @brief 本函数调用模块入口点集合。\n
 *        它必须由_ModuleEntryPoint()调用。\n
 *        本函数由构建工具自动生成，这些构建工具负责收集模块入口点并按指定的顺序调用它们。
 *
 * @param [in] ImageHandle UEFI应用程序的映像句柄。
 * @param [in] SystemTable 指向EFI系统表的指针。
 *
 * @retval EFI_SUCCESS  UEFI应用程序正常执行。
 * @retval !EFI_SUCCESS UEFI应用程序未能正常执行。
 */
EFI_STATUS EFIAPI ProcessModuleEntryPointList(IN EFI_HANDLE ImageHandle, IN EFI_SYSTEM_TABLE* SystemTable);

/**
 * @brief 自动生成的函数，用于调用模块所有依赖库的库析构函数。\n
 *        本函数可能由_ModuleEntryPoint()或Exit()调用。\n
 *        本函数为模块所依赖的库实例集合调用对应的库析构函数集合。\n
 *        这既包括模块直接依赖的库实例，也包括模块通过其他库间接依赖的库实例。\n
 *        本函数由构建工具自动生成，这些构建工具负责收集库实例集合、确定其中哪些库实例具有析构函数，并根据每个库实例自身的依赖关系按正确顺序调用这些库析构函数。
 *
 * @param [in] ImageHandle UEFI应用程序的映像句柄。
 * @param [in] SystemTable 指向EFI系统表的指针。
 */
VOID EFIAPI ProcessLibraryDestructorList(IN EFI_HANDLE ImageHandle, IN EFI_SYSTEM_TABLE* SystemTable);

/**
 * @brief UEFI应用程序的入口点。\n
 *        本函数是UEFI应用程序的入口点。\n
 *        本函数必须调用ProcessLibraryConstructorList()、ProcessModuleEntryPointList()和ProcessLibraryDestructorList()。\n
 *        返回ProcessModuleEntryPointList()的返回值。\n
 *        如果_gUefiDriverRevision非零且SystemTable->Hdr.Revision小于_gUefiDriverRevision，则返回EFI_INCOMPATIBLE_VERSION。
 *
 * @param [in] ImageHandle UEFI应用程序的映像句柄。
 * @param [in] SystemTable 指向EFI系统表的指针。
 *
 * @retval EFI_SUCCESS              UEFI应用程序正常退出。
 * @retval EFI_INCOMPATIBLE_VERSION _gUefiDriverRevision大于SystemTable->Hdr.Revision。
 * @retval Other                    ProcessModuleEntryPointList()的返回值。
 */
extern "C" EFI_STATUS EFIAPI _ModuleEntryPoint(IN EFI_HANDLE ImageHandle, IN EFI_SYSTEM_TABLE* SystemTable);

#endif
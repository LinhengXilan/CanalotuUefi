/**
 * @file Include/Uefi.h
 * @author LinhengXilan
 * @version 0.0.0.10
 * @date 2026-12-27
 * 
 * @brief MdePkg中UEFI、UEFI_APPLICATION类型模块的根包含文件。
 *        这是UEFI和UEFI_APPLICATION类型的任意模块的包含文件。
 *        Uefi模块只使用通过这个包含文件定义的类型并且能轻松移植到X64环境。
 * 
 * @copyright Copyright (c) 2006 - 2018, Intel Corporation. All rights reserved.<BR>
 *            Copyright (c) 2026 LinhengXilan.
 *            SPDX-License-Identifier: BSD-2-Clause-Patent
 */

#ifndef __UEFI_H__
#define __UEFI_H__

#include <Uefi/UefiBaseType.h>
#include <Uefi/UefiSpec.h>

namespace CanalotuUefiVersion
{
	inline constexpr UINT64 Major = 0;
	inline constexpr UINT64 Minor = 0;
	inline constexpr UINT64 Patch = 0;
	inline constexpr UINT64 Build = 10;
}

#endif
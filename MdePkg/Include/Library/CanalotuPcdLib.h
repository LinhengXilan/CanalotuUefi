/** 
 * @file Include/Library/CanalotuPcdLib.h
 * @author LinhengXilan
 * @version 0.0.0.7
 * @date 2026-12-9
 * 
 * @brief 提供访问PCI配置空间的服务。\n
 *        这些函数使用默认的PCI配置访问方法执行PCI配置周期。\n
 *        它可能使用I/O端口0xCF8和0xCFC执行PCI配置访问，也可能使用相对于PcdPciExpressBaseAddress的MMIO寄存器，还可能使用某种替代的访问方法。\n
 *        模块通常会使用PCI库进行PCI配置访问。\n
 *        但是，如果模块需要混合使用多种PCI访问方法，则可以将PCI CF8库或PCI Express库与PCI库配合使用。\n
 *        这三个库的功能完全相同。\n
 *        PCI CF8库和PCI Express库只是使用显式的访问方法。
 *
 * @copyright Copyright (c) 2006 - 2018, Intel Corporation. All rights reserved.<BR>
 *            Copyright (c) 2026 LinhengXilan.
 *            SPDX-License-Identifier: BSD-2-Clause-Patent
 */

#ifndef __LIBRARY_CANALOTUPCDLIB_H__
#define __LIBRARY_CANALOTUPCDLIB_H__

#include <Uefi/UefiBaseType.h>

namespace Pcd
{
	inline constexpr UINT32 UefiLibMaxPrintBufferSize = 255;
	inline constexpr UINT32 MaximumUnicodeStringLength = 1000000;
	inline constexpr UINT32 MaximumAsciiStringLength = 1000000;
}


constexpr UINT32 PcdGet32(UINT32 pcd) { return pcd; }

#endif
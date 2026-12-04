/**
 * @file Include/Library/UefiLib.h
 * @author LinhengXilan
 * @version 0.0.0.2
 * @date 2026-12-5
 *
 * @brief 为常见的UEFI操作提供库函数。仅适用于DXE和UEFI模块类型。\n
 *        UEFI库提供的函数和宏可简化UEFI驱动和UEFI应用程序的开发。\n
 *        这些函数和宏有助于管理EFI事件、利用EFI任务优先级级别（TPL）构建简单的锁、安装EFI驱动模型相关协议、管理UEFI驱动的Unicode字符串表，以及在控制台输出设备和标准错误设备上打印消息。
 *
 * @note 注意，引入了一个名为MDEPKG_NDEBUG的保留宏，其目的是在编译器优化被禁用时减小体积。\n
 *       如果定义了MDEPKG_NDEBUG，则由它包裹的调试和断言相关宏均为NULL实现。
 *
 * @copyright Copyright (c) 2019, NVIDIA Corporation. All rights reserved.
 *            Copyright (c) 2006 - 2018, Intel Corporation. All rights reserved.<BR>
 *            Copyright (c) 2026 LinhengXilan.
 *            SPDX-License-Identifier: BSD-2-Clause-Patent
 */

#ifndef __LIBRARY_UEFILIB_H__
#define __LIBRARY_UEFILIB_H__

#include <Uefi/UefiBaseType.h>

/**
 * @brief 将格式化后的Unicode字符串打印到EFI_SYSTEM_TABLE中ConOut所指定的控制台输出设备。\n
 *        本函数将格式化后的Unicode字符串打印到EFI_SYSTEM_TABLE中ConOut所指定的控制台输出设备，并返回已打印到ConOut的Unicode字符数。\n
 *        如果格式化后的Unicode字符串长度大于PcdUefiLibMaxPrintBufferSize，则只将前PcdUefiLibMaxPrintBufferSize个字符发送到ConOut。\n
 *        如果Format为NULL，则触发ASSERT()。\n
 *        如果Format未按16位边界对齐，则触发ASSERT()。\n
 *        如果gST->ConOut为NULL，则触发ASSERT()。
 *
 * @param [in] Format 以Null结尾的Unicode格式字符串。
 * @param [in] ...    可变参数列表，其内容根据Format指定的格式字符串进行访问。
 *
 * @return 打印到ConOut的Unicode字符数。
 */
UINTN EFIAPI Print(IN CONST CHAR16* Format, ...);

#endif
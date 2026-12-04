/**
 * @file Library/UefiLib/UefiLib.cpp
 * @author LinhengXilan
 * @version 0.0.0.2
 * @date 2026-12-5
 *
 * @brief UEFI库提供了一些函数和宏，用于简化UEFI驱动和UEFI应用程序的开发。\n
 *        这些函数和宏用于管理EFI事件，利用EFI任务优先级级别（TPL）构建简单的锁，安装EFI驱动模型相关协议，\n
 *        管理UEFI驱动的Unicode字符串表，以及在控制台输出设备和标准错误设备上打印消息。
 *
 * @copyright Copyright (c) 2006 - 2018, Intel Corporation. All rights reserved.<BR>
 *            Copyright (c) 2026 LinhengXilan.
 *            SPDX-License-Identifier: BSD-2-Clause-Patent
 */

#include "UefiLibInternal.h"

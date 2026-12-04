/**
 * @file Include/Library/MemoryAllocationLib.h
 * @author LinhengXilan
 * @version 0.0.0.2
 * @date 2026-12-5
 * 
 * @brief 提供分配和释放各种内存类型及对齐方式的内存缓冲区的服务。\n
 *        内存分配库对各种常见的内存分配操作进行了抽象。\n
 *        此库允许以与执行阶段无关的方式编写代码，因为PEI、DXE和SMM（例如）阶段的内存分配是通过不同的机制完成的。\n
 *        使用通用的库接口可以更轻松地将算法从一个阶段移植到另一个阶段。
 *
 * @copyright Copyright (c) 2006 - 2018, Intel Corporation. All rights reserved.<BR>
 *            Copyright (c) 2026 LinhengXilan.
 *            SPDX-License-Identifier: BSD-2-Clause-Patent
 */

#ifndef __LIBRARY_MEMORYALLOCATIONLIB_H__
#define __LIBRARY_MEMORYALLOCATIONLIB_H__

#include <Uefi/UefiBaseType.h>

/**
 * @brief 分配一个类型为EfiBootServicesData的缓冲区。\n
 *        分配AllocationSize指定字节数、类型为EfiBootServicesData的内存，并返回指向所分配缓冲区的指针。\n
 *        如果AllocationSize为0，则返回一个有效的0字节缓冲区。\n
 *        如果没有足够的剩余内存满足该请求，则返回NULL。
 *
 * @param [in] AllocationSize 要分配的字节数。
 *
 * @return 指向所分配缓冲区的指针；如果分配失败，则返回NULL。
 */
VOID* EFIAPI AllocatePool(IN UINTN AllocationSize);

/**
 * @brief 释放先前通过内存分配库中的某个池分配函数分配的缓冲区。\n
 *        释放Buffer指定的缓冲区。\n
 *        Buffer必须是在先前的调用中通过内存分配库的池分配服务分配的。\n
 *        如果无法释放池资源，则此函数将不执行任何操作。\n
 *        如果Buffer不是通过内存分配库中的池分配函数分配的，则触发ASSERT()。
 *
 * @param [in] Buffer 指向要释放的缓冲区的指针。
 */
VOID EFIAPI FreePool(IN VOID* Buffer);

#endif
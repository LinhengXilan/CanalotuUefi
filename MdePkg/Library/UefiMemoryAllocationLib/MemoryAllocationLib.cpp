/**
 * @file Library/UefiMemoryAllocationLib/MemoryAllocationLib.cpp
 * @author LinhengXilan
 * @version 0.0.0.2
 * @date 2026-12-5
 *
 * @brief 为DXE阶段驱动提供基于启动服务的内存分配支持例程。
 *
 * @copyright Copyright (c) 2006 - 2018, Intel Corporation. All rights reserved.<BR>
 *            Copyright (c) 2026 LinhengXilan.
 *            SPDX-License-Identifier: BSD-2-Clause-Patent
 */

#include <Uefi.h>
#include <Library/MemoryAllocationLib.h>
#include <Library/DebugLib.h>
#include <Library/UefiBootServicesTableLib.h>

/**
 * @brief 分配指定池类型的一块缓冲区。\n
 *        按AllocationSize指定的字节数分配指定池类型的缓冲区，并返回指向所分配缓冲区的指针。\n
 *        如果AllocationSize为0，则返回一个大小为0的有效缓冲区。\n
 *        如果剩余内存不足以满足请求，则返回NULL。
 *
 * @param [in] MemoryType      要分配的内存类型。
 * @param [in] AllocationSize  要分配的字节数。
 *
 * @return 指向所分配缓冲区的指针；如果分配失败则返回NULL。
 */
VOID*InternalAllocatePool(IN EFI_MEMORY_TYPE  MemoryType, IN UINTN AllocationSize)
{
	EFI_STATUS Status;
	VOID* Memory;
	Status = gBS->AllocatePool(MemoryType, AllocationSize, &Memory);
	if (EFI_ERROR(Status))
	{
		Memory = NULL;
	}
	return Memory;
}

VOID* EFIAPI AllocatePool(IN UINTN AllocationSize)
{
	return InternalAllocatePool(EfiBootServicesData, AllocationSize);
}

VOID EFIAPI FreePool(IN VOID* Buffer)
{
	EFI_STATUS Status = gBS->FreePool(Buffer);
	ASSERT_EFI_ERROR(Status);
}
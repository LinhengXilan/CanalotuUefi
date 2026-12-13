/**
 * @file Library/UefiLib/UefiLibPrint.cpp
 * @author LinhengXilan
 * @version 0.0.0.8
 * @date 2026-12-13
 *
 * @brief Mde UEFI库API实现。\n
 *        输出到EFI_SYSTEM_TABLE中定义的StdErr或ConOut。
 *
 * @copyright Copyright (c) 2007 - 2018, Intel Corporation. All rights reserved.<BR>
 *            Copyright (c) 2026 LinhengXilan.
 *            SPDX-License-Identifier: BSD-2-Clause-Patent
 */

#include "UefiLibInternal.h"

/**
 * @brief 内部函数，将格式化后的Unicode字符串打印到Console指定的控制台输出设备。\n
 *        该函数将格式化后的Unicode字符串打印到Console指定的控制台输出设备，并返回打印到该设备的Unicode字符数。\n
 *        如果格式化后的Unicode字符串长度大于PcdUefiLibMaxPrintBufferSize，则只将前PcdUefiLibMaxPrintBufferSize个字符发送到Console。\n
 *        如果Format为NULL，则触发ASSERT()。\n
 *        如果Format未按16位边界对齐，则触发ASSERT()。
 *
 * @param [in] Format   以NULL结尾的Unicode格式字符串。
 * @param [in] Console  输出控制台。
 * @param [in] Marker   可变参数列表的VA_LIST标记。
 *
 * @return 产生的输出缓冲区中的Unicode字符数，不包括NULL终止符。
 */
UINTN InternalPrint(IN const CHAR16* Format, IN EFI_SIMPLE_TEXT_OUTPUT_PROTOCOL* Console, IN VA_LIST Marker)
{
    ASSERT(Format != NULL);
    ASSERT((reinterpret_cast<UINTN>(Format) & BIT0) == 0);
    ASSERT(Console != NULL);

    constexpr UINTN BufferSize = (PcdGet32(Pcd::UefiLibMaxPrintBufferSize) + 1) * sizeof(CHAR16);

    CHAR16* Buffer = static_cast<CHAR16*>(AllocatePool(BufferSize));

    if (Buffer == NULL)
    {
        ASSERT(Buffer != NULL);
        return 0;
    }
    UINTN Return = UnicodeVSPrint(Buffer, BufferSize, Format, Marker);
    if (Console != NULL && Return > 0)
    {
        // 为更加稳妥，确认Console已初始化
        EFI_STATUS Status = Console->OutputString(Console, Buffer);
        if (EFI_ERROR(Status))
        {
            Return = 0;
        }
    }
    FreePool(Buffer);
    return Return;
}

UINTN EFIAPI Print(IN const CHAR16* Format, ...)
{
    VA_LIST Marker;
    VA_START(Marker, Format);
    UINTN Return = InternalPrint(Format, gST->ConOut, Marker);
    VA_END(Marker);
    return Return;
}
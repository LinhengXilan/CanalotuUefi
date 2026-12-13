/**
 * @file Library/BaseDebugLibNull/DebugLib.cpp
 * @author LinhengXilan
 * @version 0.0.0.8
 * @date 2026-12-13
 *
 * @brief 函数为空的Null基础调试库实例。
 *
 * @copyright Copyright (c) 2006 - 2019, Intel Corporation. All rights reserved.<BR>
 *            Copyright (c) 2026 LinhengXilan.
 *            SPDX-License-Identifier: BSD-2-Clause-Patent
 */

#include <Base.h>

VOID EFIAPI DebugPrint(IN UINTN ErrorLevel, IN const CHAR8* Format,...)
{

}

VOID EFIAPI DebugAssert(IN const CHAR8* FileName, IN UINTN LineNumber, IN const CHAR8* Description)
{

}

BOOLEAN EFIAPI DebugAssertEnabled()
{
	return FALSE;
}

BOOLEAN EFIAPI DebugPrintEnabled()
{
	return FALSE;
}

BOOLEAN EFIAPI DebugPrintLevelEnabled(IN const UINTN ErrorLevel)
{
	return FALSE;
}
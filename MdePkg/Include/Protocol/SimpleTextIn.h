/**
 * @file Include/Protocol/SimpleTextIn.h
 * @author LinhengXilan
 * @version 0.0.0.2
 * @date 2026-12-5
 * 
 * @brief UEFI 2.0规范中的简单文本输入协议。\n
 *        对非常简单的输入设备（如键盘或串行终端）的抽象。
 *
 * @copyright Copyright (c) 2006 - 2011, Intel Corporation. All rights reserved.<BR>
 *            Copyright (c) 2026 LinhengXilan.
 *            SPDX-License-Identifier: BSD-2-Clause-Patent
 */

#ifndef __PROTOCOL_SIMPLETEXTIN_H__
#define __PROTOCOL_SIMPLETEXTIN_H__

#include <Uefi/UefiBaseType.h>

inline constexpr EFI_GUID EFI_SIMPLE_TEXT_INPUT_PROTOCOL_GUID = { 0x387477c1, 0x69c7, 0x11d2,{ 0x8e, 0x39, 0x0, 0xa0, 0xc9, 0x69, 0x72, 0x3b } };
inline constexpr EFI_GUID SIMPLE_INPUT_PROTOCOL = EFI_SIMPLE_TEXT_INPUT_PROTOCOL_GUID;

/**
 * @brief 被按下的键的击键信息。
 */
struct EFI_INPUT_KEY
{
	UINT16 ScanCode;
	CHAR16 UnicodeChar;
};

/**
 * @name 必需的Unicode控制字符
 */
constexpr CHAR16 CHAR_BACKSPACE       = 0x0008;
constexpr CHAR16 CHAR_TAB             = 0x0009;
constexpr CHAR16 CHAR_LINEFEED        = 0x000A;
constexpr CHAR16 CHAR_CARRIAGE_RETURN = 0x000D;

/**
 * @name EFI扫描码
 */
constexpr UINT16 SCAN_NULL      = 0x0000;
constexpr UINT16 SCAN_UP        = 0x0001;
constexpr UINT16 SCAN_DOWN      = 0x0002;
constexpr UINT16 SCAN_RIGHT     = 0x0003;
constexpr UINT16 SCAN_LEFT      = 0x0004;
constexpr UINT16 SCAN_HOME      = 0x0005;
constexpr UINT16 SCAN_END       = 0x0006;
constexpr UINT16 SCAN_INSERT    = 0x0007;
constexpr UINT16 SCAN_DELETE    = 0x0008;
constexpr UINT16 SCAN_PAGE_UP   = 0x0009;
constexpr UINT16 SCAN_PAGE_DOWN = 0x000A;
constexpr UINT16 SCAN_F1        = 0x000B;
constexpr UINT16 SCAN_F2        = 0x000C;
constexpr UINT16 SCAN_F3        = 0x000D;
constexpr UINT16 SCAN_F4        = 0x000E;
constexpr UINT16 SCAN_F5        = 0x000F;
constexpr UINT16 SCAN_F6        = 0x0010;
constexpr UINT16 SCAN_F7        = 0x0011;
constexpr UINT16 SCAN_F8        = 0x0012;
constexpr UINT16 SCAN_F9        = 0x0013;
constexpr UINT16 SCAN_F10       = 0x0014;
constexpr UINT16 SCAN_ESC       = 0x0017;

struct EFI_SIMPLE_TEXT_INPUT_PROTOCOL;

/**
 * @brief 重置输入设备，并可选择运行诊断程序。
 *
 * @param [in] This                 协议实例指针。
 * @param [in] ExtendedVerification 驱动程序可能在重置时执行诊断。
 *
 * @retval EFI_SUCCESS          设备已重置。
 * @retval EFI_DEVICE_ERROR     设备无法正常工作，且无法重置。
 */
using EFI_INPUT_RESET = EFI_STATUS (EFIAPI*)(IN EFI_SIMPLE_TEXT_INPUT_PROTOCOL* This, IN BOOLEAN ExtendedVerification);

/**
 * @brief 从输入设备读取下一个按键操作。\n
 *        WaitForKey事件可用于通过WaitForEvent()调用测试是否存在按键操作。
 *
 * @param [in]  This 协议实例指针。
 * @param [out] Key  一个指向填充了所按按键的击键信息的缓冲区的指针。
 *
 * @retval EFI_SUCCESS      击键信息已返回。
 * @retval EFI_NOT_READY    没有可用的击键数据。
 * @retval EFI_DEVICE_ERROR 由于硬件错误，击键信息未返回。
 * @retval EFI_UNSUPPORTED  该设备不支持读取击键数据的功能。
 */
using EFI_INPUT_READ_KEY = EFI_STATUS(EFIAPI*)(IN EFI_SIMPLE_TEXT_INPUT_PROTOCOL* This, OUT EFI_INPUT_KEY* Key);

/**
 * @brief ConsoleIn设备上使用的是EFI_SIMPLE_TEXT_INPUT_PROTOCOL。\n
 *        这是ConsoleIn所需的最低协议。
 */
struct EFI_SIMPLE_TEXT_INPUT_PROTOCOL
{
	EFI_INPUT_RESET Reset;
	EFI_INPUT_READ_KEY ReadKeyStroke;
	EFI_EVENT WaitForKey; ///< 与WaitForEvent()一起使用的事件，用于等待某个键可用。
};

extern EFI_GUID gEfiSimpleTextInProtocolGuid;

#endif
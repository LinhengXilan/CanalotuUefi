/**
 * @file Include/Protocol/SimpleTextOut.h
 * @author LinhengXilan
 * @version 0.0.0.2
 * @date 2026-12-5
 * 
 * @brief UEFI 2.0规范中的简单文本输出协议。\n
 *        对非常简单的基于文本的输出设备（如VGA文本模式或串行终端）进行抽象。\n
 *        简单文本输出协议实例可以表示单个硬件设备，也可以表示由多个物理设备聚合而成的虚拟设备。
 *  
 * @copyright Copyright (c) 2006 - 2018, Intel Corporation. All rights reserved.<BR>
 *            Copyright (c) 2026 LinhengXilan.
 *            SPDX-License-Identifier: BSD-2-Clause-Patent
 */

#ifndef __PROTOCOL_SIMPLETEXTOUT_H__
#define __PROTOCOL_SIMPLETEXTOUT_H__

#include <Uefi/UefiBaseType.h>

inline constexpr EFI_GUID EFI_SIMPLE_TEXT_OUTPUT_PROTOCOL_GUID = { 0x387477c2, 0x69c7, 0x11d2,{ 0x8e, 0x39, 0x0, 0xa0, 0xc9, 0x69, 0x72, 0x3b } };
inline constexpr EFI_GUID SIMPLE_TEXT_OUTPUT_PROTOCOL = EFI_SIMPLE_TEXT_OUTPUT_PROTOCOL_GUID;


/* vvv 所需EFI Unicode方框绘制字符的定义 vvv */
constexpr UINT16 BOXDRAW_HORIZONTAL                 = 0x2500;
constexpr UINT16 BOXDRAW_VERTICAL                   = 0x2502;
constexpr UINT16 BOXDRAW_DOWN_RIGHT                 = 0x250c;
constexpr UINT16 BOXDRAW_DOWN_LEFT                  = 0x2510;
constexpr UINT16 BOXDRAW_UP_RIGHT                   = 0x2514;
constexpr UINT16 BOXDRAW_UP_LEFT                    = 0x2518;
constexpr UINT16 BOXDRAW_VERTICAL_RIGHT             = 0x251c;
constexpr UINT16 BOXDRAW_VERTICAL_LEFT              = 0x2524;
constexpr UINT16 BOXDRAW_DOWN_HORIZONTAL            = 0x252c;
constexpr UINT16 BOXDRAW_UP_HORIZONTAL              = 0x2534;
constexpr UINT16 BOXDRAW_VERTICAL_HORIZONTAL        = 0x253c;
constexpr UINT16 BOXDRAW_DOUBLE_HORIZONTAL          = 0x2550;
constexpr UINT16 BOXDRAW_DOUBLE_VERTICAL            = 0x2551;
constexpr UINT16 BOXDRAW_DOWN_RIGHT_DOUBLE          = 0x2552;
constexpr UINT16 BOXDRAW_DOWN_DOUBLE_RIGHT          = 0x2553;
constexpr UINT16 BOXDRAW_DOUBLE_DOWN_RIGHT          = 0x2554;
constexpr UINT16 BOXDRAW_DOWN_LEFT_DOUBLE           = 0x2555;
constexpr UINT16 BOXDRAW_DOWN_DOUBLE_LEFT           = 0x2556;
constexpr UINT16 BOXDRAW_DOUBLE_DOWN_LEFT           = 0x2557;
constexpr UINT16 BOXDRAW_UP_RIGHT_DOUBLE            = 0x2558;
constexpr UINT16 BOXDRAW_UP_DOUBLE_RIGHT            = 0x2559;
constexpr UINT16 BOXDRAW_DOUBLE_UP_RIGHT            = 0x255a;
constexpr UINT16 BOXDRAW_UP_LEFT_DOUBLE             = 0x255b;
constexpr UINT16 BOXDRAW_UP_DOUBLE_LEFT             = 0x255c;
constexpr UINT16 BOXDRAW_DOUBLE_UP_LEFT             = 0x255d;
constexpr UINT16 BOXDRAW_VERTICAL_RIGHT_DOUBLE      = 0x255e;
constexpr UINT16 BOXDRAW_VERTICAL_DOUBLE_RIGHT      = 0x255f;
constexpr UINT16 BOXDRAW_DOUBLE_VERTICAL_RIGHT      = 0x2560;
constexpr UINT16 BOXDRAW_VERTICAL_LEFT_DOUBLE       = 0x2561;
constexpr UINT16 BOXDRAW_VERTICAL_DOUBLE_LEFT       = 0x2562;
constexpr UINT16 BOXDRAW_DOUBLE_VERTICAL_LEFT       = 0x2563;
constexpr UINT16 BOXDRAW_DOWN_HORIZONTAL_DOUBLE     = 0x2564;
constexpr UINT16 BOXDRAW_DOWN_DOUBLE_HORIZONTAL     = 0x2565;
constexpr UINT16 BOXDRAW_DOUBLE_DOWN_HORIZONTAL     = 0x2566;
constexpr UINT16 BOXDRAW_UP_HORIZONTAL_DOUBLE       = 0x2567;
constexpr UINT16 BOXDRAW_UP_DOUBLE_HORIZONTAL       = 0x2568;
constexpr UINT16 BOXDRAW_DOUBLE_UP_HORIZONTAL       = 0x2569;
constexpr UINT16 BOXDRAW_VERTICAL_HORIZONTAL_DOUBLE = 0x256a;
constexpr UINT16 BOXDRAW_VERTICAL_DOUBLE_HORIZONTAL = 0x256b;
constexpr UINT16 BOXDRAW_DOUBLE_VERTICAL_HORIZONTAL = 0x256c;

/* vvv EFI所需块元素代码表 vvv */
constexpr UINT16 BLOCKELEMENT_FULL_BLOCK  = 0x2588;
constexpr UINT16 BLOCKELEMENT_LIGHT_SHADE = 0x2591;

/* vvv EFI所需几何形状代码表 vvv */
constexpr UINT16 GEOMETRICSHAPE_UP_TRIANGLE    = 0x25b2;
constexpr UINT16 GEOMETRICSHAPE_RIGHT_TRIANGLE = 0x25ba;
constexpr UINT16 GEOMETRICSHAPE_DOWN_TRIANGLE  = 0x25bc;
constexpr UINT16 GEOMETRICSHAPE_LEFT_TRIANGLE  = 0x25c4;

/* vvv EFI所需箭头形状 vvv */
constexpr UINT16 ARROW_LEFT  = 0x2190;
constexpr UINT16 ARROW_UP    = 0x2191;
constexpr UINT16 ARROW_RIGHT = 0x2192;
constexpr UINT16 ARROW_DOWN  = 0x2193;

/* vvv EFI控制台颜色 vvv */
constexpr UINT16 EFI_BLACK        = 0x00;
constexpr UINT16 EFI_BLUE         = 0x01;
constexpr UINT16 EFI_GREEN        = 0x02;
constexpr UINT16 EFI_CYAN         = EFI_BLUE | EFI_GREEN;
constexpr UINT16 EFI_RED          = 0x04;
constexpr UINT16 EFI_MAGENTA      = EFI_BLUE | EFI_RED;
constexpr UINT16 EFI_BROWN        = EFI_GREEN | EFI_RED;
constexpr UINT16 EFI_LIGHTGRAY    = EFI_BLUE | EFI_GREEN | EFI_RED;
constexpr UINT16 EFI_BRIGHT       = 0x08;
constexpr UINT16 EFI_DARKGRAY     = EFI_BLACK | EFI_BRIGHT;
constexpr UINT16 EFI_LIGHTBLUE    = EFI_BLUE | EFI_BRIGHT;
constexpr UINT16 EFI_LIGHTGREEN   = EFI_GREEN | EFI_BRIGHT;
constexpr UINT16 EFI_LIGHTCYAN    = EFI_CYAN | EFI_BRIGHT;
constexpr UINT16 EFI_LIGHTRED     = EFI_RED | EFI_BRIGHT;
constexpr UINT16 EFI_LIGHTMAGENTA = EFI_MAGENTA | EFI_BRIGHT;
constexpr UINT16 EFI_YELLOW       = EFI_BROWN | EFI_BRIGHT;
constexpr UINT16 EFI_WHITE = EFI_BLUE | EFI_GREEN | EFI_RED | EFI_BRIGHT;

/**
 * @brief 宏以原始形式接受颜色值，生成一个在单个字节中同时表示前景色和背景色的值。\n
 *        对于前景色，EFI_* 的有效值范围为EFI_BLACK(0x00)到EFI_WHITE(0x0F)。\n
 *        对于背景色，只有EFI_BLACK（黑色）、EFI_BLUE（蓝色）、EFI_GREEN（绿色）、EFI_CYAN（青色）、EFI_RED（红色）、EFI_MAGENTA（洋红色）、EFI_BROWN（棕色）和EFI_LIGHTGRAY（浅灰色）是可接受的。\n
 *        请勿将EFI_BACKGROUND_xxx值与此宏一起使用。
 */
#define EFI_TEXT_ATTR(Foreground, Background)  ((Foreground) | ((Background) << 4))

constexpr UINT16 EFI_BACKGROUND_BLACK     = 0x00;
constexpr UINT16 EFI_BACKGROUND_BLUE      = 0x10;
constexpr UINT16 EFI_BACKGROUND_GREEN     = 0x20;
constexpr UINT16 EFI_BACKGROUND_CYAN      = EFI_BACKGROUND_BLUE | EFI_BACKGROUND_GREEN;
constexpr UINT16 EFI_BACKGROUND_RED       = 0x40;
constexpr UINT16 EFI_BACKGROUND_MAGENTA   = EFI_BACKGROUND_BLUE | EFI_BACKGROUND_RED;
constexpr UINT16 EFI_BACKGROUND_BROWN     = EFI_BACKGROUND_GREEN | EFI_BACKGROUND_RED;
constexpr UINT16 EFI_BACKGROUND_LIGHTGRAY = EFI_BACKGROUND_BLUE | EFI_BACKGROUND_GREEN | EFI_BACKGROUND_RED;

/**
 * @brief 我们目前定义了0 - 7F的属性用于颜色操作。\n
 *        为了在内部处理特定字符的本地显示特性，第7位表示字符的本地字形表示。\n
 *        如果启用，将从宽字符数据库中提取字形，并在本地显示为宽字符（16 X 19对比8 X 19）。\n
 *        如果第7位为关闭状态，则将使用窄字形数据库。\n
 *        这不会影响发送至非本地显示器（如串行或局域网控制台）的信息。
 */
constexpr UINT8 EFI_WIDE_ATTRIBUTE = 0x80;

struct EFI_SIMPLE_TEXT_OUTPUT_PROTOCOL;

/**
 * @brief 重置文本输出设备的硬件，并可选择运行诊断程序。
 *
 * @param [in] This                 协议实例指针。
 * @param [in] ExtendedVerification 在重置过程中，驱动程序可能会对设备执行更全面的验证操作。
 *
 * @retval EFI_SUCCESS       文本输出设备已重置。
 * @retval EFI_DEVICE_ERROR  文本输出设备运行不正常，且无法重置。
 */
using EFI_TEXT_RESET = EFI_STATUS(EFIAPI*)(IN EFI_SIMPLE_TEXT_OUTPUT_PROTOCOL* This, IN BOOLEAN ExtendedVerification);

/**
 * @brief 将字符串写入输出设备。
 *
 * @param [in] This   协议实例指针。
 * @param [in] String 以NULL结尾的字符串，将在输出设备上显示。\n
 *                    所有输出设备还必须支持本文件中定义的Unicode绘图字符代码。
 *
 * @retval EFI_SUCCESS             字符串被输出到设备上。
 * @retval EFI_DEVICE_ERROR        设备在尝试输出文本时报告了一个错误。
 * @retval EFI_UNSUPPORTED         输出设备的模式当前未处于已定义的文本模式。
 * @retval EFI_WARN_UNKNOWN_GLYPH  此警告代码表示字符串中的某些字符无法呈现，已被跳过。
 */
using EFI_TEXT_STRING = EFI_STATUS(EFIAPI*)(IN EFI_SIMPLE_TEXT_OUTPUT_PROTOCOL* This, IN CHAR16* String);

/**
 * @brief 验证字符串中的所有字符是否都可以输出到目标设备。
 *
 * @param [in] This   协议实例指针。
 * @param [in] String 要检查能否输出到此设备的、以NULL结尾的字符串。
 *
 * @retval EFI_SUCCESS      该设备能够渲染输出字符串。
 * @retval EFI_UNSUPPORTED  由EFI句柄映射的一个或多个输出设备无法呈现字符串中的某些字符。
 */
using EFI_TEXT_TEST_STRING = EFI_STATUS(EFIAPI*)(IN EFI_SIMPLE_TEXT_OUTPUT_PROTOCOL* This, IN CHAR16* String);

/**
 * @brief 返回输出设备支持的可用文本模式信息。
 *
 * @param [in]  This       协议实例指针。
 * @param [in]  ModeNumber 要返回信息的模式编号。
 * @param [out] Columns    返回所请求的ModeNumber对应的文本输出设备的几何信息。
 * @param [out] Rows       返回所请求的ModeNumber对应的文本输出设备的几何信息。
 *
 * @retval EFI_SUCCESS      请求的模式信息已返回。
 * @retval EFI_DEVICE_ERROR 设备出错，无法完成请求。
 * @retval EFI_UNSUPPORTED  模式编号无效。
 */
using EFI_TEXT_QUERY_MODE = EFI_STATUS(EFIAPI*)(IN EFI_SIMPLE_TEXT_OUTPUT_PROTOCOL* This, IN UINTN ModeNumber, OUT UINTN* Columns, OUT UINTN* Rows);

/**
 * @brief 将输出设备设置为指定模式。
 *
 * @param [in] This       协议实例指针。
 * @param [in] ModeNumber 要设置的模式编号。
 *
 * @retval EFI_SUCCESS      请求的文本模式已设置。
 * @retval EFI_DEVICE_ERROR 设备出现错误，无法完成请求。
 * @retval EFI_UNSUPPORTED  模式编号无效。
 */
using EFI_TEXT_SET_MODE = EFI_STATUS(EFIAPI*)(IN EFI_SIMPLE_TEXT_OUTPUT_PROTOCOL* This, IN UINTN ModeNumber);

/**
 * @brief 为OutputString()和ClearScreen()函数设置背景色和前景色。
 *
 * @param [in] This      协议实例指针。
 * @param [in] Attribute 要设置的属性。第0至3位表示前景颜色，第4至6位表示背景颜色。\n
 *                       所有其他位均为未定义，必须为零。\n
 *                       此文件中定义了有效的属性。
 *
 * @retval EFI_SUCCESS       属性已设置。
 * @retval EFI_DEVICE_ERROR  设备出错，无法完成请求。
 * @retval EFI_UNSUPPORTED   请求的属性未定义。
 */
using EFI_TEXT_SET_ATTRIBUTE = EFI_STATUS(EFIAPI*)(IN EFI_SIMPLE_TEXT_OUTPUT_PROTOCOL* This, IN UINTN Attribute);

/**
 * @brief 将输出设备的显示内容清除为当前选定的背景颜色。
 *
 * @param [in] This 协议实例指针。
 *
 * @retval EFI_SUCCESS      操作已成功完成。
 * @retval EFI_DEVICE_ERROR 设备出现错误，无法完成请求。
 * @retval EFI_UNSUPPORTED  输出设备未处于有效的文本模式。
 *
 */
using EFI_TEXT_CLEAR_SCREEN = EFI_STATUS(EFIAPI*)(IN EFI_SIMPLE_TEXT_OUTPUT_PROTOCOL* This);

/**
 * @brief 设置光标位置的当前坐标。
 *
 * @param [in] This   协议实例指针。
 * @param [in] Column 设置光标的位置。\n
 *                    大于或等于零，且小于QueryMode()函数所确定的列数和行数。
 * @param [in] Row    设置光标的位置。\n
 *                    大于或等于零，且小于QueryMode()函数所确定的列数和行数。
 *
 * @retval EFI_SUCCESS      操作已成功完成。
 * @retval EFI_DEVICE_ERROR 设备出现错误，无法完成请求。
 * @retval EFI_UNSUPPORTED  输出设备未处于有效的文本模式，或光标位置对当前模式无效。
 *
 */
using EFI_TEXT_SET_CURSOR_POSITION = EFI_STATUS(EFIAPI*)(IN EFI_SIMPLE_TEXT_OUTPUT_PROTOCOL* This, IN UINTN Column, IN UINTN Row);

/**
 * @brief 使光标可见或不可见。
 *
 * @param [in] This    协议实例指针。
 * @param [in] Visible 如果为TRUE，则光标设置为可见。如果为FALSE，则光标设置为不可见。
 *
 * @retval EFI_SUCCESS      操作已成功完成。
 * @retval EFI_DEVICE_ERROR 设备出现错误，无法完成请求，或设备不支持更改光标模式。
 * @retval EFI_UNSUPPORTED  输出设备未处于有效的文本模式。
 *
 */
using EFI_TEXT_ENABLE_CURSOR = EFI_STATUS(EFIAPI*)(IN EFI_SIMPLE_TEXT_OUTPUT_PROTOCOL* This, IN BOOLEAN Visible);

/**
 * @struct EFI_SIMPLE_TEXT_OUTPUT_MODE
 * 
 * @brief 简单文本输出协议所指向的模式结构。
 */
struct EFI_SIMPLE_TEXT_OUTPUT_MODE
{
	INT32 MaxMode; ///< QueryMode()和SetMode()支持的模式数量。
	/* vvv 当前设置 vvv */
	INT32 Mode; ///< 输出设备的文本模式。
	INT32 Attribute; ///< 当前字符输出属性。
	INT32 CursorColumn; ///< 光标所在的列。
	INT32 CursorRow; ///< 光标所在的行。
	INT32 CursorVisible; ///< 光标当前是否可见。
};

/**
 * @struct EFI_SIMPLE_TEXT_OUTPUT_PROTOCOL
 * 
 * @brief SIMPLE_TEXT_OUTPUT协议用于控制基于文本的输出设备。\n
 *        这是作为ConsoleOut或StandardError设备提供的任何句柄所必需的最低协议。\n
 *        此外，此类设备支持的最低文本模式至少为80 x 25个字符。
 */
struct EFI_SIMPLE_TEXT_OUTPUT_PROTOCOL
{
	EFI_TEXT_RESET Reset;
	EFI_TEXT_STRING OutputString;
	EFI_TEXT_TEST_STRING TestString;
	EFI_TEXT_QUERY_MODE QueryMode;
	EFI_TEXT_SET_MODE SetMode;
	EFI_TEXT_SET_ATTRIBUTE SetAttribute;
	EFI_TEXT_CLEAR_SCREEN ClearScreen;
	EFI_TEXT_SET_CURSOR_POSITION SetCursorPosition;
	EFI_TEXT_ENABLE_CURSOR EnableCursor;
	EFI_SIMPLE_TEXT_OUTPUT_MODE* Mode; ///< 指向SIMPLE_TEXT_OUTPUT_MODE数据的指针。
};

extern EFI_GUID gEfiSimpleTextOutProtocolGuid;

#endif
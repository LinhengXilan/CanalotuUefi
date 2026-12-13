/**
 * @file Include/Base.h
 * @author LinhengXilan
 * @version 0.0.0.8
 * @date 2026-12-13
 * 
 * @brief MdePkg中base类型模块的根包含文件。
 *        这是任何base类型模块的包含文件。
 *        base模块只使用通过这个包含文件定义的类型并且能轻松移植到X64环境。
 *        MdePkg中有一组的基础库，可用于实现基础模块。
 *  
 * @copyright Copyright (c) 2006 - 2021, Intel Corporation. All rights reserved.<BR>
 *            Portions copyright (c) 2008 - 2009, Apple Inc. All rights reserved.<BR>
 *            Copyright (c) 2026 LinhengXilan.
 *            SPDX-License-Identifier: BSD-2-Clause-Patent
 */

#ifndef __BASE_H__
#define __BASE_H__

#include <ProcessorBind.h>

/**
 * @brief 应与ANALYZER_NORETURN配合使用，以避免出现'noreturn'返回警告。
 */
#ifndef ANALYZER_UNREACHABLE
/**
 * @brief 向分析器表明此调用不可达。\n
 *        这不包括编译器。
 */
#define ANALYZER_UNREACHABLE()
#endif

/**
 * @brief 在所有编译器和链接器优化完成后，如果没有任何对该全局变量的引用，则将其从链接映像中删除。
 */
#define GLOBAL_REMOVE_IF_UNREFERENCED

/**
 * @brief 包含唯一标识符值的128位缓冲区。\n
 *        除非另有说明，否则按64位边界对齐。
 */
struct GUID
{
	UINT32 Data1;
	UINT16 Data2;
	UINT16 Data3;
	UINT8 Data4[8];
};

/**
 * @brief 未声明类型。
 */
using VOID = void;

/**
 * @brief 将数据传递给函数。
 */
#define IN

/**
 * @brief 函数返回了数据。
 */
#define OUT

/**
 * @brief 将参数传递给函数是可选的，如果未提供值，则传递NULL。
 */
#define OPTIONAL

/**
 * @brief 布尔真值。\n
 *        UEFI规范将此值定义为1，但此形式更具可移植性。
 */
constexpr BOOLEAN TRUE = 1 == 1;

/**
 * @brief 布尔假值。\n
 *        UEFI规范将此值定义为0，但此形式更具可移植性。
 */
constexpr BOOLEAN FALSE = 0 == 1;

/**
 * @brief 空指针
 */
#define NULL nullptr

/**
 * @brief 空字符。
 */
constexpr CHAR16 CHAR_NULL = 0x0000;

/**
 * @brief 常见UEFI数据类型的最大值。
 */
constexpr INT8   MAX_INT8	= 0x7F;
constexpr UINT8  MAX_UINT8  = 0xFF;
constexpr INT16  MAX_INT16  = 0x7FFF;
constexpr UINT16 MAX_UINT16 = 0xFFFF;
constexpr INT32  MAX_INT32  = 0x7FFFFFFF;
constexpr UINT32 MAX_UINT32 = 0xFFFFFFFF;
constexpr INT64  MAX_INT64  = 0x7FFFFFFFFFFFFFFFULL;
constexpr UINT64 MAX_UINT64 = 0xFFFFFFFFFFFFFFFFULL;

/**
 * @brief 有符号UEFI数据类型的最小值。
 */
constexpr INT8 MIN_INT8  = -127 - 1;
constexpr INT16 MIN_INT16 = -32767 - 1;
constexpr INT32 MIN_INT32 = -2147483647 - 1;
constexpr INT64 MIN_INT64 = -9223372036854775807LL - 1;

constexpr UINT32 BIT0  = 0x00000001;
constexpr UINT32 BIT1  = 0x00000002;
constexpr UINT32 BIT2  = 0x00000004;
constexpr UINT32 BIT3  = 0x00000008;
constexpr UINT32 BIT4  = 0x00000010;
constexpr UINT32 BIT5  = 0x00000020;
constexpr UINT32 BIT6  = 0x00000040;
constexpr UINT32 BIT7  = 0x00000080;
constexpr UINT32 BIT8  = 0x00000100;
constexpr UINT32 BIT9  = 0x00000200;
constexpr UINT32 BIT10 = 0x00000400;
constexpr UINT32 BIT11 = 0x00000800;
constexpr UINT32 BIT12 = 0x00001000;
constexpr UINT32 BIT13 = 0x00002000;
constexpr UINT32 BIT14 = 0x00004000;
constexpr UINT32 BIT15 = 0x00008000;
constexpr UINT32 BIT16 = 0x00010000;
constexpr UINT32 BIT17 = 0x00020000;
constexpr UINT32 BIT18 = 0x00040000;
constexpr UINT32 BIT19 = 0x00080000;
constexpr UINT32 BIT20 = 0x00100000;
constexpr UINT32 BIT21 = 0x00200000;
constexpr UINT32 BIT22 = 0x00400000;
constexpr UINT32 BIT23 = 0x00800000;
constexpr UINT32 BIT24 = 0x01000000;
constexpr UINT32 BIT25 = 0x02000000;
constexpr UINT32 BIT26 = 0x04000000;
constexpr UINT32 BIT27 = 0x08000000;
constexpr UINT32 BIT28 = 0x10000000;
constexpr UINT32 BIT29 = 0x20000000;
constexpr UINT32 BIT30 = 0x40000000;
constexpr UINT32 BIT31 = 0x80000000;
constexpr UINT64 BIT32 = 0x0000000100000000ull;
constexpr UINT64 BIT33 = 0x0000000200000000ull;
constexpr UINT64 BIT34 = 0x0000000400000000ull;
constexpr UINT64 BIT35 = 0x0000000800000000ull;
constexpr UINT64 BIT36 = 0x0000001000000000ull;
constexpr UINT64 BIT37 = 0x0000002000000000ull;
constexpr UINT64 BIT38 = 0x0000004000000000ull;
constexpr UINT64 BIT39 = 0x0000008000000000ull;
constexpr UINT64 BIT40 = 0x0000010000000000ull;
constexpr UINT64 BIT41 = 0x0000020000000000ull;
constexpr UINT64 BIT42 = 0x0000040000000000ull;
constexpr UINT64 BIT43 = 0x0000080000000000ull;
constexpr UINT64 BIT44 = 0x0000100000000000ull;
constexpr UINT64 BIT45 = 0x0000200000000000ull;
constexpr UINT64 BIT46 = 0x0000400000000000ull;
constexpr UINT64 BIT47 = 0x0000800000000000ull;
constexpr UINT64 BIT48 = 0x0001000000000000ull;
constexpr UINT64 BIT49 = 0x0002000000000000ull;
constexpr UINT64 BIT50 = 0x0004000000000000ull;
constexpr UINT64 BIT51 = 0x0008000000000000ull;
constexpr UINT64 BIT52 = 0x0010000000000000ull;
constexpr UINT64 BIT53 = 0x0020000000000000ull;
constexpr UINT64 BIT54 = 0x0040000000000000ull;
constexpr UINT64 BIT55 = 0x0080000000000000ull;
constexpr UINT64 BIT56 = 0x0100000000000000ull;
constexpr UINT64 BIT57 = 0x0200000000000000ull;
constexpr UINT64 BIT58 = 0x0400000000000000ull;
constexpr UINT64 BIT59 = 0x0800000000000000ull;
constexpr UINT64 BIT60 = 0x1000000000000000ull;
constexpr UINT64 BIT61 = 0x2000000000000000ull;
constexpr UINT64 BIT62 = 0x4000000000000000ull;
constexpr UINT64 BIT63 = 0x8000000000000000ull;



/**
 * @brief 返回参数按sizeof (UINTN)对齐后的大小。
 *
 * @param n 要对齐的参数大小。
 *
 * @return 对齐后的大小。
 */
#define _INT_SIZE_OF(n) ((sizeof(n) + sizeof(UINTN) - 1) & ~(sizeof(UINTN) - 1))

/**
 * @brief 用于遍历参数列表的变量。\n
 *        此类型可能因实现而异，可以是数组或结构体。
 */
using VA_LIST = CHAR8*;

/**
 * @brief 根据紧接在可变参数列表之前的参数名，获取指向可变参数列表开头的指针。\n
 *        此函数将Marker初始化为指向紧跟在Parameter之后的可变参数列表的开头。\n
 *        计算参数列表中下一个参数指针的方法遵循EFIAPI ABI，具体由CPU决定。
 *
 * @param Marker    用于遍历参数列表的VA_LIST。
 * @param Parameter 紧接在可变参数列表之前的参数名。
 *
 * @return 指向可变参数列表开头的指针。
 */
#define VA_START(Marker, Parameter) (Marker = (VA_LIST) ((UINTN) & (Parameter) + _INT_SIZE_OF(Parameter)))

/**
 * @brief 从可变参数列表中返回指定类型的参数，并更新指向可变参数列表的指针使其指向下一个参数。\n
 *        此函数从Marker指定的可变参数列表开头返回TYPE指定类型的参数。\n
 *        随后Marker被更新为指向可变参数列表中的下一个参数。\n
 *        计算参数列表中下一个参数指针的方法遵循EFIAPI ABI，具体由CPU决定。
 *
 * @param Marker 用于遍历参数列表的VA_LIST。
 * @param TYPE   要从可变参数列表开头获取的参数类型。
 *
 * @return 由TYPE指定类型的参数。
 */
#define VA_ARG(Marker, TYPE) (*(TYPE*)((Marker += _INT_SIZE_OF(TYPE)) - _INT_SIZE_OF(TYPE)))

/**
 * @brief 终止可变参数列表的使用。\n
 *        此函数对Marker进行初始化，使其不能再与VA_ARG()一起使用。\n
 *        使用此宏后，访问可变参数列表的唯一方法是再次使用VA_START()。
 *
 * @param Marker 用于遍历参数列表的VA_LIST。
 */
#define VA_END(Marker) (Marker = (VA_LIST)0)

/**
 * @brief 指向存储在内存缓冲区中的可变参数列表开头的指针。等同于UINT8 *。
 */
using BASE_LIST = UINTN*;

/**
 * @brief 以sizeof(UINTN)为单位返回数据类型的大小，并向上取整到最近的UINTN边界。
 *
 * @param TYPE 要确定大小的数据类型。
 *
 * @return TYPE的大小，以sizeof (UINTN)为单位向上取整到最近的UINTN边界。
 */
#define _BASE_INT_SIZE_OF(TYPE)  ((sizeof(TYPE) + sizeof(UINTN) - 1) / sizeof(UINTN))

/**
 * @brief 从可变参数列表中返回指定类型的参数，并更新指向可变参数列表的指针使其指向下一个参数。
 *
 * @note 此函数从Marker指定的可变参数列表开头返回TYPE指定类型的参数。\n
 *       随后Marker被更新为指向可变参数列表中的下一个参数。\n
 *       计算参数列表中下一个参数指针的方法遵循EFIAPI ABI，具体由CPU决定。
 *
 * @param Marker 指向可变参数列表开头的指针。
 * @param TYPE   要从可变参数列表开头获取的参数类型。
 *
 * @return 由TYPE指定类型的参数。
 */
#define BASE_ARG(Marker, TYPE)  (*(TYPE*)((Marker += _BASE_INT_SIZE_OF(TYPE)) - _BASE_INT_SIZE_OF(TYPE)))

/**
 * @brief 所有执行阶段通用的状态码。
 */
using RETURN_STATUS = UINTN;

/**
 * @brief 生成一个最高位被置位的RETURN_STATUS错误码。
 *
 * @param [in] StatusCode 要转换为错误码的状态码值。\n
 *                        必须在0x00000000..0x7FFFFFFF范围内。
 *
 * @return 将StatusCode的最高位置位后得到的值。
 */
constexpr RETURN_STATUS ENCODE_ERROR(const UINT64 StatusCode) { return MAX_BIT | StatusCode; }

/**
 * @brief 生成一个最高位被清零的RETURN_STATUS警告码。
 *
 * @param [in] StatusCode 要转换为警告码的状态码值。\n
 *                        必须在0x00000000..0x7FFFFFFF范围内。
 *
 * @return StatusCode的最高位被清零后的值。
 */
constexpr RETURN_STATUS ENCODE_WARNING(const UINT64 StatusCode) { return StatusCode; }

/**
 * @brief 判断指定的RETURN_STATUS状态码是否为错误码。
 *
 * @param [in] StatusCode 要评估的状态码值。
 *
 * @retval TRUE  StatusCode的最高位已置位。
 * @retval FALSE StatusCode的最高位已清零。
 */
constexpr BOOLEAN RETURN_ERROR(UINT64 StatusCode) { return StatusCode >= MAX_BIT; }

/**
 * @brief 操作已成功完成。
 */
constexpr RETURN_STATUS RETURN_SUCCESS = 0;

/**
 * @brief 映像加载失败。
 */
constexpr RETURN_STATUS RETURN_LOAD_ERROR = ENCODE_ERROR(1);

/**
 * @brief 参数不正确。
 */
constexpr RETURN_STATUS RETURN_INVALID_PARAMETER = ENCODE_ERROR(2);

/**
 * @brief 不支持该操作。
 */
constexpr RETURN_STATUS RETURN_UNSUPPORTED = ENCODE_ERROR(3);

/**
 * @brief 缓冲区的大小不符合请求要求。
 */
constexpr RETURN_STATUS RETURN_BAD_BUFFER_SIZE = ENCODE_ERROR(4);

/**
 * @brief 缓冲区不够大，无法容纳所请求的数据。\n
 *        发生此错误时，所需的缓冲区大小将在相应参数中返回。
 */
constexpr RETURN_STATUS RETURN_BUFFER_TOO_SMALL = ENCODE_ERROR(5);

/**
 * @brief 返回时没有待处理的数据。
 */
constexpr RETURN_STATUS RETURN_NOT_READY = ENCODE_ERROR(6);

/**
 * @brief 物理设备在尝试执行操作时报告了错误。
 */
constexpr RETURN_STATUS RETURN_DEVICE_ERROR = ENCODE_ERROR(7);

/**
 * @brief 无法写入该设备。
 */
constexpr RETURN_STATUS RETURN_WRITE_PROTECTED = ENCODE_ERROR(8);

/**
 * @brief 资源已耗尽。
 */
constexpr RETURN_STATUS RETURN_OUT_OF_RESOURCES = ENCODE_ERROR(9);

/**
 * @brief 检测到文件系统不一致，导致操作失败。
 */
constexpr RETURN_STATUS RETURN_VOLUME_CORRUPTED = ENCODE_ERROR(10);

/**
 * @brief 文件系统上没有更多空间。
 */
constexpr RETURN_STATUS RETURN_VOLUME_FULL = ENCODE_ERROR(11);

/**
 * @brief 设备中没有任何介质可用于执行操作。
 */
constexpr RETURN_STATUS RETURN_NO_MEDIA = ENCODE_ERROR(12);

/**
 * @brief 自上次访问以来，设备中的介质已发生变化。
 */
constexpr RETURN_STATUS RETURN_MEDIA_CHANGED = ENCODE_ERROR(13);

/**
 * @brief 未找到该项。
 */
constexpr RETURN_STATUS RETURN_NOT_FOUND = ENCODE_ERROR(14);

/**
 * @brief 访问被拒绝。
 */
constexpr RETURN_STATUS RETURN_ACCESS_DENIED = ENCODE_ERROR(15);

/**
 * @brief 未找到服务器，或服务器未响应该请求。
 */
constexpr RETURN_STATUS RETURN_NO_RESPONSE = ENCODE_ERROR(16);

/**
 * @brief 该设备的映射不存在。
 */
constexpr RETURN_STATUS RETURN_NO_MAPPING = ENCODE_ERROR(17);

/**
 * @brief 超时时间已过。
 */
constexpr RETURN_STATUS RETURN_TIMEOUT = ENCODE_ERROR(18);

/**
 * @brief 该协议尚未启动。
 */
constexpr RETURN_STATUS RETURN_NOT_STARTED = ENCODE_ERROR(19);

/**
 * @brief 该协议已经启动。
 */
constexpr RETURN_STATUS RETURN_ALREADY_STARTED = ENCODE_ERROR(20);

/**
 * @brief 操作已中止。
 */
constexpr RETURN_STATUS RETURN_ABORTED = ENCODE_ERROR(21);

/**
 * @brief 网络操作期间发生了ICMP错误。
 */
constexpr RETURN_STATUS RETURN_ICMP_ERROR = ENCODE_ERROR(22);

/**
 * @brief 网络操作期间发生了TFTP错误。
 */
constexpr RETURN_STATUS RETURN_TFTP_ERROR = ENCODE_ERROR(23);

/**
 * @brief 网络操作期间发生了协议错误。
 */
constexpr RETURN_STATUS RETURN_PROTOCOL_ERROR = ENCODE_ERROR(24);

/**
 * @brief 函数遇到了与调用者请求的版本不兼容的内部版本。
 */
constexpr RETURN_STATUS RETURN_INCOMPATIBLE_VERSION = ENCODE_ERROR(25);

/**
 * @brief 由于安全违规，该函数未被执行。
 */
constexpr RETURN_STATUS RETURN_SECURITY_VIOLATION = ENCODE_ERROR(26);

/**
 * @brief 检测到CRC错误。
 */
constexpr RETURN_STATUS RETURN_CRC_ERROR = ENCODE_ERROR(27);

/**
 * @brief 已到达介质的开头或结尾。
 */
constexpr RETURN_STATUS RETURN_END_OF_MEDIA = ENCODE_ERROR(28);

/**
 * @brief 已到达文件末尾。
 */
constexpr RETURN_STATUS RETURN_END_OF_FILE = ENCODE_ERROR(31);

/**
 * @brief 指定的语言无效。
 */
constexpr RETURN_STATUS RETURN_INVALID_LANGUAGE = ENCODE_ERROR(32);

/**
 * @brief 数据的安全状态未知或已受损，必须更新或替换数据以恢复有效的安全状态。
 */
constexpr RETURN_STATUS RETURN_COMPROMISED_DATA = ENCODE_ERROR(33);

/**
 * @brief 存在地址冲突的地址分配。
 */
constexpr RETURN_STATUS RETURN_IP_ADDRESS_CONFLICT = ENCODE_ERROR(34);

/**
 * @brief 网络操作期间发生了HTTP错误。
 */
constexpr RETURN_STATUS RETURN_HTTP_ERROR = ENCODE_ERROR(35);

/**
 * @brief 字符串包含一个或多个设备无法呈现的字符，这些字符已被跳过。
 */
constexpr RETURN_STATUS RETURN_WARN_UNKNOWN_GLYPH = ENCODE_WARNING(1);

/**
 * @brief 句柄已关闭，但文件未被删除。
 */
constexpr RETURN_STATUS RETURN_WARN_DELETE_FAILURE = ENCODE_WARNING(2);

/**
 * @brief 句柄已关闭，但文件数据未被正确刷新。
 */
constexpr RETURN_STATUS RETURN_WARN_WRITE_FAILURE = ENCODE_WARNING(3);

/**
 * @brief 结果缓冲区太小，数据已被截断为缓冲区大小。
 */
constexpr RETURN_STATUS RETURN_WARN_BUFFER_TOO_SMALL = ENCODE_WARNING(4);

/**
 * @brief 数据未在本地策略为此类数据规定的时间范围内更新。
 */
constexpr RETURN_STATUS RETURN_WARN_STALE_DATA = ENCODE_WARNING(5);

/**
 * @brief 结果缓冲区包含符合UEFI规范的文件系统。
 */
constexpr RETURN_STATUS RETURN_WARN_FILE_SYSTEM = ENCODE_WARNING(6);

/**
 * @brief 该操作将跨越系统重置进行处理。
 */
constexpr RETURN_STATUS RETURN_WARN_RESET_REQUIRED = ENCODE_WARNING(7);

/**
 * @brief 返回由2个ASCII字符构造的16位签名。\n
 *        此宏返回由A和B指定的两个ASCII字符构造的16位值。
 *
 * @param A 第一个ASCII字符。
 * @param B 第二个ASCII字符。
 *
 * @return 由A和B指定的两个ASCII字符构造的16位值。
 */
constexpr UINT16 SIGNATURE_16(UINT8 A, UINT8 B) { return static_cast<UINT16>(A | (B << 8)); }

/**
 * @brief 返回由4个ASCII字符构造的32位签名。\n
 *        此宏返回由A、B、C和D指定的四个ASCII字符构造的32位值。
 *
 * @param A 第一个ASCII字符。
 * @param B 第二个ASCII字符。
 * @param C 第三个ASCII字符。
 * @param D 第四个ASCII字符。
 *
 * @return 由A、B、C和D指定的四个ASCII字符构造的32位值。
 */
constexpr UINT32 SIGNATURE_32(UINT8 A, UINT8 B, UINT8 C, UINT8 D) { return static_cast<UINT32>(SIGNATURE_16(A, B) | (SIGNATURE_16(C, D) << 16)); }

/**
 * @brief 返回由8个ASCII字符构造的64位签名。\n
 *        此宏返回由A、B、C、D、E、F、G和H指定的八个ASCII字符构造的64位值。
 *
 * @param A 第一个ASCII字符。
 * @param B 第二个ASCII字符。
 * @param C 第三个ASCII字符。
 * @param D 第四个ASCII字符。
 * @param E 第五个ASCII字符。
 * @param F 第六个ASCII字符。
 * @param G 第七个ASCII字符。
 * @param H 第八个ASCII字符。
 *
 * @return 由A、B、C、D、E、F、G和H指定的八个ASCII字符构造的64位值。
 */
constexpr UINT64 SIGNATURE_64(UINT8 A, UINT8 B, UINT8 C, UINT8 D, UINT8 E, UINT8 F, UINT8 G, UINT8 H) { return SIGNATURE_32(A, B, C, D) | (static_cast<UINT64>(SIGNATURE_32(E, F, G, H)) << 32); }

#endif
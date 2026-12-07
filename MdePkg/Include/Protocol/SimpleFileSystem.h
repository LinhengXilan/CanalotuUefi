/**
 * @file Include/Protocol/SimpleFileSystem.h
 * @author LinhengXilan
 * @version 0.0.0.2
 * @date 2026-12-5
 *
 * @brief UEFI 2.0规范中定义的SimpleFileSystem协议。\n
 *        该协议是对UEFI 2.0中规定的FAT（12、16、32）文件系统的编程式访问接口。\n
 *        它也可用于抽象FAT之外的文件系统。
 *
 * @note UEFI 2.0可以从SimpleFileSystem中包含的任意合法EFI映像启动。
 *
 * @copyright Copyright (c) 2006 - 2018, Intel Corporation. All rights reserved.<BR>
 *            Copyright (c) 2026 LinhengXilan.
 *            SPDX-License-Identifier: BSD-2-Clause-Patent
 */

#ifndef __PROTOCOL_SIMPLEFILESYSTEM_H__
#define __PROTOCOL_SIMPLEFILESYSTEM_H__

#include <Uefi/UefiBaseType.h>

INLINE CONSTEXPR EFI_GUID EFI_SIMPLE_FILE_SYSTEM_PROTOCOL_GUID = { 0x964e5b22, 0x6459, 0x11d2,{ 0x8e, 0x39, 0x0, 0xa0, 0xc9, 0x69, 0x72, 0x3b } };

struct EFI_SIMPLE_FILE_SYSTEM_PROTOCOL;
struct EFI_FILE_PROTOCOL;

/**
 * @brief 打开卷上的根目录。
 *
 * @param [in]  This 指向要打开根目录的卷的指针。
 * @param [out] Root 指向用于返回根目录已打开文件句柄的位置的指针。
 *
 * @retval EFI_SUCCESS          设备已打开。
 * @retval EFI_UNSUPPORTED      该卷不支持所请求的文件系统类型。
 * @retval EFI_NO_MEDIA         设备中没有介质。
 * @retval EFI_DEVICE_ERROR     设备报告了错误。
 * @retval EFI_VOLUME_CORRUPTED 文件系统结构已损坏。
 * @retval EFI_ACCESS_DENIED    服务拒绝对文件的访问。
 * @retval EFI_OUT_OF_RESOURCES 由于资源不足，卷未打开。
 * @retval EFI_MEDIA_CHANGED    设备中换入了不同的介质，或介质已不再受支持。\n
 *                              该卷的所有现有文件句柄均不再有效。\n
 *                              要访问新介质上的文件，必须通过OpenVolume()重新打开该卷。
 */
using EFI_SIMPLE_FILE_SYSTEM_PROTOCOL_OPEN_VOLUME = EFI_STATUS(EFIAPI*)(IN EFI_SIMPLE_FILE_SYSTEM_PROTOCOL* This, OUT EFI_FILE_PROTOCOL** Root);

CONSTEXPR UINT64 EFI_SIMPLE_FILE_SYSTEM_PROTOCOL_REVISION = 0x00010000;

struct EFI_SIMPLE_FILE_SYSTEM_PROTOCOL
{
	UINT64 Revision; ///< EFI_SIMPLE_FILE_SYSTEM_PROTOCOL的版本。\n
					 ///< 本规范规定的版本为0x00010000。\n
					 ///< 所有未来修订版本都必须向后兼容。
	EFI_SIMPLE_FILE_SYSTEM_PROTOCOL_OPEN_VOLUME OpenVolume;
};

/**
 * @brief 相对于源文件的位置打开一个新文件。
 *
 * @param [in]  This       指向EFI_FILE_PROTOCOL实例的指针，该实例是源位置的文件句柄。\n
 *                         通常是一个已打开的目录句柄。
 * @param [out] NewHandle  指向用于返回新文件已打开句柄的位置的指针。
 * @param [in]  FileName   要打开的文件的以Null结尾的名称字符串。\n
 *                         文件名可以包含以下路径修饰符："\"、"."和".."。
 * @param [in]  OpenMode   打开文件的模式。\n
 *                         唯一有效的打开组合是：只读、读/写、创建/读/写。
 * @param [in]  Attributes 仅对EFI_FILE_MODE_CREATE有效，此时这些是新创建文件的属性位。
 *
 * @retval EFI_SUCCESS          文件已打开。
 * @retval EFI_NOT_FOUND        在设备上找不到指定的文件。
 * @retval EFI_NO_MEDIA         设备中没有介质。
 * @retval EFI_MEDIA_CHANGED    设备中换入了不同的介质，或介质已不再受支持。
 * @retval EFI_DEVICE_ERROR     设备报告了错误。
 * @retval EFI_VOLUME_CORRUPTED 文件系统结构已损坏。
 * @retval EFI_WRITE_PROTECTED  介质受写保护时，试图创建文件或以写方式打开文件。
 * @retval EFI_ACCESS_DENIED    服务拒绝对文件的访问。
 * @retval EFI_OUT_OF_RESOURCES 没有足够的资源可用于打开该文件。
 * @retval EFI_VOLUME_FULL      卷已满。
 */
using EFI_FILE_OPEN = EFI_STATUS(EFIAPI*)(IN EFI_FILE_PROTOCOL* This, OUT EFI_FILE_PROTOCOL** NewHandle, IN CHAR16* FileName, IN UINT64 OpenMode, IN UINT64 Attributes);

//
// 打开模式
//
CONSTEXPR UINT64 EFI_FILE_MODE_READ   = 0x0000000000000001ull;
CONSTEXPR UINT64 EFI_FILE_MODE_WRITE  = 0x0000000000000002ull;
CONSTEXPR UINT64 EFI_FILE_MODE_CREATE = 0x8000000000000000ull;

//
// 文件属性
//
CONSTEXPR UINT64 EFI_FILE_READ_ONLY  = 0x0000000000000001ull;
CONSTEXPR UINT64 EFI_FILE_HIDDEN     = 0x0000000000000002ull;
CONSTEXPR UINT64 EFI_FILE_SYSTEM     = 0x0000000000000004ull;
CONSTEXPR UINT64 EFI_FILE_RESERVED   = 0x0000000000000008ull;
CONSTEXPR UINT64 EFI_FILE_DIRECTORY  = 0x0000000000000010ull;
CONSTEXPR UINT64 EFI_FILE_ARCHIVE    = 0x0000000000000020ull;
CONSTEXPR UINT64 EFI_FILE_VALID_ATTR = 0x0000000000000037ull;

/**
 * @brief 关闭指定的文件句柄。
 *
 * @param [in] This 指向要关闭的文件句柄的EFI_FILE_PROTOCOL实例的指针。
 *
 * @retval EFI_SUCCESS 文件已关闭。
 */
using EFI_FILE_CLOSE = EFI_STATUS(EFIAPI*)(IN EFI_FILE_PROTOCOL* This);

/**
 * @brief 关闭并删除文件句柄。
 *
 * @param [in] This 指向要删除的文件的句柄的EFI_FILE_PROTOCOL实例的指针。
 *
 * @retval EFI_SUCCESS             文件已关闭并删除，且句柄已关闭。
 * @retval EFI_WARN_DELETE_FAILURE 句柄已关闭，但文件未被删除。
 */
using EFI_FILE_DELETE = EFI_STATUS(EFIAPI*)(IN EFI_FILE_PROTOCOL* This);

/**
 * @brief 从文件读取数据。
 *
 * @param [in]      This       指向要读取数据的文件句柄的EFI_FILE_PROTOCOL实例的指针。
 * @param [in, out] BufferSize 在输入时，是Buffer的大小。在输出时，是Buffer中返回的数据量。\n
 *                             两种情况下的尺寸均以字节为单位。
 * @param [out]     Buffer     用于接收所读取数据的缓冲区。
 *
 * @retval EFI_SUCCESS          已读取数据。
 * @retval EFI_NO_MEDIA         设备中没有介质。
 * @retval EFI_DEVICE_ERROR     设备报告了错误。
 * @retval EFI_DEVICE_ERROR     试图从已删除的文件读取数据。
 * @retval EFI_DEVICE_ERROR     进入时当前文件位置已超过文件末尾。
 * @retval EFI_VOLUME_CORRUPTED 文件系统结构已损坏。
 * @retval EFI_BUFFER_TOO_SMALL BufferSize太小，无法读取当前目录项。\n
 *                              BufferSize已更新为完成请求所需的大小。
 */
using EFI_FILE_READ = EFI_STATUS(EFIAPI*)(IN EFI_FILE_PROTOCOL* This, IN OUT UINTN* BufferSize, OUT VOID* Buffer);

/**
 * @brief 向文件写入数据。
 *
 * @param [in]      This       指向要写入数据的文件句柄的EFI_FILE_PROTOCOL实例的指针。
 * @param [in, out] BufferSize 在输入时，是Buffer的大小。在输出时，是实际写入的数据量。\n
 *                             两种情况下的尺寸均以字节为单位。
 * @param [in]      Buffer     要写入的数据缓冲区。
 *
 * @retval EFI_SUCCESS          已写入数据。
 * @retval EFI_UNSUPPORTED      不支持对打开的目录文件进行写入。
 * @retval EFI_NO_MEDIA         设备中没有介质。
 * @retval EFI_DEVICE_ERROR     设备报告了错误。
 * @retval EFI_DEVICE_ERROR     试图向已删除的文件写入数据。
 * @retval EFI_VOLUME_CORRUPTED 文件系统结构已损坏。
 * @retval EFI_WRITE_PROTECTED  文件或介质受写保护。
 * @retval EFI_ACCESS_DENIED    文件是以只读方式打开的。
 * @retval EFI_VOLUME_FULL      卷已满。
 */
using EFI_FILE_WRITE = EFI_STATUS(EFIAPI*)(IN EFI_FILE_PROTOCOL* This, IN OUT UINTN* BufferSize, IN VOID* Buffer);

/**
 * @brief 返回文件当前位置。
 *
 * @param [in]  This     指向要获取当前位置的文件句柄的EFI_FILE_PROTOCOL实例的指针。
 * @param [out] Position 用于返回文件当前位置值的地址。
 *
 * @retval EFI_SUCCESS      已返回位置。
 * @retval EFI_UNSUPPORTED  该请求对打开的目录无效。
 * @retval EFI_DEVICE_ERROR 试图获取已删除文件的位置。
 */
using EFI_FILE_GET_POSITION = EFI_STATUS(EFIAPI*)(IN EFI_FILE_PROTOCOL* This, OUT UINT64* Position);

/**
 * @brief 设置文件当前位置。
 *
 * @param [in] This     指向要设置请求位置的文件句柄的EFI_FILE_PROTOCOL实例的指针。
 * @param [in] Position 从文件起始处算起要设置的字节位置。
 *
 * @retval EFI_SUCCESS      位置已设置。
 * @retval EFI_UNSUPPORTED  对打开的目录设置非零位置无效。
 * @retval EFI_DEVICE_ERROR 试图设置已删除文件的位置。
 */
using EFI_FILE_SET_POSITION = EFI_STATUS(EFIAPI*)(IN EFI_FILE_PROTOCOL* This, IN UINT64 Position);

/**
 * @brief 返回文件的信息。
 *
 * @param [in]      This            指向所请求信息所属的文件句柄的EFI_FILE_PROTOCOL实例的指针。
 * @param [in]      InformationType 所请求信息的类型标识。
 * @param [in, out] BufferSize      在输入时，是Buffer的大小。在输出时，是Buffer中返回的数据量。\n
 *                                  两种情况下的尺寸均以字节为单位。
 * @param [out]     Buffer          指向要返回的数据缓冲区的指针。缓冲区类型由InformationType指示。
 *
 * @retval EFI_SUCCESS          已返回信息。
 * @retval EFI_UNSUPPORTED      InformationType未知。
 * @retval EFI_NO_MEDIA         设备中没有介质。
 * @retval EFI_DEVICE_ERROR     设备报告了错误。
 * @retval EFI_VOLUME_CORRUPTED 文件系统结构已损坏。
 * @retval EFI_BUFFER_TOO_SMALL BufferSize太小，无法读取当前目录项。\n
 *                              BufferSize已更新为完成请求所需的大小。
 */
using EFI_FILE_GET_INFO = EFI_STATUS(EFIAPI*)(IN EFI_FILE_PROTOCOL* This, IN EFI_GUID* InformationType, IN OUT UINTN* BufferSize, OUT VOID* Buffer);

/**
 * @brief 设置文件的信息。
 *
 * @param [in] This            指向所设置信息所属的文件句柄的EFI_FILE_PROTOCOL实例的指针。
 * @param [in] InformationType 所设置信息的类型标识。
 * @param [in] BufferSize      Buffer的大小（以字节为单位）。
 * @param [in] Buffer          指向要写入的数据缓冲区的指针。缓冲区类型由InformationType指示。
 *
 * @retval EFI_SUCCESS          信息已设置。
 * @retval EFI_UNSUPPORTED      InformationType未知。
 * @retval EFI_NO_MEDIA         设备中没有介质。
 * @retval EFI_DEVICE_ERROR     设备报告了错误。
 * @retval EFI_VOLUME_CORRUPTED 文件系统结构已损坏。
 * @retval EFI_WRITE_PROTECTED  InformationType为EFI_FILE_INFO_ID且介质为只读。
 * @retval EFI_WRITE_PROTECTED  InformationType为EFI_FILE_PROTOCOL_SYSTEM_INFO_ID且介质为只读。
 * @retval EFI_WRITE_PROTECTED  InformationType为EFI_FILE_SYSTEM_VOLUME_LABEL_ID且介质为只读。
 * @retval EFI_ACCESS_DENIED    试图将文件重命名为已存在的文件。
 * @retval EFI_ACCESS_DENIED    试图更改EFI_FILE_DIRECTORY属性。
 * @retval EFI_ACCESS_DENIED    试图更改目录的大小。
 * @retval EFI_ACCESS_DENIED    InformationType为EFI_FILE_INFO_ID，文件以只读方式打开，\n
 *                              且试图修改除Attribute之外的字段。
 * @retval EFI_VOLUME_FULL      卷已满。
 * @retval EFI_BAD_BUFFER_SIZE  BufferSize小于InformationType所指示类型的大小。
 */
using EFI_FILE_SET_INFO = EFI_STATUS(EFIAPI*)(IN EFI_FILE_PROTOCOL* This, IN EFI_GUID* InformationType, IN UINTN BufferSize, IN VOID* Buffer);

/**
 * @brief 将文件中所有已修改的数据刷新到设备。
 *
 * @param [in] This 指向要刷新的文件句柄的EFI_FILE_PROTOCOL实例的指针。
 *
 * @retval EFI_SUCCESS          数据已刷新。
 * @retval EFI_NO_MEDIA         设备中没有介质。
 * @retval EFI_DEVICE_ERROR     设备报告了错误。
 * @retval EFI_VOLUME_CORRUPTED 文件系统结构已损坏。
 * @retval EFI_WRITE_PROTECTED  文件或介质受写保护。
 * @retval EFI_ACCESS_DENIED    文件是以只读方式打开的。
 * @retval EFI_VOLUME_FULL      卷已满。
 */
using EFI_FILE_FLUSH = EFI_STATUS(EFIAPI*)(IN EFI_FILE_PROTOCOL* This);

struct EFI_FILE_IO_TOKEN
{
	EFI_EVENT Event; ///< 如果Event为NULL，则执行阻塞式I/O。\n
	                 ///< 如果Event不为NULL且支持非阻塞I/O，则执行非阻塞I/O，\n
	                 ///< 并在读取请求完成时触发Event。\n
	                 ///< 调用者必须准备好处理与Event关联的回调在原始异步I/O请求调用返回之前发生的情况。
	EFI_STATUS Status; ///< 定义已触发的事件是否遇到错误。
	UINTN BufferSize; ///< 对于OpenEx()：未使用，忽略。\n
	                  ///< 对于ReadEx()：在输入时，是Buffer的大小。在输出时，是Buffer中返回的数据量。\n
	                  ///<              两种情况下的尺寸均以字节为单位。\n
	                  ///< 对于WriteEx()：在输入时，是Buffer的大小。在输出时，是实际写入的数据量。\n
	                  ///<               两种情况下的尺寸均以字节为单位。\n
	                  ///< 对于FlushEx()：未使用，忽略。
	VOID* Buffer; ///< 对于OpenEx()：未使用，忽略。\n
	              ///< 对于ReadEx()：读取数据的目标缓冲区。\n
	              ///< 对于WriteEx()：要写入的数据缓冲区。\n
	              ///< 对于FlushEx()：未使用，忽略。
};

/**
 * @brief 相对于源目录的位置打开一个新文件。
 *
 * @param [in]      This       指向源位置的文件句柄的EFI_FILE_PROTOCOL实例的指针。
 * @param [out]     NewHandle  指向用于返回新文件已打开句柄的位置的指针。
 * @param [in]      FileName   要打开的文件的以Null结尾的名称字符串。\n
 *                             文件名可以包含以下路径修饰符："\"、"."和".."。
 * @param [in]      OpenMode   打开文件的模式。\n
 *                             唯一有效的打开组合是：只读、读/写、创建/读/写。
 * @param [in]      Attributes 仅对EFI_FILE_MODE_CREATE有效，此时这些是新创建文件的属性位。
 * @param [in, out] Token      指向与本次事务关联的令牌的指针。
 *
 * @retval EFI_SUCCESS          如果Event为NULL（阻塞I/O）：数据已成功读取。\n
 *                              如果Event不为NULL（异步I/O）：请求已成功排队等待处理。
 * @retval EFI_NOT_FOUND        在设备上找不到指定的文件。
 * @retval EFI_NO_MEDIA         设备中没有介质。
 * @retval EFI_MEDIA_CHANGED    设备中换入了不同的介质，或介质已不再受支持。
 * @retval EFI_DEVICE_ERROR     设备报告了错误。
 * @retval EFI_VOLUME_CORRUPTED 文件系统结构已损坏。
 * @retval EFI_WRITE_PROTECTED  介质受写保护时，试图创建文件或以写方式打开文件。
 * @retval EFI_ACCESS_DENIED    服务拒绝对文件的访问。
 * @retval EFI_OUT_OF_RESOURCES 没有足够的资源可用于打开该文件。
 * @retval EFI_VOLUME_FULL      卷已满。
 */
using EFI_FILE_OPEN_EX = EFI_STATUS(EFIAPI*)(IN EFI_FILE_PROTOCOL* This, OUT EFI_FILE_PROTOCOL** NewHandle, IN CHAR16* FileName, IN UINT64 OpenMode, IN UINT64 Attributes, IN OUT EFI_FILE_IO_TOKEN* Token);

/**
 * @brief 从文件读取数据。
 *
 * @param [in]      This  指向要读取数据的文件句柄的EFI_FILE_PROTOCOL实例的指针。
 * @param [in, out] Token 指向与本次事务关联的令牌的指针。
 *
 * @retval EFI_SUCCESS          如果Event为NULL（阻塞I/O）：数据已成功读取。\n
 *                              如果Event不为NULL（异步I/O）：请求已成功排队等待处理。
 * @retval EFI_NO_MEDIA         设备中没有介质。
 * @retval EFI_DEVICE_ERROR     设备报告了错误。
 * @retval EFI_DEVICE_ERROR     试图从已删除的文件读取数据。
 * @retval EFI_DEVICE_ERROR     进入时当前文件位置已超过文件末尾。
 * @retval EFI_VOLUME_CORRUPTED 文件系统结构已损坏。
 * @retval EFI_OUT_OF_RESOURCES 由于资源不足，无法将请求排队。
 */
using EFI_FILE_READ_EX = EFI_STATUS(EFIAPI*)(IN EFI_FILE_PROTOCOL* This, IN OUT EFI_FILE_IO_TOKEN* Token);

/**
 * @brief 向文件写入数据。
 *
 * @param [in]      This  指向要写入数据的文件句柄的EFI_FILE_PROTOCOL实例的指针。
 * @param [in, out] Token 指向与本次事务关联的令牌的指针。
 *
 * @retval EFI_SUCCESS          如果Event为NULL（阻塞I/O）：数据已成功读取。\n
 *                              如果Event不为NULL（异步I/O）：请求已成功排队等待处理。
 * @retval EFI_UNSUPPORTED      不支持对打开的目录文件进行写入。
 * @retval EFI_NO_MEDIA         设备中没有介质。
 * @retval EFI_DEVICE_ERROR     设备报告了错误。
 * @retval EFI_DEVICE_ERROR     试图向已删除的文件写入数据。
 * @retval EFI_VOLUME_CORRUPTED 文件系统结构已损坏。
 * @retval EFI_WRITE_PROTECTED  文件或介质受写保护。
 * @retval EFI_ACCESS_DENIED    文件是以只读方式打开的。
 * @retval EFI_VOLUME_FULL      卷已满。
 * @retval EFI_OUT_OF_RESOURCES 由于资源不足，无法将请求排队。
 */
using EFI_FILE_WRITE_EX = EFI_STATUS(EFIAPI*)(IN EFI_FILE_PROTOCOL* This, IN OUT EFI_FILE_IO_TOKEN* Token);

/**
 * @brief 将文件中所有已修改的数据刷新到设备。
 *
 * @param [in]      This  指向要刷新的文件句柄的EFI_FILE_PROTOCOL实例的指针。
 * @param [in, out] Token 指向与本次事务关联的令牌的指针。
 *
 * @retval EFI_SUCCESS          如果Event为NULL（阻塞I/O）：数据已成功读取。\n
 *                              如果Event不为NULL（异步I/O）：请求已成功排队等待处理。
 * @retval EFI_NO_MEDIA         设备中没有介质。
 * @retval EFI_DEVICE_ERROR     设备报告了错误。
 * @retval EFI_VOLUME_CORRUPTED 文件系统结构已损坏。
 * @retval EFI_WRITE_PROTECTED  文件或介质受写保护。
 * @retval EFI_ACCESS_DENIED    文件是以只读方式打开的。
 * @retval EFI_VOLUME_FULL      卷已满。
 * @retval EFI_OUT_OF_RESOURCES 由于资源不足，无法将请求排队。
 */
using EFI_FILE_FLUSH_EX = EFI_STATUS(EFIAPI*)(IN EFI_FILE_PROTOCOL* This, IN OUT EFI_FILE_IO_TOKEN* Token);

CONSTEXPR UINT64 EFI_FILE_PROTOCOL_REVISION        = 0x00010000;
CONSTEXPR UINT64 EFI_FILE_PROTOCOL_REVISION2       = 0x00020000;
CONSTEXPR UINT64 EFI_FILE_PROTOCOL_LATEST_REVISION = EFI_FILE_PROTOCOL_REVISION2;

//
// EFI1.1中定义的修订版本。
//
CONSTEXPR UINT64 EFI_FILE_REVISION = EFI_FILE_PROTOCOL_REVISION;

struct EFI_FILE_PROTOCOL
{
	UINT64 Revision; ///< EFI_FILE_PROTOCOL接口的版本。\n
					 ///< 本规范规定的版本为EFI_FILE_PROTOCOL_LATEST_REVISION。\n
					 ///< 未来版本必须向后兼容1.0版。
	EFI_FILE_OPEN Open;
	EFI_FILE_CLOSE Close;
	EFI_FILE_DELETE Delete;
	EFI_FILE_READ Read;
	EFI_FILE_WRITE Write;
	EFI_FILE_GET_POSITION GetPosition;
	EFI_FILE_SET_POSITION SetPosition;
	EFI_FILE_GET_INFO GetInfo;
	EFI_FILE_SET_INFO SetInfo;
	EFI_FILE_FLUSH Flush;
	EFI_FILE_OPEN_EX OpenEx;
	EFI_FILE_READ_EX ReadEx;
	EFI_FILE_WRITE_EX WriteEx;
	EFI_FILE_FLUSH_EX FlushEx;
};

INLINE EFI_GUID gEfiSimpleFileSystemProtocolGuid = EFI_SIMPLE_FILE_SYSTEM_PROTOCOL_GUID;

#endif
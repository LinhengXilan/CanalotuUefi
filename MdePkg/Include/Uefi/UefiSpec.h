/**
 * @file Include/Uefi/UefiSpec.h
 * @author LinhengXilan
 * @version 0.0.0.8
 * @date 2026-12-13
 *
 * @brief 支撑UEFI的包含文件。
 *        此包含文件必须包含UEFI 2.7规范中定义的内容。
 *        如果UEFI 2.7规范中定义了某个代码构造，则必须通过此包含文件将其包含在内。
 *  
 * @copyright Copyright (c) 2006 - 2021, Intel Corporation. All rights reserved.<BR>
 *            Portions Copyright (c) 2020, Hewlett Packard Enterprise Development LP. All rights reserved.<BR>
 *            Copyright (c) 2022, Loongson Technology Corporation Limited. All rights reserved.<BR>
 *            Copyright (c) 2026 LinhengXilan.
 *            SPDX-License-Identifier: BSD-2-Clause-Patent
 */

#ifndef __UEFI_UEFISPEC_H__
#define __UEFI_UEFISPEC_H__

#include <Uefi/UefiMultiPhase.h>
#include <Protocol/SimpleTextIn.h>
#include <Protocol/SimpleTextOut.h>
#include <Protocol/DevicePath.h>

/**
 * @struct EFI_TIME_CAPABILITIES
 * 
 * @brief 这提供了通过EFI接口展现的实时时钟设备的功能。
 */
struct EFI_TIME_CAPABILITIES
{
	UINT32 Resolution; ///< 提供实时时钟设备的报告分辨率，单位为每秒计数。\n
                      ///< 对于普通PC-AT CMOS实时时钟（RTC）设备，该值应为1 Hz（即1），表示该设备仅以1秒的分辨率报告时间。
	UINT32 Accuracy; ///< 实时时钟的计时精度，单位为百万分之一（ppm）。\n
                     ///< 对于精度为50 ppm的时钟，此字段的值应为50000000。
	BOOLEAN SetToZero; ///< TRUE表示时间设置操作会将设备时间清零到分辨率报告级别以下。\n
                       ///< FALSE表示在设置时间时，设备分辨率级别以下的状态未被清除。\n
                       ///< 普通PC-AT CMOS实时时钟（RTC）设备将此值设置为FALSE。
};

struct EFI_MEMORY_DESCRIPTOR
{
	UINT32 Type; ///< 内存区域的类型。
				 ///< EFI_MEMORY_TYPE类型在AllocatePages()函数说明中定义。
	EFI_PHYSICAL_ADDRESS PhysicalStart; ///< 内存区域中第一个字节的物理地址。\n
										///< PhysicalStart必须对齐到4KB边界，且不得高于0xFFFFFFFFFFFFF000。\n
										///< EFI_PHYSICAL_ADDRESS类型在AllocatePages()函数说明中定义。
	EFI_VIRTUAL_ADDRESS VirtualStart; ///< 内存区域中第一个字节的虚拟地址。\n
									  ///< VirtualStart必须在4KiB边界上对齐，并且不得高于0xFFFFFFFFFFFFF000。
	UINT64 NumberOfPages; ///< 内存区域中4 KiB页的数量。\n
						  ///< NumberOfPages不得为0，也不得为任何表示起始地址（物理或虚拟）高于0xFFFFFFFFFFFFF000的内存页的值。
	UINT64 Attribute; ///< 内存区域的属性，描述该内存区域的能力位掩码，而不一定是该内存区域当前的设置。
};

struct EFI_CAPSULE_HEADER
{
	EFI_GUID CapsuleGuid; ///< 定义胶囊内容的GUID。
	UINT32 HeaderSize; ///< 胶囊头的尺寸。\n
					   ///< 这可能大于EFI_CAPSULE_HEADER的大小，因为CapsuleGuid可能表示存在扩展的标头条目。
	UINT32 Flags; ///< 描述胶囊属性的位图列表。\n
				  ///< 0x0000 - 0xFFFF的标志值由CapsuleGuid定义。\n
				  ///< 0x10000 - 0xFFFFFFFF的标志值由本规范定义。
	UINT32 CapsuleImageSize; ///< 胶囊的大小（包括胶囊头），以字节为单位。
};

/**
 * @brief 返回当前时间和日期信息，以及硬件平台的时间保持功能。
 *
 * @param [out]           Time         一个指向存储位置的指针，用于接收当前时间的快照。
 * @param [out, optional] Capabilities 一个可选指针，指向用于接收实时时钟设备功能的缓冲区。
 *
 * @retval EFI_SUCCESS           操作已成功完成。
 * @retval EFI_INVALID_PARAMETER Time为NULL。
 * @retval EFI_DEVICE_ERROR      由于硬件错误，无法检索时间。
 * @retval EFI_UNSUPPORTED       此调用在发起时不受本平台支持。\n
 *                               该平台应通过EFI_RT_PROPERTIES_TABLE配置表，将此运行时服务描述为在运行时不受支持。
 */
using EFI_GET_TIME = EFI_STATUS(EFIAPI*)(OUT EFI_TIME* Time, OUT EFI_TIME_CAPABILITIES* Capabilities OPTIONAL);

/**
 * @brief 设置当前的本地时间和日期信息。
 *
 * @param [in] Time 指向当前时间的指针。
 * 
 * @retval EFI_SUCCESS           操作已成功完成。
 * @retval EFI_INVALID_PARAMETER 时间字段超出范围。
 * @retval EFI_DEVICE_ERROR      由于硬件错误，无法设置时间。
 * @retval EFI_UNSUPPORTED       此调用在发起时不受本平台支持。\n
 *                               该平台应通过EFI_RT_PROPERTIES_TABLE配置表将此运行时服务描述为在运行时不受支持。
 */
using EFI_SET_TIME = EFI_STATUS(EFIAPI*)(IN EFI_TIME* Time);

/**
 * @brief 返回当前的唤醒闹钟设置。
 *
 * @param [out] Enabled          指示当前闹钟是启用还是禁用。
 * @param [out] Pending          指示闹钟信号是否待处理且需要确认。
 * @param [out] Time             当前的闹钟设置。
 *
 * @retval EFI_SUCCESS           已返回唤醒时间。
 * @retval EFI_INVALID_PARAMETER Enabled为NULL。
 * @retval EFI_INVALID_PARAMETER Pending为NULL。
 * @retval EFI_INVALID_PARAMETER Time为NULL。
 * @retval EFI_DEVICE_ERROR      由于硬件错误，无法检索唤醒时间。
 * @retval EFI_UNSUPPORTED       此调用在发起时不受本平台支持。\n
 *                               该平台应通过EFI_RT_PROPERTIES_TABLE配置表将此运行时服务描述为在运行时不受支持。
 *
 */
using EFI_GET_WAKEUP_TIME = EFI_STATUS(EFIAPI*)(OUT BOOLEAN* Enabled, OUT BOOLEAN* Pending, OUT EFI_TIME* Time);

/**
 * @brief 设置系统唤醒闹钟时间。
 *
 * @param [in]           Enable 启用或禁用唤醒闹钟。
 * @param [in, optional] Time   如果Enable为TRUE，则设置唤醒闹钟的时间。\n
 *                              如果Enable为FALSE，则此参数为可选参数，且可以为NULL。
 *
 * @retval EFI_SUCCESS           如果Enable为TRUE，则表示唤醒闹钟已启用。\n
 *                               如果Enable为FALSE，则表示唤醒闹钟已禁用。
 * @retval EFI_INVALID_PARAMETER 时间字段超出范围。
 * @retval EFI_DEVICE_ERROR      由于硬件错误，无法设置唤醒时间。
 * @retval EFI_UNSUPPORTED       此调用在发起时不受本平台支持。\n
 *                               该平台应通过EFI_RT_PROPERTIES_TABLE配置表将此运行时服务描述为在运行时不受支持。
 */
using EFI_SET_WAKEUP_TIME = EFI_STATUS(EFIAPI*)(IN BOOLEAN Enable, IN EFI_TIME* Time OPTIONAL);

/**
 * @brief 将EFI固件的运行时寻址模式从物理模式更改为虚拟模式。
 *
 * @param [in] MemoryMapSize     VirtualMap的大小（以字节为单位）。
 * @param [in] DescriptorSize    VirtualMap中条目的大小（以字节为单位）。
 * @param [in] DescriptorVersion VirtualMap中结构条目的版本。
 * @param [in] VirtualMap        一个内存描述符数组，其中包含所有运行时范围的新虚拟地址映射信息。
 *
 * @retval EFI_SUCCESS           虚拟地址映射已应用。
 * @retval EFI_UNSUPPORTED       EFI固件未处于运行状态，或者EFI固件已处于虚拟地址映射模式。
 * @retval EFI_INVALID_PARAMETER DescriptorSize或DescriptorVersion无效。
 * @retval EFI_NO_MAPPING        未为需要映射的内存映射中的某个范围提供虚拟地址。
 * @retval EFI_NOT_FOUND         为内存映射中不存在的地址提供了虚拟地址。
 * @retval EFI_UNSUPPORTED       此调用在发起时不受本平台支持。\n
 *                               该平台应通过EFI_RT_PROPERTIES_TABLE配置表，将此运行时服务描述为在运行时不受支持。
 */
using EFI_SET_VIRTUAL_ADDRESS_MAP = EFI_STATUS(EFIAPI*)(IN UINTN MemoryMapSize, IN UINTN DescriptorSize, IN UINT32 DescriptorVersion, IN EFI_MEMORY_DESCRIPTOR* VirtualMap);

/**
 * @brief ConvertPointer的DebugDisposition类型。
 */
constexpr UINT32 EFI_OPTIONAL_PTR = 0x00000001;

/**
 * @brief 确定要在后续内存访问中使用的新虚拟地址。
 *
 * @param [in]      DebugDisposition 为正在转换的指针提供类型信息。
 * @param [in, out] Address          指向指针的指针，该指针将被固定为应用新虚拟地址映射所需的值。
 *
 * @retval EFI_SUCCESS           地址指向的指针已被修改。
 * @retval EFI_NOT_FOUND         Address指向的指针不属于当前内存映射。\n
 *                               这通常是致命的。
 * @retval EFI_INVALID_PARAMETER Address为NULL。
 * @retval EFI_INVALID_PARAMETER *Address为NULL，DebugDisposition未设置EFI_OPTIONAL_PTR位。
 * @retval EFI_UNSUPPORTED       此调用在发起时不受本平台支持。\n
 *                               平台应通过EFI_RT_PROPERTIES_TABLE配置表将此运行时服务描述为在运行时不受支持。
 */
using EFI_CONVERT_POINTER = EFI_STATUS(EFIAPI*)(IN UINTN DebugDisposition, IN OUT VOID** Address);

/**
 * @brief 返回变量的值。
 *
 * @param [in]            VariableName 以NULL结尾的字符串，是供应商变量的名称。
 * @param [in]            VendorGuid   供应商的唯一标识符。
 * @param [out, optional] Attributes   如果不是NULL，则指向内存位置的指针，用于返回变量的属性位掩码。
 * @param [in, out]       DataSize     在输入时，返回数据缓冲区的大小（以字节为单位）。\n
 *                                     输出时，Data中返回的数据大小。
 * @param [out, optional] Data         返回变量内容的缓冲区。\n
 *                                     可以为NULL，且DataSize为零，以确定所需的缓冲区大小。
 *
 * @retval EFI_SUCCESS            功能已成功完成。
 * @retval EFI_NOT_FOUND          找不到变量。
 * @retval EFI_BUFFER_TOO_SMALL   DataSize对于结果来说太小。
 * @retval EFI_INVALID_PARAMETER  VariableName为NULL。
 * @retval EFI_INVALID_PARAMETER  VendorGuid为NULL。
 * @retval EFI_INVALID_PARAMETER  DataSize为NULL。
 * @retval EFI_INVALID_PARAMETER  DataSize并非太小，但Data为NULL。
 * @retval EFI_DEVICE_ERROR       由于硬件错误，无法检索变量。
 * @retval EFI_SECURITY_VIOLATION 由于身份验证失败，无法检索变量。
 * @retval EFI_UNSUPPORTED        调用ExitBootServices()后，如果不支持变量存储，则可能会返回此返回代码。\n
 *                                平台应通过EFI_RT_PROPERTIES_TABLE配置表将此运行时服务描述为在运行时不受支持。
 */
using EFI_GET_VARIABLE = EFI_STATUS(EFIAPI*)(IN CHAR16* VariableName, IN EFI_GUID* VendorGuid, OUT UINT32* Attributes OPTIONAL, IN OUT UINTN* DataSize, OUT VOID* Data OPTIONAL);

/**
 * @brief 枚举当前变量名。
 *
 * @param [in, out] VariableNameSize VariableName缓冲区的大小。\n
 *                                  大小必须足够大，以容纳VariableName缓冲区中提供的输入字符串。
 * @param [in, out] VariableName     在输入时，提供GetNextVariableName()返回的最后一个VariableName。\n
 *                                  在输出时，返回当前变量的以NULL结尾的字符串。
 * @param [in, out] VendorGuid       在输入时，提供GetNextVariableName()返回的最后一个VendorGuid。\n
 *                                  在输出时，返回当前变量的VendorGuid。
 *
 * @retval EFI_SUCCESS           函数已成功完成。
 * @retval EFI_NOT_FOUND         找不到下一个变量。
 * @retval EFI_BUFFER_TOO_SMALL  VariableNameSize对于结果来说太小。\n
 *                               VariableNameSize已更新为完成请求所需的大小。
 * @retval EFI_INVALID_PARAMETER VariableNameSize为NULL。
 * @retval EFI_INVALID_PARAMETER VariableName为NULL。
 * @retval EFI_INVALID_PARAMETER VendorGuid为NULL。
 * @retval EFI_INVALID_PARAMETER VariableName和VendorGuid的输入值不是现有变量的名称和GUID。
 * @retval EFI_INVALID_PARAMETER 在输入VariableName缓冲区的第一个VariableNameSize字节中找不到空终止符。
 * @retval EFI_DEVICE_ERROR      由于硬件错误，无法检索变量。
 * @retval EFI_UNSUPPORTED       调用ExitBootServices()后，如果不支持变量存储，则可能会返回此返回代码。\n
 *                               平台应通过EFI_RT_PROPERTIES_TABLE配置表将此运行时服务描述为在运行时不受支持。
 *
 */
using EFI_GET_NEXT_VARIABLE_NAME = EFI_STATUS(EFIAPI*)(IN OUT UINTN* VariableNameSize, IN OUT CHAR16* VariableName, IN OUT EFI_GUID* VendorGuid);

/**
 * @brief 设置变量的值。
 *
 * @param [in] VariableName 以NULL结尾的字符串，是供应商变量的名称。\n
 *                          每个供应商GUID的每个变量名称都是唯一的。VariableName必须包含1个或多个字符。\n
 *                          如果VariableName为空字符串，则返回EFI_INVALID_PARAMETER。
 * @param [in] VendorGuid   供应商的唯一标识符。
 * @param [in] Attributes   为变量设置的属性位掩码。
 * @param [in] DataSize     数据缓冲区的大小（以字节为单位）。\n
 *                          除非设置了EFI_VARIABLE_APPEND_WRITE或EFI_VARIABLE_TIME_BASED_AUTHENTICATED_WRITE_ACCESS属性，否则大小为零会导致变量被删除。\n
 *                          当设置了EFI_VARIABLE_APPEND_WRITE属性时，DataSize为零的SetVariable()调用不会更改变量值（即使未提供新的数据值，与变量关联的时间戳也可能会被更新，请参阅下文对EFI_VARIABLE_AUTHENTICATION_2描述符的说明。\n
 *                          在这种情况下，由于将填充EFI_VARIABLE_AUTHENTICATION_2描述符，DataSize不会为零）。
 * @param [in] Data         变量的内容。
 *
 * @retval EFI_SUCCESS            固件已按Attributes的定义成功存储变量及其数据。
 * @retval EFI_INVALID_PARAMETER  提供的属性位、名称和GUID的组合无效，或者DataSize超过了允许的最大值。
 * @retval EFI_INVALID_PARAMETER  VariableName是一个空字符串。
 * @retval EFI_OUT_OF_RESOURCES   没有足够的存储空间来保存变量及其数据。
 * @retval EFI_DEVICE_ERROR       由于硬件错误，无法检索变量。
 * @retval EFI_WRITE_PROTECTED    该变量为只读。
 * @retval EFI_WRITE_PROTECTED    无法删除该变量。
 * @retval EFI_SECURITY_VIOLATION 由于设置了EFI_VARIABLE_TIME_BASED_AUTHENTICATED_WRITE_ACCESS，无法写入变量，但AuthInfo未通过固件执行的验证检查。
 * @retval EFI_NOT_FOUND          找不到试图更新或删除的变量。
 * @retval EFI_UNSUPPORTED        此调用在发起时不受本平台支持。\n
 *                                平台应通过EFI_RT_PROPERTIES_TABLE配置表将此运行时服务描述为在运行时不受支持。
 *
 */
using EFI_SET_VARIABLE = EFI_STATUS(EFIAPI*)(IN CHAR16* VariableName, IN EFI_GUID* VendorGuid, IN UINT32 Attributes, IN UINTN DataSize, IN VOID* Data);


/**
 * @brief 返回平台单调计数器的下一个高32位。
 *
 * @param [out] HighCount 指向返回值的指针。
 *
 * @retval EFI_SUCCESS           已返回下一个高单调计数。
 * @retval EFI_INVALID_PARAMETER HighCount为NULL。
 * @retval EFI_DEVICE_ERROR      设备运行不正常。
 * @retval EFI_UNSUPPORTED       此调用在发起时不受本平台支持。\n
 *                               平台应通过EFI_RT_PROPERTIES_TABLE配置表将此运行时服务描述为在运行时不受支持。
 */
using EFI_GET_NEXT_HIGH_MONO_COUNT = EFI_STATUS(EFIAPI*)(OUT UINT32* HighCount);

/**
 * @brief 重置整个平台。
 *
 * @param [in] ResetType   要执行的重置类型。
 * @param [in] ResetStatus 重置的状态代码。
 * @param [in] DataSize    ResetData的大小（以字节为单位）。
 * @param [in] ResetData   对于EfiResetCold、EfiResetWarm或EfiResetShutdown的ResetType，数据缓冲区以NULL结尾的字符串开头，后面可选地跟有附加的二进制数据。\n
 *                         该字符串是调用者可以用来进一步指示系统重置原因的描述。\n
 *                         对于EfiResetPlatformSpecific的ResetType，数据缓冲区也以NULL结尾的字符串开头，后跟一个描述要执行的特定重置类型的EFI_GUID。
 */
using EFI_RESET_SYSTEM = EFI_STATUS(EFIAPI*)(IN EFI_RESET_TYPE ResetType, IN EFI_STATUS ResetStatus, IN UINTN DataSize, IN VOID* ResetData OPTIONAL);


#define CAPSULE_FLAGS_PERSIST_ACROSS_RESET   0x00010000
#define CAPSULE_FLAGS_POPULATE_SYSTEM_TABLE  0x00020000
#define CAPSULE_FLAGS_INITIATE_RESET         0x00040000

/**
 * @brief 通过虚拟和物理映射将胶囊传递给固件。\n
 *        根据预期的使用方式，固件可以立即处理胶囊。\n
 *        如果有效载荷应在系统重置后继续存在，则必须将EFI_QUERY_CAPSULE_CAPABILITIES返回的重置值传递给ResetSystem()，并由固件在重置过程中处理胶囊。
 *
 * @param [in] CapsuleHeaderArray 指向一组虚拟指针的虚拟指针，这些虚拟指针指向要传入更新胶囊的胶囊。
 * @param [in] CapsuleCount       CapsuleHeaderArray中指向EFI_CAPSULE_HEADER的指针数。
 * @param [in] ScatterGatherList  指向一组EFI_CAPSULE_BLOCK_DESCRIPTOR的物理指针，用于描述一组胶囊在物理内存中的位置。
 *
 * @retval EFI_SUCCESS           有效胶囊已传入。\n
 *                               如果未设置CAPSULE_FLAGS_PERSIST_ACROSS_RESET，则固件已成功处理胶囊。
 * @retval EFI_INVALID_PARAMETER CapsuleSize为NULL，或者在胶囊头中设置了一组不兼容的标志。
 * @retval EFI_INVALID_PARAMETER CapsuleCount为0。
 * @retval EFI_DEVICE_ERROR      胶囊更新已启动，但由于设备错误而失败。
 * @retval EFI_UNSUPPORTED       此平台不支持该胶囊类型。
 * @retval EFI_OUT_OF_RESOURCES  调用过ExitBootServices()后，此错误表示胶囊与此平台兼容，但无法在运行时提交或处理。\n
 *                               调用者可以在ExitBootServices()之前重新提交胶囊。
 * @retval EFI_OUT_OF_RESOURCES  如果没有调用过ExitBootServices()，则此错误表示胶囊与此平台兼容，但没有足够的资源进行处理。
 * @retval EFI_UNSUPPORTED       此调用在发起时不受本平台支持。\n
 *                               平台应通过EFI_RT_PROPERTIES_TABLE配置表将此运行时服务描述为在运行时不受支持。
 *
 */
using EFI_UPDATE_CAPSULE = EFI_STATUS(EFIAPI*)(IN EFI_CAPSULE_HEADER** CapsuleHeaderArray, IN UINTN CapsuleCount, IN EFI_PHYSICAL_ADDRESS ScatterGatherList OPTIONAL);

/**
 * @brief 返回是否可以通过UpdateCapsule()支持胶囊。
 *
 * @param [in]  CapsuleHeaderArray  指向一组虚拟指针的虚拟指针，这些虚拟指针指向要传入更新胶囊的胶囊。
 * @param [in]  CapsuleCount        CapsuleHeaderArray中指向EFI_CAPSULE_HEADER的指针数。
 * @param [out] MaximumCapsuleSize  在输出时，通过CapsuleHeaderArray和ScatterGatherList调用UpdateCapsule()所能支持的最大大小。
 * @param [out] ResetType           返回胶囊更新所需的重置类型。
 *
 * @retval EFI_SUCCESS           返回有效答案。
 * @retval EFI_UNSUPPORTED       此平台不支持该胶囊类型，MaximumCapsuleSize和ResetType未定义。
 * @retval EFI_INVALID_PARAMETER MaximumCapsuleSize为NULL。
 * @retval EFI_OUT_OF_RESOURCES  调用过ExitBootServices()后，此错误表示胶囊与此平台兼容，但无法在运行时提交或处理。\n
 *                               调用者可以在ExitBootServices()之前重新提交胶囊。
 * @retval EFI_OUT_OF_RESOURCES  如果以前没有调用ExitBootServices()，则此错误表示胶囊与此平台兼容，但没有足够的资源进行处理。
 * @retval EFI_UNSUPPORTED       此调用在发起时不受本平台支持。\n
 *                               平台应通过EFI_RT_PROPERTIES_TABLE配置表将此运行时服务描述为在运行时不受支持。
 */
using EFI_QUERY_CAPSULE_CAPABILITIES = EFI_STATUS(EFIAPI*)(IN EFI_CAPSULE_HEADER** CapsuleHeaderArray, IN UINTN CapsuleCount, OUT UINT64* MaximumCapsuleSize, OUT EFI_RESET_TYPE* ResetType);

/**
 * @brief 返回有关EFI变量的信息。
 *
 * @param [in]  Attributes                   属性位掩码，用于指定返回信息的变量类型。
 * @param [out] MaximumVariableStorageSize   输出时，与指定属性关联的EFI变量可用的最大存储空间大小。
 * @param [out] RemainingVariableStorageSize 返回与指定属性关联的EFI变量可用的剩余存储空间大小。
 * @param [out] MaximumVariableSize          返回与指定属性关联的单个EFI变量的最大大小。
 *
 * @retval EFI_SUCCESS           返回有效答案。
 * @retval EFI_INVALID_PARAMETER 提供的属性位组合无效。
 * @retval EFI_UNSUPPORTED       此平台不支持该属性，并且未定义MaximumVariableStorageSize、RemainingVariableStorageSize和MaximumVariableSize。
 */
using EFI_QUERY_VARIABLE_INFO = EFI_STATUS(EFIAPI*)(IN UINT32 Attribute, OUT UINT64* MaximumVariableStorageSize, OUT UINT64* RemainingVariableStorageSize, OUT UINT64* MaximumVariableSize);

/**
 * @struct EFI_RUNTIME_SERVICES
 * 
 * @brief EFI运行时服务表。
 */
struct EFI_RUNTIME_SERVICES
{
	EFI_TABLE_HEADER Hdr;
	EFI_GET_TIME GetTime;
	EFI_SET_TIME SetTime;
	EFI_GET_WAKEUP_TIME GetWakeupTime;
	EFI_SET_WAKEUP_TIME SetWakeupTime;
	EFI_SET_VIRTUAL_ADDRESS_MAP SetVirtualAddressMap;
	EFI_CONVERT_POINTER ConvertPointer;
	EFI_GET_VARIABLE GetVariable;
	EFI_GET_NEXT_VARIABLE_NAME GetNextVariableName;
	EFI_SET_VARIABLE SetVariable;
	EFI_GET_NEXT_HIGH_MONO_COUNT GetNextHighMonotonicCount;
	EFI_RESET_SYSTEM ResetSystem;
	EFI_UPDATE_CAPSULE UpdateCapsule;
	EFI_QUERY_CAPSULE_CAPABILITIES QueryCapsuleCapabilities;
	EFI_QUERY_VARIABLE_INFO QueryVariableInfo;
};

/**
 * @struct EFI_OPEN_PROTOCOL_INFORMATION_ENTRY
 *
 * @brief EFI开放协议信息项。
 */
struct EFI_OPEN_PROTOCOL_INFORMATION_ENTRY
{
	EFI_HANDLE AgentHandle;
	EFI_HANDLE ControllerHandle;
	UINT32 Attributes;
	UINT32 OpenCount;
};

/**
 * @enum EFI_ALLOCATE_TYPE
 * 
 * @brief 枚举EFI内存分配类型。
 */
enum EFI_ALLOCATE_TYPE
{
	AllocateAnyPages, ///< 分配满足请求的任何可用页面范围。
	AllocateMaxAddress, ///< 分配地址低于或等于指定最大地址的任何可用页面范围。
	AllocateAddress, ///< 在指定地址分配页面。
	MaxAllocateType ///< 可用于边界检查的最大枚举值。
};

/**
 * @brief 提高任务的优先级并返回其先前的级别。
 *
 * @param [in] NewTpl 新的任务优先级。
 *
 * @return 上一个任务优先级。
 */
using EFI_RAISE_TPL = EFI_TPL(EFIAPI*)(IN EFI_TPL NewTpl);

/**
 * @brief 将任务的优先级恢复到其以前的值。
 *
 * @param [in] OldTpl 要还原的上一个任务优先级。
 */
using EFI_RESTORE_TPL = VOID(EFIAPI*)(IN EFI_TPL OldTpl);

/**
 * @brief 从系统中分配内存页。
 *
 * @param [in]      Type        要执行的分配类型。
 * @param [in]      MemoryType  要分配的内存类型。\n
 *                              范围为0x70000000..0x7FFFFFFF的MemoryType值保留供OEM使用。\n
 *                              0x80000000..0xFFFFFFFF范围内的MemoryType值保留供操作系统供应商提供的UEFI OS加载器使用。
 * @param [in]      Pages       要分配的连续4KB页面的数量。
 * @param [in, out] Memory      指向物理地址的指针。在输入时，地址的使用方式取决于Type的值。
 *
 * @retval EFI_SUCCESS           请求的页面已分配。
 * @retval EFI_INVALID_PARAMETER 1) Type不是AllocateAnyPages、AllocateMaxAddress或AllocateAddress。\n
 *                               2) MemoryType在EfiMaxMemoryType..0x6FFFFFFF范围内。\n
 *                               3) Memory为NULL。\n
 *                               4) MemoryType为EfiPersistentMemory。
 * @retval EFI_OUT_OF_RESOURCES  无法分配页面。
 * @retval EFI_NOT_FOUND         找不到请求的页面。
 */
using EFI_ALLOCATE_PAGES = EFI_STATUS(EFIAPI*)(IN EFI_ALLOCATE_TYPE Type, IN EFI_MEMORY_TYPE MemoryType, IN UINTN Pages, IN OUT EFI_PHYSICAL_ADDRESS* Memory);

/**
 * @brief 释放内存页。
 *
 * @param [in] Memory 要释放的页面的物理基址。
 * @param [in] Pages  要释放的连续4KB页面的数量。
 *
 * @retval EFI_SUCCESS           请求的页面已被释放。
 * @retval EFI_INVALID_PARAMETER Memory不是页对齐的地址，或者Pages无效。
 * @retval EFI_NOT_FOUND         请求的内存页未使用AllocatePages()分配。
 */
using EFI_FREE_PAGES = EFI_STATUS(EFIAPI*)(IN EFI_PHYSICAL_ADDRESS Memory, IN UINTN Pages);

/**
 * @brief 返回当前的内存映射。
 *
 * @param [in, out] MemoryMapSize       一个指向MemoryMap缓冲区大小（以字节为单位）的指针。\n
 *                                      在输入时，这是调用者分配的缓冲区的大小。\n
 *                                      在输出时，如果缓冲区足够大，则是固件返回的缓冲区的大小，或者如果缓冲区太小，则是包含映射所需的缓冲区大小。
 * @param [out]     MemoryMap           指向固件放置当前内存映射的缓冲区的指针。
 * @param [out]     MapKey              指向固件返回当前内存映射密钥的位置的指针。
 * @param [out]     DescriptorSize      指向固件返回单个EFI_MEMORY_DESCRIPTOR的大小（以字节为单位）的位置的指针。
 * @param [out]     DescriptorVersion   指向固件返回与EFI_MEMORY_DESCRIPTOR关联的版本号的位置的指针。
 *
 * @retval EFI_SUCCESS           内存映射已返回在MemoryMap缓冲区中。
 * @retval EFI_BUFFER_TOO_SMALL  MemoryMap缓冲区太小。\n
 *                               保存内存映射所需的当前缓冲区大小在MemoryMapSize中返回。
 * @retval EFI_INVALID_PARAMETER 1) MemoryMapSize为NULL。\n
 *                               2) MemoryMap缓冲区不太小，并且MemoryMap为NULL。
 */
using EFI_GET_MEMORY_MAP = EFI_STATUS(EFIAPI*)(IN OUT UINTN* MemoryMapSize, OUT EFI_MEMORY_DESCRIPTOR* MemoryMap, OUT UINTN* MapKey, OUT UINTN* DescriptorSize, OUT UINT32* DescriptorVersion);

/**
 * @brief 分配池内存。
 *
 * @param [in]  PoolType 要分配的池类型。\n
 *                       范围为0x70000000..0x7FFFFFFF的MemoryType值保留供OEM使用。\n
 *                       0x80000000..0xFFFFFFFF范围内的MemoryType值保留供操作系统供应商提供的UEFI OS加载器使用。
 * @param [in]  Size     要从池中分配的字节数。
 * @param [out] Buffer   如果调用成功，指向已分配缓冲区指针的指针；否则未定义。
 *
 * @retval EFI_SUCCESS           已分配请求的字节数。
 * @retval EFI_OUT_OF_RESOURCES  无法分配所请求的池。
 * @retval EFI_INVALID_PARAMETER Buffer为NULL。\n
 *                               PoolType在EfiMaxMemoryType..0x6FFFFFFF范围内。\n
 *                               PoolType为EfiPersistentMemory。
 */
using EFI_ALLOCATE_POOL = EFI_STATUS(EFIAPI*)(IN EFI_MEMORY_TYPE PoolType, IN UINTN Size, OUT VOID** Buffer);

/**
 * @brief 将池内存归还给系统。
 *
 * @param [in] Buffer 要释放的缓冲区指针。
 *
 * @retval EFI_SUCCESS           内存已归还给系统。
 * @retval EFI_INVALID_PARAMETER Buffer无效。
 */
using EFI_FREE_POOL = EFI_STATUS(EFIAPI*)(IN VOID* Buffer);

//
// 这些类型可以按需按位或组合使用——例如，
// EVT_TIMER可以与EVT_NOTIFY_WAIT或
// EVT_NOTIFY_SIGNAL进行或运算。
//
constexpr UINT32 EVT_TIMER         = 0x80000000;
constexpr UINT32 EVT_RUNTIME       = 0x40000000;
constexpr UINT32 EVT_NOTIFY_WAIT   = 0x00000100;
constexpr UINT32 EVT_NOTIFY_SIGNAL = 0x00000200;
constexpr UINT32 EVT_SIGNAL_EXIT_BOOT_SERVICES     = 0x00000201;
constexpr UINT32 EVT_SIGNAL_VIRTUAL_ADDRESS_CHANGE = 0x60000202;

/**
 * @brief 调用通知事件。
 *
 * @param [in] Event   正在调用其通知函数的事件。
 * @param [in] Context 指向通知函数上下文的指针，其具体含义由实现决定。
 */
using EFI_EVENT_NOTIFY = EFI_STATUS(EFIAPI*)(IN EFI_EVENT Event, IN VOID* Context);

/**
 * @brief 创建一个事件。
 *
 * @param [in]  Type           要创建的事件类型及其模式和属性。
 * @param [in]  NotifyTpl      事件通知的任务优先级（如果需要）。
 * @param [in]  NotifyFunction 指向事件通知函数的指针（如果有）。
 * @param [in]  NotifyContext  指向通知函数上下文的指针，与通知函数中的Context参数对应。
 * @param [out] Event          如果调用成功，指向新创建事件的指针；否则未定义。
 *
 * @retval EFI_SUCCESS           事件结构已创建。
 * @retval EFI_INVALID_PARAMETER 一个或多个参数无效。
 * @retval EFI_OUT_OF_RESOURCES  无法分配事件。
 */
using EFI_CREATE_EVENT = EFI_STATUS(EFIAPI*)(IN UINT32 Type, IN EFI_TPL NotifyTpl, IN EFI_EVENT_NOTIFY NotifyFunction OPTIONAL, IN VOID* NotifyContext OPTIONAL, OUT EFI_EVENT* Event);

/**
 * @enum EFI_TIMER_DELAY
 *
 * @brief 定时器延迟类型。
 */
enum EFI_TIMER_DELAY
{
	TimerCancel, ///< 取消事件的定时器设置，并且不设置触发时间。
	TimerPeriodic, ///< 从当前时间起，按指定间隔周期性地触发事件。
	TimerRelative ///< 从当前时间起，在指定间隔后触发事件一次。
};

/**
 * @brief 设置定时器事件的类型和触发时间。
 *
 * @param [in] Event       要在指定时间触发信号的定时器事件。
 * @param [in] Type        在TriggerTime中指定的时间类型。
 * @param [in] TriggerTime 定时器到期前的时间，以100 ns为单位。\n
 *                         TriggerTime为0是合法的。\n
 *                         如果Type为TimerRelative且TriggerTime为0，\n
 *                         则定时器事件将在下一个定时器节拍触发。\n
 *                         如果Type为TimerPeriodic且TriggerTime为0，\n
 *                         则定时器事件将在每个定时器节拍触发。
 *
 * @retval EFI_SUCCESS           事件已被设置为在请求的时间触发。
 * @retval EFI_INVALID_PARAMETER Event或Type无效。
 */
using EFI_SET_TIMER = EFI_STATUS(EFIAPI*)(IN EFI_EVENT Event, IN EFI_TIMER_DELAY Type, IN UINT64 TriggerTime);

/**
 * @brief 停止执行，直到某个事件被触发。
 *
 * @param [in]  NumberOfEvents Event数组中的事件数量。
 * @param [in]  Event          EFI_EVENT数组。
 * @param [out] Index          指向满足等待条件的事件索引的指针。
 *
 * @retval EFI_SUCCESS           Index指定的事件已被触发。
 * @retval EFI_INVALID_PARAMETER 1) NumberOfEvents为0。\n
 *                               2) Index指定的事件类型为EVT_NOTIFY_SIGNAL。
 * @retval EFI_UNSUPPORTED       当前TPL不是TPL_APPLICATION。
 */
using EFI_WAIT_FOR_EVENT = EFI_STATUS(EFIAPI*)(IN UINTN NumberOfEvents, IN EFI_EVENT* Event, OUT UINTN* Index);

/**
 * @brief 触发一个事件。
 *
 * @param [in] Event 要触发的事件。
 *
 * @retval EFI_SUCCESS 事件已被触发。
 */
using EFI_SIGNAL_EVENT = EFI_STATUS(EFIAPI*)(IN EFI_EVENT Event);

/**
 * @brief 关闭一个事件。
 *
 * @param [in] Event 要关闭的事件。
 *
 * @retval EFI_SUCCESS 事件已被关闭。
 */
using EFI_CLOSE_EVENT = EFI_STATUS(EFIAPI*)(IN EFI_EVENT Event);

/**
 * @brief 检查事件是否处于已触发状态。
 *
 * @param [in] Event 要检查的事件。
 *
 * @retval EFI_SUCCESS           事件处于已触发状态。
 * @retval EFI_NOT_READY         事件未处于已触发状态。
 * @retval EFI_INVALID_PARAMETER 事件类型为EVT_NOTIFY_SIGNAL。
 */
using EFI_CHECK_EVENT = EFI_STATUS(EFIAPI*)(IN EFI_EVENT Event);

/**
 * @enum EFI_INTERFACE_TYPE
 *
 * @brief EFI接口类型枚举。
 */
enum EFI_INTERFACE_TYPE
{
	EFI_NATIVE_INTERFACE ///< 表示所提供的协议接口是以原生形式提供的。
};

/**
 * @brief 在设备句柄上安装一个协议接口。如果该句柄不存在，则创建它并将其加入系统中的\n
 *        句柄列表。InstallMultipleProtocolInterfaces()比InstallProtocolInterface()\n
 *        执行更多的错误检查，因此建议使用InstallMultipleProtocolInterfaces()来代替InstallProtocolInterface()。
 *
 * @param [in, out] Handle        指向要在其上安装接口的EFI_HANDLE的指针。
 * @param [in]      Protocol      协议接口的数字标识。
 * @param [in]      InterfaceType 指示Interface是否以原生形式提供。
 * @param [in]      Interface     指向协议接口的指针。
 *
 * @retval EFI_SUCCESS           协议接口已安装。
 * @retval EFI_OUT_OF_RESOURCES  无法为新句柄分配空间。
 * @retval EFI_INVALID_PARAMETER Handle为NULL。
 * @retval EFI_INVALID_PARAMETER Protocol为NULL。
 * @retval EFI_INVALID_PARAMETER InterfaceType不是EFI_NATIVE_INTERFACE。
 * @retval EFI_INVALID_PARAMETER Protocol已安装在Handle指定的句柄上。
 */
using EFI_INSTALL_PROTOCOL_INTERFACE = EFI_STATUS(EFIAPI*)(IN OUT EFI_HANDLE* Handle, IN EFI_GUID* Protocol, IN EFI_INTERFACE_TYPE InterfaceType, IN VOID* Interface);

/**
 * @brief 在设备句柄上重新安装协议接口。
 *
 * @param [in] Handle       要在其上重新安装接口的句柄。
 * @param [in] Protocol     接口的数字标识。
 * @param [in] OldInterface 指向旧接口的指针。如果Protocol没有关联的结构体，可以使用NULL。
 * @param [in] NewInterface 指向新接口的指针。
 *
 * @retval EFI_SUCCESS           协议接口已重新安装。
 * @retval EFI_NOT_FOUND         未找到句柄上的OldInterface。
 * @retval EFI_ACCESS_DENIED     无法重新安装该协议接口，因为OldInterface仍被一个不会释放它的驱动使用。
 * @retval EFI_INVALID_PARAMETER Handle为NULL。
 * @retval EFI_INVALID_PARAMETER Protocol为NULL。
 */
using EFI_REINSTALL_PROTOCOL_INTERFACE = EFI_STATUS(EFIAPI*)(IN EFI_HANDLE Handle, IN EFI_GUID* Protocol, IN VOID* OldInterface, IN VOID* NewInterface);

/**
 * @brief 从设备句柄上移除一个协议接口。建议使用\n
 *        UninstallMultipleProtocolInterfaces()来代替UninstallProtocolInterface()。
 *
 * @param [in] Handle    接口安装所在的句柄。
 * @param [in] Protocol  接口的数字标识。
 * @param [in] Interface 指向该接口的指针。
 *
 * @retval EFI_SUCCESS           接口已移除。
 * @retval EFI_NOT_FOUND         未找到该接口。
 * @retval EFI_ACCESS_DENIED     接口未被移除，因为该接口仍被某个驱动使用。
 * @retval EFI_INVALID_PARAMETER Handle为NULL。
 * @retval EFI_INVALID_PARAMETER Protocol为NULL。
 */
using EFI_UNINSTALL_PROTOCOL_INTERFACE = EFI_STATUS(EFIAPI*)(IN EFI_HANDLE Handle, IN EFI_GUID* Protocol, IN VOID* Interface);

/**
 * @brief 查询句柄，以确定它是否支持指定的协议。
 *
 * @param [in]  Handle    被查询的句柄。
 * @param [in]  Protocol  协议已发布的唯一标识符。
 * @param [out] Interface 提供返回相应协议接口指针的地址。
 *
 * @retval EFI_SUCCESS           已返回指定协议的接口信息。
 * @retval EFI_UNSUPPORTED       设备不支持指定的协议。
 * @retval EFI_INVALID_PARAMETER Handle为NULL。
 * @retval EFI_INVALID_PARAMETER Protocol为NULL。
 * @retval EFI_INVALID_PARAMETER Interface为NULL。
 */
using EFI_HANDLE_PROTOCOL = EFI_STATUS(EFIAPI*)(IN EFI_HANDLE Handle, IN EFI_GUID* Protocol, OUT VOID** Interface);

/**
 * @brief 创建一个事件，当为指定协议安装接口时触发该事件。
 *
 * @param [in]  Protocol     要为其注册事件的协议的数字标识。
 * @param [in]  Event        当为Protocol注册协议接口时要触发的事件。
 * @param [out] Registration 指向用于接收注册值的内存位置的指针。
 *
 * @retval EFI_SUCCESS           通知事件已注册。
 * @retval EFI_OUT_OF_RESOURCES  无法为通知事件分配空间。
 * @retval EFI_INVALID_PARAMETER Protocol为NULL。
 * @retval EFI_INVALID_PARAMETER Event为NULL。
 * @retval EFI_INVALID_PARAMETER Registration为NULL。
 */
using EFI_REGISTER_PROTOCOL_NOTIFY = EFI_STATUS(EFIAPI*)(IN EFI_GUID* Protocol, IN EFI_EVENT Event, OUT VOID** Registration);

/**
 * @enum EFI_LOCATE_SEARCH_TYPE
 *
 * @brief EFI定位搜索类型枚举。
 */
enum EFI_LOCATE_SEARCH_TYPE
{
	AllHandles, ///< 检索句柄数据库中的所有句柄。
	ByRegisterNotify, ///< 检索RegisterProtocolNotify()事件中的下一个句柄。
	ByProtocol ///< 检索句柄数据库中支持指定协议的一组句柄。
};

/**
 * @brief 返回支持指定协议的句柄数组。
 *
 * @param [in]      SearchType 指定要返回哪些句柄。
 * @param [in]      Protocol   指定要搜索的协议。
 * @param [in]      SearchKey  指定搜索键。
 * @param [in, out] BufferSize 输入时，Buffer的大小（以字节为单位）。输出时，\n
 *                             返回Buffer中的数组的大小（以字节为单位）（如果缓冲区足够大），\n
 *                             或者返回获取该数组所需缓冲区的大小（以字节为单位）（如果缓冲区不够大）。
 * @param [out]     Buffer     返回数组的缓冲区。
 *
 * @retval EFI_SUCCESS           已返回句柄数组。
 * @retval EFI_NOT_FOUND         没有句柄匹配该搜索。
 * @retval EFI_BUFFER_TOO_SMALL  BufferSize对于结果来说太小。
 * @retval EFI_INVALID_PARAMETER SearchType不是EFI_LOCATE_SEARCH_TYPE的成员。
 * @retval EFI_INVALID_PARAMETER SearchType为ByRegisterNotify且SearchKey为NULL。
 * @retval EFI_INVALID_PARAMETER SearchType为ByProtocol且Protocol为NULL。
 * @retval EFI_INVALID_PARAMETER 找到一个或多个匹配项且BufferSize为NULL。
 * @retval EFI_INVALID_PARAMETER BufferSize对于结果足够大且Buffer为NULL。
 */
using EFI_LOCATE_HANDLE = EFI_STATUS(EFIAPI*)(IN EFI_LOCATE_SEARCH_TYPE SearchType, IN EFI_GUID* Protocol OPTIONAL, IN VOID* SearchKey OPTIONAL, IN OUT UINTN* BufferSize, OUT EFI_HANDLE* Buffer);

/**
 * @brief 在设备路径上定位支持指定协议的设备的句柄。
 *
 * @param [in]      Protocol   指定要搜索的协议。
 * @param [in, out] DevicePath 输入时，指向设备路径指针的指针。输出时，\n
 *                             设备路径指针被修改为指向设备路径的剩余部分。
 * @param [out]     Device     指向返回的设备句柄的指针。
 *
 * @retval EFI_SUCCESS           已返回结果句柄。
 * @retval EFI_NOT_FOUND         没有句柄匹配该搜索。
 * @retval EFI_INVALID_PARAMETER Protocol为NULL。
 * @retval EFI_INVALID_PARAMETER DevicePath为NULL。
 * @retval EFI_INVALID_PARAMETER 有句柄匹配搜索且Device为NULL。
 */
using EFI_LOCATE_DEVICE_PATH = EFI_STATUS(EFIAPI*)(IN EFI_GUID* Protocol, IN OUT EFI_DEVICE_PATH_PROTOCOL** DevicePath, OUT EFI_HANDLE* Device);

/**
 * @brief 在EFI系统表中添加、更新或移除一个配置表条目。
 *
 * @param [in] Guid  指向要添加、更新或移除的条目的GUID的指针。
 * @param [in] Table 指向要添加、更新或移除的条目的配置表的指针。可以为NULL。
 *
 * @retval EFI_SUCCESS           已添加、更新或移除（Guid, Table）对。
 * @retval EFI_NOT_FOUND         试图删除不存在的条目。
 * @retval EFI_INVALID_PARAMETER Guid为NULL。
 * @retval EFI_OUT_OF_RESOURCES  没有足够的内存来完成任务。
 */
using EFI_INSTALL_CONFIGURATION_TABLE = EFI_STATUS(EFIAPI*)(IN EFI_GUID* Guid, IN VOID* Table);

/**
 * @brief 将EFI映像加载到内存中。
 *
 * @param [in]  BootPolicy        如果为TRUE，表示请求来自启动管理器，\n
 *                                并且启动管理器试图将FilePath作为启动选项加载。\n
 *                                如果SourceBuffer不为NULL，则忽略此参数。
 * @param [in]  ParentImageHandle 调用者的映像句柄。
 * @param [in]  DevicePath        要从中加载映像的、DeviceHandle特有的文件路径。
 * @param [in]  SourceBuffer      如果非NULL，指向包含要加载映像副本的内存位置。
 * @param [in]  SourceSize        SourceBuffer的大小（以字节为单位）。如果SourceBuffer为NULL，则忽略。
 * @param [out] ImageHandle       指向返回的映像句柄的指针，该句柄在映像成功加载时创建。
 *
 * @retval EFI_SUCCESS            映像已正确加载到内存中。
 * @retval EFI_NOT_FOUND          SourceBuffer和DevicePath均为NULL。
 * @retval EFI_INVALID_PARAMETER  一个或多个参数无效。
 * @retval EFI_UNSUPPORTED        不支持该映像类型。
 * @retval EFI_OUT_OF_RESOURCES   由于资源不足，映像未加载。
 * @retval EFI_LOAD_ERROR         由于映像格式损坏或无法理解，映像未加载。
 * @retval EFI_DEVICE_ERROR       由于设备返回读取错误，映像未加载。
 * @retval EFI_ACCESS_DENIED      由于平台策略禁止加载该映像，映像未加载。ImageHandle中返回NULL。
 * @retval EFI_SECURITY_VIOLATION 映像已加载，并使用有效的EFI_LOADED_IMAGE_PROTOCOL创建了ImageHandle。\n
 *                                但是，当前平台策略规定不应启动该映像。
 */
using EFI_IMAGE_LOAD = EFI_STATUS(EFIAPI*)(IN BOOLEAN BootPolicy, IN EFI_HANDLE ParentImageHandle, IN EFI_DEVICE_PATH_PROTOCOL* DevicePath OPTIONAL, IN VOID* SourceBuffer OPTIONAL, IN UINTN SourceSize, OUT EFI_HANDLE* ImageHandle);

/**
 * @brief 将控制权转移到已加载映像的入口点。
 *
 * @param [in]  ImageHandle  要启动的映像的句柄。
 * @param [out] ExitDataSize ExitData的大小（以字节为单位）的指针。
 * @param [out] ExitData     指向数据缓冲区指针的指针，该缓冲区包含以NULL结尾的字符串，\n
 *                           后面可选地跟有附加的二进制数据。
 *
 * @retval EFI_INVALID_PARAMETER  ImageHandle是无效的映像句柄，或者该映像已用StartImage初始化过。
 * @retval EFI_SECURITY_VIOLATION 当前平台策略规定不应启动该映像。
 * @return 映像返回的退出代码。
 */
using EFI_IMAGE_START = EFI_STATUS(EFIAPI*)(IN EFI_HANDLE ImageHandle, OUT UINTN* ExitDataSize, OUT CHAR16** ExitData OPTIONAL);

/**
 * @brief 终止已加载的EFI映像并将控制权返回给启动服务。
 *
 * @param [in] ImageHandle  标识映像的句柄。此参数在入口点传递给映像。
 * @param [in] ExitStatus   映像的退出代码。
 * @param [in] ExitDataSize ExitData的大小（以字节为单位）。如果ExitStatus为EFI_SUCCESS，则忽略。
 * @param [in] ExitData     指向数据缓冲区的指针，该缓冲区包含以NULL结尾的字符串，\n
 *                          后面可选地跟有附加的二进制数据。该字符串是调用者可以用来进一步说明\n
 *                          映像退出原因的描述。仅当ExitStatus不是EFI_SUCCESS时，ExitData才有效。\n
 *                          ExitData缓冲区必须通过调用AllocatePool()分配。
 *
 * @retval EFI_SUCCESS           由ImageHandle指定的映像已卸载。
 * @retval EFI_INVALID_PARAMETER 由ImageHandle指定的映像已用LoadImage()和StartImage()\n
 *                               加载并启动，但该映像不是当前正在执行的映像。
 */
using EFI_EXIT = EFI_STATUS(EFIAPI*)(IN EFI_HANDLE ImageHandle, IN EFI_STATUS ExitStatus, IN UINTN ExitDataSize, IN CHAR16* ExitData OPTIONAL);

/**
 * @brief 卸载映像。
 *
 * @param [in] ImageHandle 标识要卸载的映像的句柄。
 *
 * @retval EFI_SUCCESS           映像已卸载。
 * @retval EFI_INVALID_PARAMETER ImageHandle不是有效的映像句柄。
 */
using EFI_IMAGE_UNLOAD = EFI_STATUS(EFIAPI*)(IN EFI_HANDLE ImageHandle);

/**
 * @brief 终止所有启动服务。
 *
 * @param [in] ImageHandle 标识正在退出的映像的句柄。
 * @param [in] MapKey      最新内存映射的键。
 *
 * @retval EFI_SUCCESS           启动服务已终止。
 * @retval EFI_INVALID_PARAMETER MapKey不正确。
 */
using EFI_EXIT_BOOT_SERVICES = EFI_STATUS(EFIAPI*)(IN EFI_HANDLE ImageHandle, IN UINTN MapKey);

/**
 * @brief 返回平台的单调递增计数。
 *
 * @param [out] Count 指向返回值的指针。
 *
 * @retval EFI_SUCCESS           已返回下一个单调计数。
 * @retval EFI_INVALID_PARAMETER Count为NULL。
 * @retval EFI_DEVICE_ERROR      设备运行不正常。
 */
using EFI_GET_NEXT_MONOTONIC_COUNT = EFI_STATUS(EFIAPI*)(OUT UINT64* Count);

/**
 * @brief 引起细粒度延迟。
 *
 * @param [in] Microseconds 要使执行暂停的微秒数。
 *
 * @retval EFI_SUCCESS 执行至少暂停了所请求的微秒数。
 */
using EFI_STALL = EFI_STATUS(EFIAPI*)(IN UINTN Microseconds);

/**
 * @brief 设置系统的看门狗定时器。
 *
 * @param [in] Timeout      要将看门狗定时器设置到的秒数。
 * @param [in] WatchdogCode 在看门狗超时事件时要记录的数字代码。
 * @param [in] DataSize     WatchdogData的大小（以字节为单位）。
 * @param [in] WatchdogData 包含以NULL结尾的字符串的数据缓冲区，\n
 *                          后面可选地跟有附加的二进制数据。
 *
 * @retval EFI_SUCCESS           超时已设置。
 * @retval EFI_INVALID_PARAMETER 提供的WatchdogCode无效。
 * @retval EFI_UNSUPPORTED       系统没有看门狗定时器。
 * @retval EFI_DEVICE_ERROR      由于硬件错误，无法对看门狗定时器进行编程。
 */
using EFI_SET_WATCHDOG_TIMER = EFI_STATUS(EFIAPI*)(IN UINTN Timeout, IN UINT64 WatchdogCode, IN UINTN DataSize, IN CHAR16* WatchdogData OPTIONAL);

/**
 * @brief 将一个或多个驱动连接到一个控制器。
 *
 * @param [in] ControllerHandle    要将驱动连接到的控制器的句柄。
 * @param [in] DriverImageHandle   指向支持EFI_DRIVER_BINDING_PROTOCOL的有序句柄列表的指针。
 * @param [in] RemainingDevicePath 指向设备路径的指针，该设备路径指定由ControllerHandle\n
 *                                 指定的控制器的子设备。
 * @param [in] Recursive           如果为TRUE，则递归调用ConnectController()，直到由ControllerHandle\n
 *                                 指定的控制器下方的整个控制器树都已创建。如果为FALSE，则控制器树只展开一层。
 *
 * @retval EFI_SUCCESS            1)一个或多个驱动已连接到ControllerHandle。\n
 *                                2)没有驱动连接到ControllerHandle，但RemainingDevicePath不为NULL，\n
 *                                且它是一个End Device Path Node。
 * @retval EFI_INVALID_PARAMETER  ControllerHandle为NULL。
 * @retval EFI_NOT_FOUND          1)系统中不存在EFI_DRIVER_BINDING_PROTOCOL实例。\n
 *                                2)没有驱动连接到ControllerHandle。
 * @retval EFI_SECURITY_VIOLATION 用户没有权限在与ControllerHandle关联的\n
 *                                或由RemainingDevicePath指定的设备路径上启动UEFI设备驱动。
 */
using EFI_CONNECT_CONTROLLER = EFI_STATUS(EFIAPI*)(IN EFI_HANDLE ControllerHandle, IN EFI_HANDLE* DriverImageHandle OPTIONAL, IN EFI_DEVICE_PATH_PROTOCOL* RemainingDevicePath OPTIONAL, IN BOOLEAN Recursive);

/**
 * @brief 从一个控制器断开一个或多个驱动。
 *
 * @param [in] ControllerHandle  要从中断开驱动的控制器的句柄。
 * @param [in] DriverImageHandle 要从ControllerHandle断开的驱动。\n
 *                               如果DriverImageHandle为NULL，则当前管理ControllerHandle的所有驱动\n
 *                               都会从ControllerHandle断开。
 * @param [in] ChildHandle       要销毁的子设备的句柄。\n
 *                               如果ChildHandle为NULL，则在驱动从ControllerHandle断开之前，\n
 *                               ControllerHandle的所有子设备都会被销毁。
 *
 * @retval EFI_SUCCESS           1)一个或多个驱动已从控制器断开。\n
 *                               2)进入时没有驱动管理ControllerHandle。\n
 *                               3) DriverImageHandle不为NULL，且进入时DriverImageHandle没有管理ControllerHandle。
 * @retval EFI_INVALID_PARAMETER 1) ControllerHandle为NULL。\n
 *                               2) DriverImageHandle不为NULL，且不是有效的EFI_HANDLE。\n
 *                               3) ChildHandle不为NULL，且不是有效的EFI_HANDLE。\n
 *                               4) DriverImageHandle不支持EFI_DRIVER_BINDING_PROTOCOL。
 * @retval EFI_OUT_OF_RESOURCES  没有足够的资源可用于从ControllerHandle断开任何驱动。
 * @retval EFI_DEVICE_ERROR      由于设备错误，无法断开控制器。
 */
using EFI_DISCONNECT_CONTROLLER = EFI_STATUS(EFIAPI*)(IN EFI_HANDLE ControllerHandle, IN EFI_HANDLE DriverImageHandle OPTIONAL, IN EFI_HANDLE ChildHandle OPTIONAL);

constexpr UINT32 EFI_OPEN_PROTOCOL_BY_HANDLE_PROTOCOL  = 0x00000001;
constexpr UINT32 EFI_OPEN_PROTOCOL_GET_PROTOCOL        = 0x00000002;
constexpr UINT32 EFI_OPEN_PROTOCOL_TEST_PROTOCOL       = 0x00000004;
constexpr UINT32 EFI_OPEN_PROTOCOL_BY_CHILD_CONTROLLER = 0x00000008;
constexpr UINT32 EFI_OPEN_PROTOCOL_BY_DRIVER           = 0x00000010;
constexpr UINT32 EFI_OPEN_PROTOCOL_EXCLUSIVE           = 0x00000020;

/**
 * @brief 查询句柄，以确定它是否支持指定的协议。如果句柄支持该协议，\n
 *        则代表调用代理打开该协议。
 *
 * @param [in]  Handle           正在打开其协议接口的句柄。
 * @param [in]  Protocol         协议已发布的唯一标识符。
 * @param [out] Interface        提供返回相应协议接口指针的地址。
 * @param [in]  AgentHandle      正在打开由Protocol和Interface指定的协议接口的代理的句柄。
 * @param [in]  ControllerHandle 如果打开协议的代理是遵循UEFI驱动模型的驱动，\n
 *                               则此参数是需要该协议接口的控制器的句柄。如果该代理不遵循UEFI驱动模型，\n
 *                               则此参数是可选的，可以为NULL。
 * @param [in]  Attributes       由Handle和Protocol指定的协议接口的打开模式。
 *
 * @retval EFI_SUCCESS           已向该协议接口的打开列表添加一项，并在Interface中返回该协议接口。
 * @retval EFI_UNSUPPORTED       Handle不支持Protocol。
 * @retval EFI_INVALID_PARAMETER 一个或多个参数无效。
 * @retval EFI_ACCESS_DENIED     当前环境无法支持所需属性。
 * @retval EFI_ALREADY_STARTED   打开列表中已有具有所需属性的项，且其代理句柄与AgentHandle相同。
 */
using EFI_OPEN_PROTOCOL = EFI_STATUS(EFIAPI*)(IN EFI_HANDLE Handle, IN EFI_GUID* Protocol, OUT VOID** Interface OPTIONAL, IN EFI_HANDLE AgentHandle, IN EFI_HANDLE ControllerHandle, IN UINT32 Attributes);

/**
 * @brief 关闭使用OpenProtocol()打开的句柄上的协议。
 *
 * @param [in] Handle           先前使用OpenProtocol()打开的、现在要关闭的协议接口的句柄。
 * @param [in] Protocol         协议已发布的唯一标识符。
 * @param [in] AgentHandle      正在关闭该协议接口的代理的句柄。
 * @param [in] ControllerHandle 如果打开协议的代理是遵循UEFI驱动模型的驱动，\n
 *                              则此参数是需要该协议接口的控制器的句柄。
 *
 * @retval EFI_SUCCESS           协议实例已关闭。
 * @retval EFI_INVALID_PARAMETER 1) Handle为NULL。\n
 *                               2) AgentHandle为NULL。\n
 *                               3) ControllerHandle不为NULL，且ControllerHandle不是有效的EFI_HANDLE。\n
 *                               4) Protocol为NULL。
 * @retval EFI_NOT_FOUND         1) Handle不支持Protocol指定的协议。\n
 *                               2)由Handle和Protocol指定的协议接口当前未被AgentHandle和ControllerHandle打开。
 */
using EFI_CLOSE_PROTOCOL = EFI_STATUS(EFIAPI*)(IN EFI_HANDLE Handle, IN EFI_GUID* Protocol, IN EFI_HANDLE AgentHandle, IN EFI_HANDLE ControllerHandle);

/**
 * @brief 检索当前已打开某个协议接口的所有代理的列表。
 *
 * @param [in]  Handle      正在查询其协议接口的句柄。
 * @param [in]  Protocol    协议已发布的唯一标识符。
 * @param [out] EntryBuffer 指向打开协议信息缓冲区的指针，其形式为\n
 *                          EFI_OPEN_PROTOCOL_INFORMATION_ENTRY结构体。
 * @param [out] EntryCount  指向EntryBuffer中条目数量的指针。
 *
 * @retval EFI_SUCCESS          已在EntryBuffer中返回打开协议信息，并在EntryCount中返回条目数量。
 * @retval EFI_OUT_OF_RESOURCES 没有足够的资源可用于分配EntryBuffer。
 * @retval EFI_NOT_FOUND        Handle不支持Protocol指定的协议。
 */
using EFI_OPEN_PROTOCOL_INFORMATION = EFI_STATUS(EFIAPI*)(IN EFI_HANDLE Handle, IN EFI_GUID* Protocol, OUT EFI_OPEN_PROTOCOL_INFORMATION_ENTRY** EntryBuffer, OUT UINTN* EntryCount);

/**
 * @brief 检索安装在句柄上的协议接口GUID列表，缓冲区从池中分配。
 *
 * @param [in]  Handle              要从中检索协议接口GUID列表的句柄。
 * @param [out] ProtocolBuffer      指向安装在Handle上的协议接口GUID指针列表的指针。
 * @param [out] ProtocolBufferCount 指向ProtocolBuffer中存在的GUID指针数量的指针。
 *
 * @retval EFI_SUCCESS           已在ProtocolBuffer中返回安装在Handle上的协议接口GUID列表，\n
 *                               并在ProtocolBufferCount中返回协议接口GUID的数量。
 * @retval EFI_OUT_OF_RESOURCES  没有足够的池内存来存储结果。
 * @retval EFI_INVALID_PARAMETER Handle为NULL。
 * @retval EFI_INVALID_PARAMETER Handle不是有效的EFI_HANDLE。
 * @retval EFI_INVALID_PARAMETER ProtocolBuffer为NULL。
 * @retval EFI_INVALID_PARAMETER ProtocolBufferCount为NULL。
 */
using EFI_PROTOCOLS_PER_HANDLE = EFI_STATUS(EFIAPI*)(IN EFI_HANDLE Handle, OUT EFI_GUID*** ProtocolBuffer, OUT UINTN* ProtocolBufferCount);

/**
 * @brief 返回支持所请求协议的句柄数组，缓冲区从池中分配。
 *
 * @param [in]  SearchType 指定要返回哪些句柄。
 * @param [in]  Protocol   提供要搜索的协议。此参数仅在SearchType为ByProtocol时有效。
 * @param [in]  SearchKey  根据SearchType提供搜索键。
 * @param [out] NoHandles  返回Buffer中的句柄数量。
 * @param [out] Buffer     指向用于返回支持Protocol的所请求句柄数组的缓冲区的指针。
 *
 * @retval EFI_SUCCESS           已在Buffer中返回句柄数组，并在NoHandles中返回Buffer中的句柄数量。
 * @retval EFI_NOT_FOUND         没有句柄匹配该搜索。
 * @retval EFI_OUT_OF_RESOURCES  没有足够的池内存来存储匹配结果。
 * @retval EFI_INVALID_PARAMETER NoHandles为NULL。
 * @retval EFI_INVALID_PARAMETER Buffer为NULL。
 */
using EFI_LOCATE_HANDLE_BUFFER = EFI_STATUS(EFIAPI*)(IN EFI_LOCATE_SEARCH_TYPE SearchType, IN EFI_GUID* Protocol OPTIONAL, IN VOID* SearchKey OPTIONAL, OUT UINTN* NoHandles, OUT EFI_HANDLE** Buffer);

/**
 * @brief 返回与给定协议匹配的第一个协议实例。
 *
 * @param [in]  Protocol     提供要搜索的协议。
 * @param [in]  Registration 从RegisterProtocolNotify()返回的可选注册键。
 * @param [out] Interface    返回时，指向与Protocol和Registration匹配的第一个接口的指针。
 *
 * @retval EFI_SUCCESS           找到与Protocol匹配的协议实例并在Interface中返回。
 * @retval EFI_NOT_FOUND         未找到与Protocol和Registration匹配的协议实例。
 * @retval EFI_INVALID_PARAMETER Interface为NULL。\n
 *                               Protocol为NULL。
 */
using EFI_LOCATE_PROTOCOL = EFI_STATUS(EFIAPI*)(IN EFI_GUID* Protocol, IN VOID* Registration OPTIONAL, OUT VOID** Interface);

/**
 * @brief 将一个或多个协议接口安装到启动服务环境中。
 *
 * @param [in, out] Handle 指向要在其上安装新协议接口的句柄的指针，\n
 *                         如果为指向NULL的指针，则分配一个新句柄。
 * @param ...              可变参数列表，包含成对的协议GUID和协议接口。
 *
 * @retval EFI_SUCCESS           所有协议接口均已安装。
 * @retval EFI_OUT_OF_RESOURCES  池中没有足够的内存来安装所有协议。
 * @retval EFI_ALREADY_STARTED   传入的Device Path Protocol实例已存在于句柄数据库中。
 * @retval EFI_INVALID_PARAMETER Handle为NULL。
 * @retval EFI_INVALID_PARAMETER Protocol已安装在Handle指定的句柄上。
 */
using EFI_INSTALL_MULTIPLE_PROTOCOL_INTERFACES = EFI_STATUS(EFIAPI*)(IN OUT EFI_HANDLE* Handle, ...);

/**
 * @brief 从启动服务环境中移除一个或多个协议接口。
 *
 * @param [in] Handle 要从中移除协议接口的句柄。
 * @param ...         可变参数列表，包含成对的协议GUID和协议接口。
 *
 * @retval EFI_SUCCESS           所有协议接口均已移除。
 * @retval EFI_INVALID_PARAMETER 其中一个协议接口先前未安装在Handle上。
 */
using EFI_UNINSTALL_MULTIPLE_PROTOCOL_INTERFACES = EFI_STATUS(EFIAPI*)(IN EFI_HANDLE Handle, ...);

/**
 * @brief 计算并返回数据缓冲区的32位CRC。
 *
 * @param [in]  Data     指向要计算32位CRC的缓冲区的指针。
 * @param [in]  DataSize 缓冲区Data中的字节数。
 * @param [out] Crc32    为Data和DataSize指定的数据缓冲区计算出的32位CRC。
 *
 * @retval EFI_SUCCESS           已为数据缓冲区计算32位CRC并在Crc32中返回。
 * @retval EFI_INVALID_PARAMETER Data为NULL。
 * @retval EFI_INVALID_PARAMETER Crc32为NULL。
 * @retval EFI_INVALID_PARAMETER DataSize为0。
 */
using EFI_CALCULATE_CRC32 = EFI_STATUS(EFIAPI*)(IN VOID* Data, IN UINTN DataSize, OUT UINT32* Crc32);

/**
 * @brief 将一个缓冲区的内容复制到另一个缓冲区。
 *
 * @param [in] Destination 内存复制的目标缓冲区指针。
 * @param [in] Source      内存复制的源缓冲区指针。
 * @param [in] Length      要从Source复制到Destination的字节数。
 */
using EFI_COPY_MEM = VOID(EFIAPI*)(IN VOID* Destination, IN VOID* Source, IN UINTN Length);

/**
 * @brief SetMem()函数用指定值填充缓冲区。
 *
 * @param [in] Buffer 要填充的缓冲区指针。
 * @param [in] Size   Buffer中要填充的字节数。
 * @param [in] Value  用于填充Buffer的值。
 */
using EFI_SET_MEM = VOID(EFIAPI*)(IN VOID* Buffer, IN UINTN Size, IN UINT8 Value);

/**
 * @brief 创建一个组内事件。
 *
 * @param [in]  Type           要创建的事件类型及其模式和属性。
 * @param [in]  NotifyTpl      事件通知的任务优先级（如果需要）。
 * @param [in]  NotifyFunction 指向事件通知函数的指针（如果有）。
 * @param [in]  NotifyContext  指向通知函数上下文的指针，与通知函数中的Context参数对应。
 * @param [in]  EventGroup     指向该事件所属组的唯一标识符的指针。\n
 *                             如果为NULL，则函数的行为与将参数传递给CreateEvent时相同。
 * @param [out] Event          如果调用成功，指向新创建事件的指针；否则未定义。
 *
 * @retval EFI_SUCCESS           事件结构已创建。
 * @retval EFI_INVALID_PARAMETER 一个或多个参数无效。
 * @retval EFI_OUT_OF_RESOURCES  无法分配事件。
 */
using EFI_CREATE_EVENT_EX = EFI_STATUS(EFIAPI*)(IN UINT32 Type, IN EFI_TPL NotifyTpl, IN EFI_EVENT_NOTIFY NotifyFunction OPTIONAL, IN const VOID* NotifyContext OPTIONAL, IN const EFI_GUID* EventGroup OPTIONAL, OUT EFI_EVENT* Event);

/**
 * @brief EFI系统表。
 */
constexpr UINT64 EFI_SYSTEM_TABLE_SIGNATURE = SIGNATURE_64('I', 'B', 'I', ' ', 'S', 'Y', 'S', 'T');
constexpr UINT32 EFI_2_110_SYSTEM_TABLE_REVISION = (2 << 16) | 110;
constexpr UINT32 EFI_2_100_SYSTEM_TABLE_REVISION = (2 << 16) | 100;
constexpr UINT32 EFI_2_90_SYSTEM_TABLE_REVISION  = (2 << 16) | 90;
constexpr UINT32 EFI_2_80_SYSTEM_TABLE_REVISION  = (2 << 16) | 80;
constexpr UINT32 EFI_2_70_SYSTEM_TABLE_REVISION  = (2 << 16) | 70;
constexpr UINT32 EFI_2_60_SYSTEM_TABLE_REVISION  = (2 << 16) | 60;
constexpr UINT32 EFI_2_50_SYSTEM_TABLE_REVISION  = (2 << 16) | 50;
constexpr UINT32 EFI_2_40_SYSTEM_TABLE_REVISION  = (2 << 16) | 40;
constexpr UINT32 EFI_2_31_SYSTEM_TABLE_REVISION  = (2 << 16) | 31;
constexpr UINT32 EFI_2_30_SYSTEM_TABLE_REVISION  = (2 << 16) | 30;
constexpr UINT32 EFI_2_20_SYSTEM_TABLE_REVISION  = (2 << 16) | 20;
constexpr UINT32 EFI_2_10_SYSTEM_TABLE_REVISION  = (2 << 16) | 10;
constexpr UINT32 EFI_2_00_SYSTEM_TABLE_REVISION  = (2 << 16) | 00;
constexpr UINT32 EFI_1_10_SYSTEM_TABLE_REVISION  = (1 << 16) | 10;
constexpr UINT32 EFI_1_02_SYSTEM_TABLE_REVISION  = (1 << 16) | 02;
constexpr UINT32 EFI_SYSTEM_TABLE_REVISION = EFI_2_70_SYSTEM_TABLE_REVISION;
constexpr UINT32 EFI_SPECIFICATION_VERSION = EFI_SYSTEM_TABLE_REVISION;

constexpr UINT64 EFI_RUNTIME_SERVICES_SIGNATURE = SIGNATURE_64('R', 'U', 'N', 'T', 'S', 'E', 'R', 'V');
constexpr UINT32 EFI_RUNTIME_SERVICES_REVISION = EFI_SPECIFICATION_VERSION;

/**
 * @struct EFI_BOOT_SERVICES
 * @brief EFI启动服务表。
 */
struct EFI_BOOT_SERVICES
{
	EFI_TABLE_HEADER Hdr; ///< EFI启动服务表表头。
	/* vvv 任务优先级服务 vvv */
	EFI_RAISE_TPL RaiseTPL;
	EFI_RESTORE_TPL RestoreTPL;
	/* vvv 内存服务 vvv */
	EFI_ALLOCATE_PAGES AllocatePages;
	EFI_FREE_PAGES FreePages;
	EFI_GET_MEMORY_MAP GetMemoryMap;
	EFI_ALLOCATE_POOL AllocatePool;
	EFI_FREE_POOL FreePool;
	/* vvv 事件与定时器服务 vvv */
	EFI_CREATE_EVENT CreateEvent;
	EFI_SET_TIMER SetTimer;
	EFI_WAIT_FOR_EVENT WaitForEvent;
	EFI_SIGNAL_EVENT SignalEvent;
	EFI_CLOSE_EVENT CloseEvent;
	EFI_CHECK_EVENT CheckEvent;
	/* vvv 协议处理服务 vvv */
	EFI_INSTALL_PROTOCOL_INTERFACE InstallProtocolInterface;
	EFI_REINSTALL_PROTOCOL_INTERFACE ReinstallProtocolInterface;
	EFI_UNINSTALL_PROTOCOL_INTERFACE UninstallProtocolInterface;
	EFI_HANDLE_PROTOCOL HandleProtocol;
	VOID* Reserved;
	EFI_REGISTER_PROTOCOL_NOTIFY RegisterProtocolNotify;
	EFI_LOCATE_HANDLE LocateHandle;
	EFI_LOCATE_DEVICE_PATH LocateDevicePath;
	EFI_INSTALL_CONFIGURATION_TABLE InstallConfigurationTable;
	/* vvv 映像服务 vvv */
	EFI_IMAGE_LOAD LoadImage;
	EFI_IMAGE_START StartImage;
	EFI_EXIT Exit;
	EFI_IMAGE_UNLOAD UnloadImage;
	EFI_EXIT_BOOT_SERVICES ExitBootServices;
	/* vvv 杂项服务 vvv */
	EFI_GET_NEXT_MONOTONIC_COUNT GetNextMonotonicCount;
	EFI_STALL Stall;
	EFI_SET_WATCHDOG_TIMER SetWatchdogTimer;
	/* vvv 驱动支持服务 vvv */
	EFI_CONNECT_CONTROLLER ConnectController;
	EFI_DISCONNECT_CONTROLLER DisconnectController;
	/* vvv 打开与关闭协议服务 vvv */
	EFI_OPEN_PROTOCOL OpenProtocol;
	EFI_CLOSE_PROTOCOL CloseProtocol;
	EFI_OPEN_PROTOCOL_INFORMATION OpenProtocolInformation;
	/* vvv 库服务 vvv */
	EFI_PROTOCOLS_PER_HANDLE ProtocolsPerHandle;
	EFI_LOCATE_HANDLE_BUFFER LocateHandleBuffer;
	EFI_LOCATE_PROTOCOL LocateProtocol;
	EFI_INSTALL_MULTIPLE_PROTOCOL_INTERFACES InstallMultipleProtocolInterfaces;
	EFI_UNINSTALL_MULTIPLE_PROTOCOL_INTERFACES UninstallMultipleProtocolInterfaces;
	/* vvv 32位CRC服务 vvv */
	EFI_CALCULATE_CRC32 CalculateCrc32;
	/* vvv 杂项服务 vvv */
	EFI_COPY_MEM CopyMem;
	EFI_SET_MEM SetMem;
	EFI_CREATE_EVENT_EX CreateEventEx;
};

/**
 * @struct EFI_CONFIGURATION_TABLE
 * 
 * @brief 包含一组GUID/指针对，由EFI系统表中的ConfigurationTable字段组成。
 */
struct EFI_CONFIGURATION_TABLE
{
	EFI_GUID VendorGuid; ///< 唯一标识系统配置表的128位GUID值。
	VOID* VendorTable; ///< 指向与VendorGuid关联的表的指针。
};

/**
 * @struct EFI_SYSTEM_TABLE
 *
 * @brief EFI系统表。
 */
struct EFI_SYSTEM_TABLE
{
	EFI_TABLE_HEADER Hdr; ///< EFI系统表的表头。
	CHAR16* FirmwareVendor; ///< 一个以空字符结尾的字符串指针，用于标识为该平台生产系统固件的供应商。
	UINT32 FirmwareRevision; ///< 一个固件供应商特定的值，用于标识平台系统固件的版本。
	EFI_HANDLE ConsoleInHandle; ///< 活动控制台输入设备的句柄。此句柄必须支持EFI_SIMPLE_TEXT_INPUT_PROTOCOL和EFI_SIMPLE_TEXT_INPUT_EX_PROTOCOL。
								///< 如果没有活动控制台，这些协议也必须存在。
	EFI_SIMPLE_TEXT_INPUT_PROTOCOL* ConIn; ///< 指向与ConsoleInHandle相关联的EFI_SIMPLE_TEXT_INPUT_PROTOCOL接口的指针。
	EFI_HANDLE ConsoleOutHandle; ///< 活动控制台输出设备的句柄。此句柄必须支持EFI_SIMPLE_TEXT_OUTPUT_PROTOCOL。
								 ///< 如果没有活动控制台，这些协议也必须存在。
	EFI_SIMPLE_TEXT_OUTPUT_PROTOCOL* ConOut; ///< 一个指向与ConsoleOutHandle关联的EFI_SIMPLE_TEXT_OUTPUT_PROTOCOL接口的指针。
	EFI_HANDLE StandardErrorHandle; ///< 活动标准错误控制台设备的句柄。
									///< 此句柄必须支持EFI_SIMPLE_TEXT_OUTPUT_PROTOCOL。
									///< 如果没有活动控制台，此协议也必须存在。
	EFI_SIMPLE_TEXT_OUTPUT_PROTOCOL* StdErr; ///< 指向与StandardErrorHandle相关联的EFI_SIMPLE_TEXT_OUTPUT_PROTOCOL接口的指针。
	EFI_RUNTIME_SERVICES* RuntimeServices; ///< 指向EFI运行时服务表的指针。
	EFI_BOOT_SERVICES* BootServices; ///< 指向EFI启动服务表的指针。
	UINTN NumberOfTableEntries; ///< ConfigurationTable缓冲区中的系统配置表数量。
	EFI_CONFIGURATION_TABLE* ConfigurationTable; ///< 指向系统配置表的指针。
												 ///< 表中的条目数量为NumberOfTableEntries。
};

#endif
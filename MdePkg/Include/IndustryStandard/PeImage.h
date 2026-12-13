/**
 * @file Include/IndustryStandard/PeImage.h
 * @author LinhengXilan
 * @version 0.0.0.8
 * @date 2026-12-13
 *
 * @brief PE32、PE32+和TE的EFI映像格式。
 *        请注意，PE32与PE32+的部分数据结构不同。
 *        EFI_IMAGE_NT_HEADERS32用于PE32，EFI_IMAGE_NT_HEADERS64用于PE32+。
 * 
 * @note 本文件依据Visual Studio、Microsoft Portable Executable and Common Object File Format Specification, Revision 9.3 - December 29, 2015编写。
 *       本文件还包含PI Specification, Revision 1.0中的一些定义。
 * 
 * @copyright Copyright (c) 2006 - 2018, Intel Corporation. All rights reserved.<BR>
 * Portions copyright (c) 2008 - 2009, Apple Inc. All rights reserved.<BR>
 * Portions Copyright (c) 2016 - 2020, Hewlett Packard Enterprise Development LP. All rights reserved.<BR>
 * Portions Copyright (c) 2022, Loongson Technology Corporation Limited. All rights reserved.<BR>
 * Copyright (c) 2026 LinhengXilan.
 * SPDX-License-Identifier: BSD-2-Clause-Patent
 */

#ifndef __INDUSTRYATANDARD_PEIMAGE_H__
#define __INDUSTRYATANDARD_PEIMAGE_H__

#include <Uefi/UefiBaseType.h>

 //
 // EXE文件格式
 //
constexpr UINT16 EFI_IMAGE_DOS_SIGNATURE    = SIGNATURE_16('M', 'Z');
constexpr UINT16 EFI_IMAGE_OS2_SIGNATURE    = SIGNATURE_16('N', 'E');
constexpr UINT16 EFI_IMAGE_OS2_SIGNATURE_LE = SIGNATURE_16('L', 'E');
constexpr UINT32 EFI_IMAGE_NT_SIGNATURE     = SIGNATURE_32('P', 'E', '\0', '\0');

/**
 * @brief PE映像可以以一个可选的DOS头开始，这样映像在DOS下运行时可以打印错误信息。
 */
struct EFI_IMAGE_DOS_HEADER
{
	UINT16 e_magic;    ///< 魔数。
	UINT16 e_cblp;     ///< 文件最后一页的字节数。
	UINT16 e_cp;       ///< 文件中的页数。
	UINT16 e_crlc;     ///< 重定位项数。
	UINT16 e_cparhdr;  ///< 头部大小（以段落为单位）。
	UINT16 e_minalloc; ///< 所需的最小额外段落数。
	UINT16 e_maxalloc; ///< 所需的最大额外段落数。
	UINT16 e_ss;       ///< 初始（相对）SS值。
	UINT16 e_sp;       ///< 初始SP值。
	UINT16 e_csum;     ///< 校验和。
	UINT16 e_ip;       ///< 初始IP值。
	UINT16 e_cs;       ///< 初始（相对）CS值。
	UINT16 e_lfarlc;   ///< 重定位表的文件地址。
	UINT16 e_ovno;     ///< 覆盖层编号。
	UINT16 e_res[4];   ///< 保留字。
	UINT16 e_oemid;    ///< OEM标识符（用于e_oeminfo）。
	UINT16 e_oeminfo;  ///< OEM信息；与e_oemid相关。
	UINT16 e_res2[10]; ///< 保留字。
	UINT32 e_lfanew;   ///< 新EXE头的文件地址。
};

/**
 * @brief EFI映像的PE32+机器类型
 */
constexpr UINT16 IMAGE_FILE_MACHINE_I386           = 0x014c;
constexpr UINT16 IMAGE_FILE_MACHINE_IA64           = 0x0200;
constexpr UINT16 IMAGE_FILE_MACHINE_EBC            = 0x0EBC;
constexpr UINT16 IMAGE_FILE_MACHINE_X64            = 0x8664;
constexpr UINT16 IMAGE_FILE_MACHINE_ARMTHUMB_MIXED = 0x01c2;
constexpr UINT16 IMAGE_FILE_MACHINE_ARM64          = 0xAA64;
constexpr UINT16 IMAGE_FILE_MACHINE_RISCV32        = 0x5032;
constexpr UINT16 IMAGE_FILE_MACHINE_RISCV64        = 0x5064;
constexpr UINT16 IMAGE_FILE_MACHINE_RISCV128       = 0x5128;
constexpr UINT16 IMAGE_FILE_MACHINE_LOONGARCH32    = 0x6232;
constexpr UINT16 IMAGE_FILE_MACHINE_LOONGARCH64    = 0x6264;

/**
 * @brief Characteristics标志位
 */
constexpr UINT16 EFI_IMAGE_FILE_RELOCS_STRIPPED     = BIT0;  ///< 0x0001 已从文件中移除重定位信息。
constexpr UINT16 EFI_IMAGE_FILE_EXECUTABLE_IMAGE    = BIT1;  ///< 0x0002 文件可执行（即没有未解析的外部引用）。
constexpr UINT16 EFI_IMAGE_FILE_LINE_NUMS_STRIPPED  = BIT2;  ///< 0x0004 已从文件中移除行号。
constexpr UINT16 EFI_IMAGE_FILE_LOCAL_SYMS_STRIPPED = BIT3;  ///< 0x0008 已从文件中移除局部符号。
constexpr UINT16 EFI_IMAGE_FILE_LARGE_ADDRESS_AWARE = BIT5;  ///< 0x0020 支持大于2GB的地址。
constexpr UINT16 EFI_IMAGE_FILE_BYTES_REVERSED_LO   = BIT7;  ///< 0x0080 机器字中的字节顺序被反转。
constexpr UINT16 EFI_IMAGE_FILE_32BIT_MACHINE       = BIT8;  ///< 0x0100 32位字长机器。
constexpr UINT16 EFI_IMAGE_FILE_DEBUG_STRIPPED      = BIT9;  ///< 0x0200 调试信息已从文件中移除（放入.DBG文件）。
constexpr UINT16 EFI_IMAGE_FILE_SYSTEM              = BIT12; ///< 0x1000 系统文件。
constexpr UINT16 EFI_IMAGE_FILE_DLL                 = BIT13; ///< 0x2000 文件是DLL。
constexpr UINT16 EFI_IMAGE_FILE_BYTES_REVERSED_HI   = BIT15; ///< 0x8000 机器字中的字节顺序被反转。

/**
 * @brief COFF文件头（对象和映像）。
 */
struct EFI_IMAGE_FILE_HEADER
{
	UINT16 Machine;
	UINT16 NumberOfSections;
	UINT32 TimeDateStamp;
	UINT32 PointerToSymbolTable;
	UINT32 NumberOfSymbols;
	UINT16 SizeOfOptionalHeader;
	UINT16 Characteristics;
};

/**
 * @brief 头数据目录。
 */
struct EFI_IMAGE_DATA_DIRECTORY
{
	UINT32 VirtualAddress;
	UINT32 Size;
};

/**
 * @brief 目录项
 */
constexpr UINT8 EFI_IMAGE_DIRECTORY_ENTRY_EXPORT      = 0;
constexpr UINT8 EFI_IMAGE_DIRECTORY_ENTRY_IMPORT      = 1;
constexpr UINT8 EFI_IMAGE_DIRECTORY_ENTRY_RESOURCE    = 2;
constexpr UINT8 EFI_IMAGE_DIRECTORY_ENTRY_EXCEPTION   = 3;
constexpr UINT8 EFI_IMAGE_DIRECTORY_ENTRY_SECURITY    = 4;
constexpr UINT8 EFI_IMAGE_DIRECTORY_ENTRY_BASERELOC   = 5;
constexpr UINT8 EFI_IMAGE_DIRECTORY_ENTRY_DEBUG       = 6;
constexpr UINT8 EFI_IMAGE_DIRECTORY_ENTRY_COPYRIGHT   = 7;
constexpr UINT8 EFI_IMAGE_DIRECTORY_ENTRY_GLOBALPTR   = 8;
constexpr UINT8 EFI_IMAGE_DIRECTORY_ENTRY_TLS         = 9;
constexpr UINT8 EFI_IMAGE_DIRECTORY_ENTRY_LOAD_CONFIG = 10;
constexpr UINT8 EFI_IMAGE_NUMBER_OF_DIRECTORY_ENTRIES = 16;

/**
 * @attention EFI_IMAGE_NT_OPTIONAL_HDR64_MAGIC表示PE32+，必须使用EFI_IMAGE_OPTIONAL_HEADER64。\n
 *            数据结构仅在NT附加字段之后有所不同。
 */
constexpr UINT16 EFI_IMAGE_NT_OPTIONAL_HDR64_MAGIC = 0x20b;

/**
 * @brief EFI映像的PE32+子系统类型
 */
constexpr UINT16 EFI_IMAGE_SUBSYSTEM_UNKNOWN                 = 0;
constexpr UINT16 EFI_IMAGE_SUBSYSTEM_NATIVE                  = 1;
constexpr UINT16 EFI_IMAGE_SUBSYSTEM_WINDOWS_GUI             = 2;
constexpr UINT16 EFI_IMAGE_SUBSYSTEM_WINDOWS_CUI             = 3;
constexpr UINT16 EFI_IMAGE_SUBSYSTEM_OS2_CUI                 = 5;
constexpr UINT16 EFI_IMAGE_SUBSYSTEM_POSIX_CUI               = 7;
constexpr UINT16 EFI_IMAGE_SUBSYSTEM_EFI_APPLICATION         = 10;
constexpr UINT16 EFI_IMAGE_SUBSYSTEM_EFI_BOOT_SERVICE_DRIVER = 11;
constexpr UINT16 EFI_IMAGE_SUBSYSTEM_EFI_RUNTIME_DRIVER      = 12;

/**
 * @brief PE32+的可选头标准字段。
 */
struct EFI_IMAGE_OPTIONAL_HEADER64
{
	/* vvv 标准字段 vvv */
	UINT16 Magic;
	UINT8 MajorLinkerVersion;
	UINT8 MinorLinkerVersion;
	UINT32 SizeOfCode;
	UINT32 SizeOfInitializedData;
	UINT32 SizeOfUninitializedData;
	UINT32 AddressOfEntryPoint;
	UINT32 BaseOfCode;

	/* vvv 可选头Windows特定字段 vvv */
	UINT64 ImageBase;
	UINT32 SectionAlignment;
	UINT32 FileAlignment;
	UINT16 MajorOperatingSystemVersion;
	UINT16 MinorOperatingSystemVersion;
	UINT16 MajorImageVersion;
	UINT16 MinorImageVersion;
	UINT16 MajorSubsystemVersion;
	UINT16 MinorSubsystemVersion;
	UINT32 Win32VersionValue;
	UINT32 SizeOfImage;
	UINT32 SizeOfHeaders;
	UINT32 CheckSum;
	UINT16 Subsystem;
	UINT16 DllCharacteristics;
	UINT64 SizeOfStackReserve;
	UINT64 SizeOfStackCommit;
	UINT64 SizeOfHeapReserve;
	UINT64 SizeOfHeapCommit;
	UINT32 LoaderFlags;
	UINT32 NumberOfRvaAndSizes;
	EFI_IMAGE_DATA_DIRECTORY DataDirectory[EFI_IMAGE_NUMBER_OF_DIRECTORY_ENTRIES];
};

/**
 * @attention EFI_IMAGE_HEADERS64仅供工具使用。
 */
struct EFI_IMAGE_NT_HEADERS64
{
	UINT32 Signature;
	EFI_IMAGE_FILE_HEADER FileHeader;
	EFI_IMAGE_OPTIONAL_HEADER64 OptionalHeader;
};

constexpr UINT8 EFI_IMAGE_SIZEOF_SHORT_NAME = 8;

/**
 * @brief 节表。\n
 *        该表紧跟在可选头之后。
 */
struct EFI_IMAGE_SECTION_HEADER {
	UINT8 Name[EFI_IMAGE_SIZEOF_SHORT_NAME];
	union {
		UINT32 PhysicalAddress;
		UINT32 VirtualSize;
	} Misc;
	UINT32 VirtualAddress;
	UINT32 SizeOfRawData;
	UINT32 PointerToRawData;
	UINT32 PointerToRelocations;
	UINT32 PointerToLinenumbers;
	UINT16 NumberOfRelocations;
	UINT16 NumberOfLinenumbers;
	UINT32 Characteristics;
};

constexpr UINT8 EFI_IMAGE_SIZEOF_SECTION_HEADER = 40;

struct EFI_IMAGE_BASE_RELOCATION
{
	UINT32 VirtualAddress;
	UINT32 SizeOfBlock;
};


/* vvv 基址重定位类型 vvv */
constexpr UINT8 EFI_IMAGE_REL_BASED_ABSOLUTE       = 0;
constexpr UINT8 EFI_IMAGE_REL_BASED_HIGH           = 1;
constexpr UINT8 EFI_IMAGE_REL_BASED_LOW            = 2;
constexpr UINT8 EFI_IMAGE_REL_BASED_HIGHLOW        = 3;
constexpr UINT8 EFI_IMAGE_REL_BASED_HIGHADJ        = 4;
constexpr UINT8 EFI_IMAGE_REL_BASED_MIPS_JMPADDR   = 5;
constexpr UINT8 EFI_IMAGE_REL_BASED_ARM_MOV32A     = 5;
constexpr UINT8 EFI_IMAGE_REL_BASED_ARM_MOV32T     = 7;
constexpr UINT8 EFI_IMAGE_REL_BASED_IA64_IMM64     = 9;
constexpr UINT8 EFI_IMAGE_REL_BASED_MIPS_JMPADDR16 = 9;
constexpr UINT8 EFI_IMAGE_REL_BASED_DIR64          = 10;

#endif
/**
 * @file Library/BasePrintLib/PrintLibInternal.cpp
 * @author LinhengXilan
 * @version 0.0.0.8
 * @date 2026-12-13
 *
 * @brief 打印库内部工作函数。
 *
 * @copyright Copyright (c) 2006 - 2018, Intel Corporation. All rights reserved.<BR>
 *            Copyright (c) 2026 LinhengXilan.
 *            SPDX-License-Identifier: BSD-2-Clause-Patent
 */

#include "PrintLibInternal.h"

constexpr UINTN WARNING_STATUS_NUMBER = 7;
constexpr UINTN ERROR_STATUS_NUMBER = 35;

/**
 * @brief 安全打印检查。
 */
constexpr UINT32 RSIZE_MAX = PcdGet32(Pcd::MaximumUnicodeStringLength);
constexpr UINT32 ASCII_RSIZE_MAX = PcdGet32(Pcd::MaximumAsciiStringLength);

#define SAFE_PRINT_CONSTRAINT_CHECK(Expression, RetVal) \
do                      \
{                       \
	ASSERT(Expression); \
	if (!(Expression))  \
	{                   \
		return RetVal;  \
	}                   \
} while (FALSE)

GLOBAL_REMOVE_IF_UNREFERENCED inline constexpr CHAR8 mHexStr[] = { '0', '1', '2', '3', '4', '5', '6', '7', '8', '9', 'A', 'B', 'C', 'D', 'E', 'F' };

/**
 * @brief 最长字符串：RETURN_WARN_BUFFER_TOO_SMALL => 24个字符加NUL字节。
 */
GLOBAL_REMOVE_IF_UNREFERENCED inline constexpr CHAR8 mWarningString[][24 + 1] = {
	"Success",                  //  RETURN_SUCCESS                = 0
	"Warning Unknown Glyph",    //  RETURN_WARN_UNKNOWN_GLYPH     = 1
	"Warning Delete Failure",   //  RETURN_WARN_DELETE_FAILURE    = 2
	"Warning Write Failure",    //  RETURN_WARN_WRITE_FAILURE     = 3
	"Warning Buffer Too Small", //  RETURN_WARN_BUFFER_TOO_SMALL  = 4
	"Warning Stale Data",       //  RETURN_WARN_STALE_DATA        = 5
	"Warning File System",      //  RETURN_WARN_FILE_SYSTEM       = 6
	"Warning Reset Required",   //  RETURN_WARN_RESET_REQUIRED    = 7
};

/**
 * @brief 最长字符串：RETURN_INCOMPATIBLE_VERSION => 20个字符加NUL字节。
 */
GLOBAL_REMOVE_IF_UNREFERENCED inline constexpr CHAR8 mErrorString[][20 + 1] = {
	"Load Error",			//  RETURN_LOAD_ERROR             = 1  | MAX_BIT
	"Invalid Parameter",	//  RETURN_INVALID_PARAMETER      = 2  | MAX_BIT
	"Unsupported",			//  RETURN_UNSUPPORTED            = 3  | MAX_BIT
	"Bad Buffer Size",		//  RETURN_BAD_BUFFER_SIZE        = 4  | MAX_BIT
	"Buffer Too Small",		//  RETURN_BUFFER_TOO_SMALL,      = 5  | MAX_BIT
	"Not Ready",			//  RETURN_NOT_READY              = 6  | MAX_BIT
	"Device Error",			//  RETURN_DEVICE_ERROR           = 7  | MAX_BIT
	"Write Protected",		//  RETURN_WRITE_PROTECTED        = 8  | MAX_BIT
	"Out of Resources",		//  RETURN_OUT_OF_RESOURCES       = 9  | MAX_BIT
	"Volume Corrupt",		//  RETURN_VOLUME_CORRUPTED       = 10 | MAX_BIT
	"Volume Full",			//  RETURN_VOLUME_FULL            = 11 | MAX_BIT
	"No Media",				//  RETURN_NO_MEDIA               = 12 | MAX_BIT
	"Media changed",		//  RETURN_MEDIA_CHANGED          = 13 | MAX_BIT
	"Not Found",			//  RETURN_NOT_FOUND              = 14 | MAX_BIT
	"Access Denied",		//  RETURN_ACCESS_DENIED          = 15 | MAX_BIT
	"No Response",			//  RETURN_NO_RESPONSE            = 16 | MAX_BIT
	"No mapping",			//  RETURN_NO_MAPPING             = 17 | MAX_BIT
	"Time out",				//  RETURN_TIMEOUT                = 18 | MAX_BIT
	"Not started",			//  RETURN_NOT_STARTED            = 19 | MAX_BIT
	"Already started",		//  RETURN_ALREADY_STARTED        = 20 | MAX_BIT
	"Aborted",				//  RETURN_ABORTED                = 21 | MAX_BIT
	"ICMP Error",			//  RETURN_ICMP_ERROR             = 22 | MAX_BIT
	"TFTP Error",			//  RETURN_TFTP_ERROR             = 23 | MAX_BIT
	"Protocol Error",		//  RETURN_PROTOCOL_ERROR         = 24 | MAX_BIT
	"Incompatible Version",	//  RETURN_INCOMPATIBLE_VERSION   = 25 | MAX_BIT
	"Security Violation",	//  RETURN_SECURITY_VIOLATION     = 26 | MAX_BIT
	"CRC Error",			//  RETURN_CRC_ERROR              = 27 | MAX_BIT
	"End of Media",			//  RETURN_END_OF_MEDIA           = 28 | MAX_BIT
	"Reserved (29)",		//  RESERVED                      = 29 | MAX_BIT
	"Reserved (30)",		//  RESERVED                      = 30 | MAX_BIT
	"End of File",			//  RETURN_END_OF_FILE            = 31 | MAX_BIT
	"Invalid Language",		//  RETURN_INVALID_LANGUAGE       = 32 | MAX_BIT
	"Compromised Data",		//  RETURN_COMPROMISED_DATA       = 33 | MAX_BIT
	"IP Address Conflict",	//  RETURN_IP_ADDRESS_CONFLICT    = 34 | MAX_BIT
	"HTTP Error"			//  RETURN_HTTP_ERROR             = 35 | MAX_BIT
};

CHAR8* BasePrintLibValueToString(IN OUT CHAR8* Buffer, IN INT64 Value, IN UINTN Radix)
{
	UINT32  Remainder;
	// 按逆序逐位进行转换的循环。
	*Buffer = 0;
	do
	{
		Value = static_cast<INT64>(DivU64x32Remainder(static_cast<UINT64>(Value), static_cast<UINT32>(Radix), &Remainder));
		*++Buffer = mHexStr[Remainder];
	} while (Value != 0);
	// 返回已填充缓冲区末尾的指针。
	return Buffer;
}

UINTN EFIAPI BasePrintLibSPrint(OUT CHAR8* StartOfBuffer, IN UINTN BufferSize, IN UINTN Flags, IN const CHAR8* FormatString, ...)
{
	VA_LIST Marker;
	VA_START(Marker, FormatString);
	UINTN NumberOfPrinted = BasePrintLibSPrintMarker(StartOfBuffer, BufferSize, Flags, FormatString, Marker, NULL);
	VA_END(Marker);
	return NumberOfPrinted;
}

CHAR8* BasePrintLibFillBuffer(OUT CHAR8* Buffer, IN CHAR8* EndBuffer, IN INTN Length, IN UINTN Character, IN INTN Increment)
{
	for (INTN Index = 0; Index < Length && Buffer < EndBuffer; Index++)
	{
		*Buffer = static_cast<CHAR8>(Character);
		if (Increment != 1)
		{
			*(Buffer + 1) = static_cast<CHAR8>(Character >> 8);
		}

		Buffer += Increment;
	}
	return Buffer;
}

UINTN BasePrintLibSPrintMarker(OUT CHAR8* Buffer, IN UINTN BufferSize, IN UINTN Flags, IN const CHAR8* Format, IN VA_LIST VaListMarker OPTIONAL, IN BASE_LIST BaseListMarker OPTIONAL)
{
	CHAR8* OriginalBuffer;
	CHAR8* EndBuffer;
	CHAR8 ValueBuffer[MAXIMUM_VALUE_CHARACTERS];
	UINT32 BytesPerOutputCharacter;
	UINTN BytesPerFormatCharacter;
	UINTN FormatMask;
	UINTN FormatCharacter;
	UINTN Width;
	UINTN Precision;
	INT64 Value;
	const CHAR8* ArgumentString;
	UINTN Character;
	GUID* TmpGuid;
	TIME* TmpTime;
	UINTN Count;
	UINTN ArgumentMask;
	INTN BytesPerArgumentCharacter;
	UINTN ArgumentCharacter;
	BOOLEAN Done;
	UINTN Index;
	CHAR8 Prefix;
	BOOLEAN ZeroPad;
	BOOLEAN Comma;
	UINTN Digits;
	UINTN Radix;
	RETURN_STATUS Status;
	UINT32 GuidData1;
	UINT16 GuidData2;
	UINT16 GuidData3;
	UINTN LengthToReturn;

	// 如果修改此代码，请务必使此函数的2个版本保持一致。
	// BasePrintLib和
	// DxePrintLibPrint2Protocol（两个PrintLib实例）中都有几乎相同的逻辑。

	// 1. 当BufferSize > 0且
	//    Flags中未设置COUNT_ONLY_NO_PRINT时，Buffer不能为空指针。
	if (BufferSize > 0 && (Flags & COUNT_ONLY_NO_PRINT) == 0)
	{
		SAFE_PRINT_CONSTRAINT_CHECK((Buffer != NULL), 0);
	}

	// 2. 当BufferSize > 0或
	//    Flags中设置了COUNT_ONLY_NO_PRINT时，Format不能为空指针。
	if (BufferSize > 0 || (Flags & COUNT_ONLY_NO_PRINT) != 0)
	{
		SAFE_PRINT_CONSTRAINT_CHECK((Format != NULL), 0);
	}

	// 3. 对于Unicode输出，BufferSize不得大于RSIZE_MAX；
	//    对于Ascii输出，则不得大于ASCII_RSIZE_MAX。
	if ((Flags & OUTPUT_UNICODE) != 0)
	{
		if constexpr (RSIZE_MAX != 0)
		{
			SAFE_PRINT_CONSTRAINT_CHECK((BufferSize <= RSIZE_MAX), 0);
		}

		BytesPerOutputCharacter = 2;
	}
	else
	{
		if constexpr (ASCII_RSIZE_MAX != 0)
		{
			SAFE_PRINT_CONSTRAINT_CHECK((BufferSize <= ASCII_RSIZE_MAX), 0);
		}

		BytesPerOutputCharacter = 1;
	}

	// 4. Format包含的Unicode字符数不得超过RSIZE_MAX，
	//    包含的Ascii字符数不得超过ASCII_RSIZE_MAX。
	if ((Flags & FORMAT_UNICODE) != 0)
	{
		if constexpr (RSIZE_MAX != 0)
		{
			SAFE_PRINT_CONSTRAINT_CHECK((StrnLenS((CHAR16*)Format, RSIZE_MAX + 1) <= RSIZE_MAX), 0);
		}

		BytesPerFormatCharacter = 2;
		FormatMask = 0xffff;
	}
	else
	{
		if constexpr (ASCII_RSIZE_MAX != 0)
		{
			SAFE_PRINT_CONSTRAINT_CHECK((AsciiStrnLenS(Format, ASCII_RSIZE_MAX + 1) <= ASCII_RSIZE_MAX), 0);
		}

		BytesPerFormatCharacter = 1;
		FormatMask = 0xff;
	}

	if ((Flags & COUNT_ONLY_NO_PRINT) != 0)
	{
		if (BufferSize == 0)
		{
			Buffer = NULL;
		}
	}
	else 
	{
		// 仅在计数时可以不带Buffer运行。
		if (BufferSize == 0)
		{
			return 0;
		}
	}

	LengthToReturn = 0;
	EndBuffer = NULL;
	OriginalBuffer = NULL;

	// 为Null终止符预留空间。
	if (Buffer != NULL)
	{
		BufferSize--;
		OriginalBuffer = Buffer;

		// 设置输入Buffer末尾的标记。
		EndBuffer = Buffer + BufferSize * BytesPerOutputCharacter;
	}

	// 从格式字符串中获取第一个字符。
	FormatCharacter = ((*Format & 0xff) | ((BytesPerFormatCharacter == 1) ? 0 : *(Format + 1) << 8)) & FormatMask;

	// 循环直到到达格式字符串末尾或输出缓冲区已满。
	while (FormatCharacter != 0)
	{
		if (Buffer != NULL && Buffer >= EndBuffer)
		{
			break;
		}

		// 清除所有标志位，但可能传入的标志位除外。
		Flags &= OUTPUT_UNICODE | FORMAT_UNICODE | COUNT_ONLY_NO_PRINT;

		// 将默认宽度设为0，将默认精度设为1。
		Width = 0;
		Precision = 1;
		Prefix = 0;
		Comma = FALSE;
		ZeroPad = FALSE;
		Count = 0;
		Digits = 0;

		switch (FormatCharacter)
		{
		case '%':
			// 解析Flags和宽度。
			for (Done = FALSE; !Done; )
			{
				Format += BytesPerFormatCharacter;
				FormatCharacter = ((*Format & 0xff) | (BytesPerFormatCharacter == 1 ? 0 : *(Format + 1) << 8)) & FormatMask;
				switch (FormatCharacter)
				{
				case '.':
					Flags |= PRECISION;
					break;
				case '-':
					Flags |= LEFT_JUSTIFY;
					break;
				case '+':
					Flags |= PREFIX_SIGN;
					break;
				case ' ':
					Flags |= PREFIX_BLANK;
					break;
				case ',':
					Flags |= COMMA_TYPE;
					break;
				case 'L':
				case 'l':
					Flags |= LONG_TYPE;
					break;
				case '*':
					if ((Flags & PRECISION) == 0)
					{
						Flags |= PAD_TO_WIDTH;
						if (BaseListMarker == NULL)
						{
							Width = VA_ARG(VaListMarker, UINTN);
						}
						else
						{
							Width = BASE_ARG(BaseListMarker, UINTN);
						}
					}
					else {
						if (BaseListMarker == NULL)
						{
							Precision = VA_ARG(VaListMarker, UINTN);
						}
						else {
							Precision = BASE_ARG(BaseListMarker, UINTN);
						}
					}
					break;
				case '0':
					if ((Flags & PRECISION) == 0)
					{
						Flags |= PREFIX_ZERO;
					}

				case '1':
				case '2':
				case '3':
				case '4':
				case '5':
				case '6':
				case '7':
				case '8':
				case '9':
					for (Count = 0; FormatCharacter >= '0' && FormatCharacter <= '9'; )
					{
						Count = Count * 10 + FormatCharacter - '0';
						Format += BytesPerFormatCharacter;
						FormatCharacter = ((*Format & 0xff) | (BytesPerFormatCharacter == 1 ? 0 : *(Format + 1) << 8)) & FormatMask;
					}

					Format -= BytesPerFormatCharacter;
					if ((Flags & PRECISION) == 0)
					{
						Flags |= PAD_TO_WIDTH;
						Width = Count;
					}
					else
					{
						Precision = Count;
					}

					break;

				case '\0':
					// 在查找标志、宽度、精度和类型时，如果格式字符串意外终止，
					// 则不产生任何输出。
					Format -= BytesPerFormatCharacter;
					Precision = 0;
					
					[[fallthrough]];
					default:
					Done = TRUE;
					break;
				}
			}

			// 处理每种参数类型。
			switch (FormatCharacter)
			{
			case 'p':
				// 对于类型p，空格、+、0、L和l标志均无效。
				Flags &= ~(PREFIX_BLANK | PREFIX_SIGN | PREFIX_ZERO | LONG_TYPE);
				if constexpr (sizeof(VOID*) > 4)
				{
					Flags |= LONG_TYPE;
				}
				[[fallthrough]];
			case 'X':
				Flags |= PREFIX_ZERO;
				[[fallthrough]];
			case 'x':
				Flags |= RADIX_HEX;
				[[fallthrough]];
			case 'u':
				if ((Flags & RADIX_HEX) == 0)
				{
					Flags &= ~static_cast<UINTN>(PREFIX_SIGN);
					Flags |= UNSIGNED_TYPE;
				}
				[[fallthrough]];
			case 'd':
				if ((Flags & LONG_TYPE) == 0)
				{
					// 前面没有 'l' 或 'L' 的 'd'、'u'、'x' 和 'X' 被假定为 "int" 类型。
					// 做出这一假定是为了使格式字符串的定义与格式化字符串的ANSI C规范兼容。
					// 建议在所有地方都使用基础类型，但仅在此处，与ANSI C兼容更为重要，并且可提供与尽可能多的CPU架构兼容的实现。
					// 这就是此处使用 "int" 类型的原因。
					if (BaseListMarker == NULL)
					{
						Value = VA_ARG(VaListMarker, int);
					}
					else
					{
						Value = BASE_ARG(BaseListMarker, int);
					}
				}
				else
				{
					if (BaseListMarker == NULL)
					{
						Value = VA_ARG(VaListMarker, INT64);
					}
					else
					{
						Value = BASE_ARG(BaseListMarker, INT64);
					}
				}

				if ((Flags & PREFIX_BLANK) != 0)
				{
					Prefix = ' ';
				}

				if ((Flags & PREFIX_SIGN) != 0)
				{
					Prefix = '+';
				}

				if ((Flags & COMMA_TYPE) != 0)
				{
					Comma = TRUE;
				}

				if ((Flags & RADIX_HEX) == 0)
				{
					Radix = 10;
					if (Comma)
					{
						Flags &= ~static_cast<UINTN>(PREFIX_ZERO);
						Precision = 1;
					}

					if (Value < 0 && (Flags & UNSIGNED_TYPE) == 0)
					{
						Flags |= PREFIX_SIGN;
						Prefix = '-';
						Value = -Value;
					}
					else if ((Flags & UNSIGNED_TYPE) != 0 && (Flags & LONG_TYPE) == 0)
					{
						// 前面没有 'l' 或 'L' 的 'd'、'u'、'x' 和 'X' 被假定为 "int" 类型。
						// 做出这一假定是为了使格式字符串的定义与格式化字符串的ANSI C规范兼容。
						// 建议在所有地方都使用基础类型，但仅在此处，与ANSI C兼容更为重要，并且
						// 可提供与尽可能多的CPU架构兼容的实现。
						// 这就是此处使用 "unsigned int" 类型的原因。
						Value = static_cast<unsigned int>(Value);
					}
				}
				else
				{
					Radix = 16;
					Comma = FALSE;
					if ((Flags & LONG_TYPE) == 0 && Value < 0)
					{
						// 前面没有 'l' 或 'L' 的 'd'、'u'、'x' 和 'X' 被假定为 "int" 类型。
						// 做出这一假定是为了使格式字符串的定义与格式化字符串的ANSI C规范兼容。
						// 建议在所有地方都使用基础类型，但仅在此处，与ANSI C兼容更为重要，并且可提供与尽可能多的CPU架构兼容的实现。
						// 这就是此处使用 "unsigned int" 类型的原因。
						Value = static_cast<unsigned int>(Value);
					}
				}

				// 将Value转换为逆序字符串。
				Count = BasePrintLibValueToString(ValueBuffer, Value, Radix) - ValueBuffer;
				if (Value == 0 && Precision == 0)
				{
					Count = 0;
				}

				ArgumentString = static_cast<CHAR8*>(ValueBuffer) + Count;

				Digits = Count % 3;
				if (Digits != 0)
				{
					Digits = 3 - Digits;
				}

				if (Comma && Count != 0)
				{
					Count += (Count - 1) / 3;
				}

				if (Prefix != 0) 
				{
					Count++;
					Precision++;
				}

				Flags |= ARGUMENT_REVERSED;
				ZeroPad = TRUE;
				if ((Flags & PREFIX_ZERO) != 0) 
				 {
					if ((Flags & LEFT_JUSTIFY) == 0)
					{
						if ((Flags & PAD_TO_WIDTH) != 0)
						{
							if ((Flags & PRECISION) == 0)
							{
								Precision = Width;
							}
						}
					}
				}

				break;

			case 's':
			case 'S':
				Flags |= ARGUMENT_UNICODE;
				[[fallthrough]];
			case 'a':
				if (BaseListMarker == NULL)
				{
					ArgumentString = VA_ARG(VaListMarker, CHAR8*);
				}
				else
				{
					ArgumentString = BASE_ARG(BaseListMarker, CHAR8*);
				}

				if (ArgumentString == NULL)
				{
					Flags &= ~static_cast<UINTN>(ARGUMENT_UNICODE);
					ArgumentString = "<null string>";
				}

				// 如果未指定，字符串的默认精度设为零。
				if ((Flags & PRECISION) == 0)
				{
					Precision = 0;
				}

				break;

			case 'c':
				if (BaseListMarker == NULL)
				{
					Character = VA_ARG(VaListMarker, UINTN) & 0xffff;
				}
				else {
					Character = BASE_ARG(BaseListMarker, UINTN) & 0xffff;
				}

				ArgumentString = reinterpret_cast<CHAR8*>(&Character);
				Flags |= ARGUMENT_UNICODE;
				break;

			case 'g':
				if (BaseListMarker == NULL)
				{
					TmpGuid = VA_ARG(VaListMarker, GUID*);
				}
				else
				{
					TmpGuid = BASE_ARG(BaseListMarker, GUID*);
				}

				if (TmpGuid == NULL)
				{
					ArgumentString = "<null guid>";
				}
				else
				{
					GuidData1 = ReadUnaligned32(&TmpGuid->Data1);
					GuidData2 = ReadUnaligned16(&TmpGuid->Data2);
					GuidData3 = ReadUnaligned16(&TmpGuid->Data3);
					BasePrintLibSPrint(
						ValueBuffer,
						MAXIMUM_VALUE_CHARACTERS,
						0,
						"%08x-%04x-%04x-%02x%02x-%02x%02x%02x%02x%02x%02x",
						GuidData1,
						GuidData2,
						GuidData3,
						TmpGuid->Data4[0],
						TmpGuid->Data4[1],
						TmpGuid->Data4[2],
						TmpGuid->Data4[3],
						TmpGuid->Data4[4],
						TmpGuid->Data4[5],
						TmpGuid->Data4[6],
						TmpGuid->Data4[7]
					);
					ArgumentString = ValueBuffer;
				}

				break;

			case 't':
				if (BaseListMarker == NULL)
				{
					TmpTime = VA_ARG(VaListMarker, TIME*);
				}
				else
				{
					TmpTime = BASE_ARG(BaseListMarker, TIME*);
				}

				if (TmpTime == NULL)
				{
					ArgumentString = "<null time>";
				}
				else
				{
					BasePrintLibSPrint(
						ValueBuffer,
						MAXIMUM_VALUE_CHARACTERS,
						0,
						"%02d/%02d/%04d  %02d:%02d",
						TmpTime->Month,
						TmpTime->Day,
						TmpTime->Year,
						TmpTime->Hour,
						TmpTime->Minute
					);
					ArgumentString = ValueBuffer;
				}

				break;

			case 'r':
				if (BaseListMarker == NULL)
				{
					Status = VA_ARG(VaListMarker, RETURN_STATUS);
				}
				else
				{
					Status = BASE_ARG(BaseListMarker, RETURN_STATUS);
				}

				ArgumentString = ValueBuffer;
				if (RETURN_ERROR(Status))
				{
					// 清除错误位。
					Index = Status & ~MAX_BIT;
					if (Index > 0 && Index <= ERROR_STATUS_NUMBER)
					{
						ArgumentString = mErrorString[Index - 1];
					}
				}
				else
				{
					Index = Status;
					if (Index <= WARNING_STATUS_NUMBER)
					{
						ArgumentString = mWarningString[Index];
					}
				}

				if (ArgumentString == ValueBuffer)
				{
					BasePrintLibSPrint(static_cast<CHAR8*>(ValueBuffer), MAXIMUM_VALUE_CHARACTERS, 0, "%08X", Status);
				}

				break;

			case '\r':
				Format += BytesPerFormatCharacter;
				FormatCharacter = ((*Format & 0xff) | (BytesPerFormatCharacter == 1 ? 0 : *(Format + 1) << 8)) & FormatMask;
				if (FormatCharacter == '\n') {
					// 将 '\r\n' 转换为 '\r\n'。
					ArgumentString = "\r\n";
				}
				else
				{
					// 将 '\r' 转换为 '\r'。
					ArgumentString = "\r";
					Format -= BytesPerFormatCharacter;
				}

				break;

			case '\n':
				// 将 '\n' 转换为 '\r\n'，将 '\n\r' 转换为 '\r\n'。
				ArgumentString = "\r\n";
				Format += BytesPerFormatCharacter;
				FormatCharacter = ((*Format & 0xff) | (BytesPerFormatCharacter == 1 ? 0 : *(Format + 1) << 8)) & FormatMask;
				if (FormatCharacter != '\r')
				{
					Format -= BytesPerFormatCharacter;
				}

				break;

			case '%':
			default:
				// 如果类型为 '%' 或未知，则将其打印到屏幕。
				ArgumentString = reinterpret_cast<CHAR8*>(&FormatCharacter);
				Flags |= ARGUMENT_UNICODE;
				break;
			}

			break;

		case '\r':
			Format += BytesPerFormatCharacter;
			FormatCharacter = ((*Format & 0xff) | ((BytesPerFormatCharacter == 1) ? 0 : *(Format + 1) << 8)) & FormatMask;
			if (FormatCharacter == '\n')
			{
				// 将 '\r\n' 转换为 '\r\n'。
				ArgumentString = "\r\n";
			}
			else
			{
				// 将 '\r' 转换为 '\r'。
				ArgumentString = "\r";
				Format -= BytesPerFormatCharacter;
			}

			break;

		case '\n':
			// 将 '\n' 转换为 '\r\n'，将 '\n\r' 转换为 '\r\n'。
			ArgumentString = "\r\n";
			Format += BytesPerFormatCharacter;
			FormatCharacter = ((*Format & 0xff) | (BytesPerFormatCharacter == 1 ? 0 : *(Format + 1) << 8)) & FormatMask;
			if (FormatCharacter != '\r')
			{
				Format -= BytesPerFormatCharacter;
			}

			break;

		default:
			ArgumentString = reinterpret_cast<CHAR8*>(&FormatCharacter);
			Flags |= ARGUMENT_UNICODE;
			break;
		}

		// 获取ArgumentString的属性。
		if ((Flags & ARGUMENT_UNICODE) != 0)
		{
			ArgumentMask = 0xffff;
			BytesPerArgumentCharacter = 2;
		}
		else
		{
			ArgumentMask = 0xff;
			BytesPerArgumentCharacter = 1;
		}

		if ((Flags & ARGUMENT_REVERSED) != 0)
		{
			BytesPerArgumentCharacter = -BytesPerArgumentCharacter;
		}
		else
		{
			// 计算ArgumentString中的字符数并存入Count。
			// ArgumentString要么以Null结尾，要么包含Precision个字符。
			for (Count = 0;
				(ArgumentString[Count * BytesPerArgumentCharacter] != '\0' || (BytesPerArgumentCharacter > 1 && ArgumentString[Count * BytesPerArgumentCharacter + 1] != '\0')) && (Count < Precision || (Flags & PRECISION) == 0);
				Count++
			)
			{
				ArgumentCharacter = ((ArgumentString[Count * BytesPerArgumentCharacter] & 0xff) | (ArgumentString[Count * BytesPerArgumentCharacter + 1] << 8)) & ArgumentMask;
				if (ArgumentCharacter == 0)
				{
					break;
				}
			}
		}

		if (Precision < Count)
		{
			Precision = Count;
		}

		// 在字符串之前填充。
		if ((Flags & (PAD_TO_WIDTH | LEFT_JUSTIFY)) == PAD_TO_WIDTH)
		{
			LengthToReturn += (Width - Precision) * BytesPerOutputCharacter;
			if ((Flags & COUNT_ONLY_NO_PRINT) == 0 && Buffer != NULL)
			{
				Buffer = BasePrintLibFillBuffer(Buffer, EndBuffer, Width - Precision, ' ', BytesPerOutputCharacter);
			}
		}

		if (ZeroPad)
		{
			if (Prefix != 0)
			{
				LengthToReturn += 1 * BytesPerOutputCharacter;
				if ((Flags & COUNT_ONLY_NO_PRINT) == 0 && Buffer != NULL)
				{
					Buffer = BasePrintLibFillBuffer(Buffer, EndBuffer, 1, Prefix, BytesPerOutputCharacter);
				}
			}

			LengthToReturn += (Precision - Count) * BytesPerOutputCharacter;
			if ((Flags & COUNT_ONLY_NO_PRINT) == 0 && Buffer != NULL)
			{
				Buffer = BasePrintLibFillBuffer(Buffer, EndBuffer, Precision - Count, '0', BytesPerOutputCharacter);
			}
		}
		else
		{
			LengthToReturn += ((Precision - Count) * BytesPerOutputCharacter);
			if ((Flags & COUNT_ONLY_NO_PRINT) == 0 && Buffer != NULL)
			{
				Buffer = BasePrintLibFillBuffer(Buffer, EndBuffer, Precision - Count, ' ', BytesPerOutputCharacter);
			}

			if (Prefix != 0)
			{
				LengthToReturn += (1 * BytesPerOutputCharacter);
				if ((Flags & COUNT_ONLY_NO_PRINT) == 0 && Buffer != NULL)
				{
					Buffer = BasePrintLibFillBuffer(Buffer, EndBuffer, 1, Prefix, BytesPerOutputCharacter);
				}
			}
		}

		// 如果存在Prefix字符，则输出它。
		Index = 0;
		if (Prefix != 0)
		{
			Index++;
		}

		// 将字符串复制到输出缓冲区，并执行所需的类型转换。
		while (Index < Count && (ArgumentString[0] != '\0' || (BytesPerArgumentCharacter > 1 && ArgumentString[1] != '\0')))
		{
			ArgumentCharacter = ((*ArgumentString & 0xff) | (static_cast<UINT8>(*(ArgumentString + 1)) << 8)) & ArgumentMask;

			// Latin-1范围之外的UCS-2字符无法直接转换为ASCII/Latin-1，简单地截断它们可能会无意间将NUL字节或其他控制字符或字段分隔符注入输出字符串。
			if (BytesPerOutputCharacter < 2 && ArgumentCharacter > MAX_UINT8)
			{
				ArgumentCharacter = static_cast<UINTN>(L'?');
			}

			LengthToReturn += 1 * BytesPerOutputCharacter;
			if ((Flags & COUNT_ONLY_NO_PRINT) == 0 && Buffer != NULL)
			{
				Buffer = BasePrintLibFillBuffer(Buffer, EndBuffer, 1, ArgumentCharacter, BytesPerOutputCharacter);
			}

			ArgumentString += BytesPerArgumentCharacter;
			Index++;
			if (Comma)
			 {
				Digits++;
				if (Digits == 3)
				{
					Digits = 0;
					Index++;
					if (Index < Count)
					{
						LengthToReturn += 1 * BytesPerOutputCharacter;
						if ((Flags & COUNT_ONLY_NO_PRINT) == 0 && Buffer != NULL)
						{
							Buffer = BasePrintLibFillBuffer(Buffer, EndBuffer, 1, ',', BytesPerOutputCharacter);
						}
					}
				}
			}
		}

		// 在字符串之后填充。
		if ((Flags & (PAD_TO_WIDTH | LEFT_JUSTIFY)) == (PAD_TO_WIDTH | LEFT_JUSTIFY))
		{
			LengthToReturn += (Width - Precision) * BytesPerOutputCharacter;
			if ((Flags & COUNT_ONLY_NO_PRINT) == 0 && Buffer != NULL)
			{
				Buffer = BasePrintLibFillBuffer(Buffer, EndBuffer, Width - Precision, ' ', BytesPerOutputCharacter);
			}
		}

		// 从格式字符串中获取下一个字符。
		Format += BytesPerFormatCharacter;

		// 从格式字符串中获取下一个字符。
		FormatCharacter = ((*Format & 0xff) | (BytesPerFormatCharacter == 1 ? 0 : *(Format + 1) << 8)) & FormatMask;
	}

	if ((Flags & COUNT_ONLY_NO_PRINT) != 0)
	{
		return (LengthToReturn / BytesPerOutputCharacter);
	}

	ASSERT(Buffer != NULL);
	// 为Unicode或ASCII字符串添加Null终止符。
	BasePrintLibFillBuffer(Buffer, EndBuffer + BytesPerOutputCharacter, 1, 0, BytesPerOutputCharacter);

	return (Buffer - OriginalBuffer) / BytesPerOutputCharacter;
}
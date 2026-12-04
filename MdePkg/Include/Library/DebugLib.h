/**
 * @file Include/Library/DebugLib.h
 * @author LinhengXilan
 * @version 0.0.0.2
 * @date 2026-12-5
 *
 * @brief 提供向调试输出设备打印调试信息和断言信息的服务。\n
 *        Debug库通过宏和代码的组合支持调试打印和断言。\n
 *        Debug库可以开启和关闭，从而使调试代码不会增加映像的大小。
 *
 * @note 注意，引入了一个名为MDEPKG_NDEBUG的保留宏，其目的是在编译器优化被禁用时减小体积。\n
 *       如果定义了MDEPKG_NDEBUG，则由它包裹的调试和断言相关宏均为NULL实现。\n
 *       定义MDEPKG_NDEBUG后所使用的宏实现，依赖于这样一个事实：直接不可达的代码会被裁剪掉，即使在编译器优化被禁用的情况下也是如此（这一点已被受支持编译器上的生成代码大小测试所证实）。\n
 *       在直接不可达的代码中消耗其参数，这种实现方式的优势在于：编译器能够理解这一点，因此当MDEPKG_NDEBUG被定义时，对于那些原本会因宏定义完全为空而变成未使用的变量，编译器不会再发出警告。
 *
 * @copyright Copyright (c) 2006 - 2020, Intel Corporation. All rights reserved.<BR>
 *            Copyright (c) 2026 LinhengXilan.
 *            SPDX-License-Identifier: BSD-2-Clause-Patent
 */

#ifndef __LIBRARY_DEBUGLIB_H__ 
#define __LIBRARY_DEBUGLIB_H__

/**
 * @brief 声明PcdDebugPrintErrorLevel和DebugPrint()的ErrorLevel参数所用的位。
 */
CONSTEXPR UINT32 DEBUG_INIT          = 0x00000001;  ///< 初始化
CONSTEXPR UINT32 DEBUG_WARN          = 0x00000002;  ///< 警告
CONSTEXPR UINT32 DEBUG_LOAD          = 0x00000004;  ///< 加载事件
CONSTEXPR UINT32 DEBUG_FS            = 0x00000008;  ///< EFI文件系统
CONSTEXPR UINT32 DEBUG_POOL          = 0x00000010;  ///< 分配与释放（池）
CONSTEXPR UINT32 DEBUG_PAGE          = 0x00000020;  ///< 分配与释放（页）
CONSTEXPR UINT32 DEBUG_INFO          = 0x00000040;  ///< 信息性调试消息
CONSTEXPR UINT32 DEBUG_DISPATCH      = 0x00000080;  ///< PEI/DXE/SMM调度器
CONSTEXPR UINT32 DEBUG_VARIABLE      = 0x00000100;  ///< 变量
CONSTEXPR UINT32 DEBUG_BM            = 0x00000400;  ///< 启动管理器
CONSTEXPR UINT32 DEBUG_BLKIO         = 0x00001000;  ///< BlkIo驱动
CONSTEXPR UINT32 DEBUG_NET           = 0x00004000;  ///< 网络I/O驱动
CONSTEXPR UINT32 DEBUG_UNDI          = 0x00010000;  ///< UNDI驱动
CONSTEXPR UINT32 DEBUG_LOADFILE      = 0x00020000;  ///< LoadFile
CONSTEXPR UINT32 DEBUG_EVENT         = 0x00080000;  ///< 事件消息
CONSTEXPR UINT32 DEBUG_GCD           = 0x00100000;  ///< 全局一致性数据库变更
CONSTEXPR UINT32 DEBUG_CACHE         = 0x00200000;  ///< 内存区间可缓存性变更
CONSTEXPR UINT32 DEBUG_VERBOSE       = 0x00400000;  ///< 可能显著影响启动性能的详细调试消息
CONSTEXPR UINT32 DEBUG_MANAGEABILITY = 0x00800000;  ///< 与Redfish、IPMI、MCTP等模块相关的详细调试和负载可管理性消息
CONSTEXPR UINT32 DEBUG_SECURITY      = 0x01000000;  ///< 与安全和安全硬件相关的消息，如TPM
CONSTEXPR UINT32 DEBUG_PAGING        = 0x02000000;  ///< 页表更新（内存加密、页属性等）
CONSTEXPR UINT32 DEBUG_ERROR         = 0x80000000;  ///< 错误

/**
 * @brief 调试消息掩码位的别名。
 */
CONSTEXPR UINT32 EFI_D_INIT     = DEBUG_INIT;
CONSTEXPR UINT32 EFI_D_WARN     = DEBUG_WARN;
CONSTEXPR UINT32 EFI_D_LOAD     = DEBUG_LOAD;
CONSTEXPR UINT32 EFI_D_FS       = DEBUG_FS;
CONSTEXPR UINT32 EFI_D_POOL     = DEBUG_POOL;
CONSTEXPR UINT32 EFI_D_PAGE     = DEBUG_PAGE;
CONSTEXPR UINT32 EFI_D_INFO     = DEBUG_INFO;
CONSTEXPR UINT32 EFI_D_DISPATCH = DEBUG_DISPATCH;
CONSTEXPR UINT32 EFI_D_VARIABLE = DEBUG_VARIABLE;
CONSTEXPR UINT32 EFI_D_BM       = DEBUG_BM;
CONSTEXPR UINT32 EFI_D_BLKIO    = DEBUG_BLKIO;
CONSTEXPR UINT32 EFI_D_NET      = DEBUG_NET;
CONSTEXPR UINT32 EFI_D_UNDI     = DEBUG_UNDI;
CONSTEXPR UINT32 EFI_D_LOADFILE = DEBUG_LOADFILE;
CONSTEXPR UINT32 EFI_D_EVENT    = DEBUG_EVENT;
CONSTEXPR UINT32 EFI_D_VERBOSE  = DEBUG_VERBOSE;
CONSTEXPR UINT32 EFI_D_ERROR    = DEBUG_ERROR;

/**
 * @brief 如果指定的错误级别已启用，则将调试消息打印到调试输出设备。
 *
 * @note 如果ErrorLevel中的任意一位在DebugPrintErrorLevelLib函数GetDebugPrintErrorLevel()中同样置位，则将Format指定的消息及相关的可变参数列表打印到调试输出设备。\n
 *       如果Format为NULL，则触发ASSERT()。
 *
 * @param [in] ErrorLevel 调试消息的错误级别。
 * @param [in] Format     要打印的调试消息的格式字符串。
 * @param [in] ...        可变参数列表，其内容根据Format指定的格式字符串进行访问。
 */
VOID EFIAPI DebugPrint(IN UINTN ErrorLevel, IN CONST CHAR8* Format, ...);

/**
 * @brief 源文件行号。\n
 *        默认使用编译器提供的__LINE__宏值。\n
 *        __LINE__的映射关系可通过预定义DEBUG_LINE_NUMBER来覆盖。\n
 *        当需要在源代码格式发生变化（可能增加或删除源文件中的行）时比较不同构建，将DEBUG_LINE_NUMBER定义为固定值会很有用。
 */
#ifdef DEBUG_LINE_NUMBER
#else
#define DEBUG_LINE_NUMBER  __LINE__
#endif

/**
 * @brief 将布尔表达式转换为以Null结尾的ASCII字符串的宏。\n
 *        默认使用C预处理器字符串化运算符'#'在C表达式两侧添加引号。\n
 *        如果定义了DEBUG_EXPRESSION_STRING_VALUE，则C表达式被转换为该固定字符串值。\n
 *        当需要在源代码格式发生变化（可能改变布尔表达式中的空格或括号）时比较不同构建，将DEBUG_EXPRESSION_STRING_VALUE定义为固定值会很有用。
 *
 * @param [in] Expression 布尔表达式。
 */
#ifdef DEBUG_EXPRESSION_STRING_VALUE
#define DEBUG_EXPRESSION_STRING(Expression)  DEBUG_EXPRESSION_STRING_VALUE
#else
#define DEBUG_EXPRESSION_STRING(Expression)  #Expression
#endif

/**
 * @brief 打印包含文件名、行号和描述的断言消息。\n
 *        随后可能会触发断点或进入死循环。\n
 *        以“ASSERT <FileName>(<LineNumber>): <Description>\n”的形式向调试输出设备打印消息。\n
 *        如果PcdDebugPropertyMask的DEBUG_PROPERTY_ASSERT_BREAKPOINT_ENABLED位已置位，则调用CpuBreakpoint()。\n
 *        否则，如果PcdDebugPropertyMask的DEBUG_PROPERTY_ASSERT_DEADLOOP_ENABLED位已置位，则调用CpuDeadLoop()。\n
 *        如果这两个位都未置位，则本函数在把消息打印到调试输出设备后立即返回。\n
 *        DebugAssert()必须主动防止递归。\n
 *        如果在处理另一个DebugAssert()的过程中调用DebugAssert()，则DebugAssert()必须立即返回。\n
 *        如果FileName为NULL，则打印一个值为“(NULL) Filename”的<FileName>字符串。\n
 *        如果Description为NULL，则打印一个值为“(NULL) Description”的<Description>字符串。
 *
 * @param [in] FileName    指向产生断言条件的源文件名的指针。
 * @param [in] LineNumber  产生断言条件的源文件中的行号。
 * @param [in] Description 指向断言条件描述的指针。
 */
VOID EFIAPI DebugAssert(IN CONST CHAR8* FileName, IN UINTN LineNumber, IN CONST CHAR8* Description);

/**
 * @brief 如果ASSERT()宏已启用，则返回TRUE。\n
 *        如果PcdDebugPropertyMask的DEBUG_PROPERTY_DEBUG_ASSERT_ENABLED位已置位，则本函数返回TRUE。\n
 *        否则返回FALSE。
 *
 * @retval TRUE  PcdDebugPropertyMask的DEBUG_PROPERTY_DEBUG_ASSERT_ENABLED位已置位。
 * @retval FALSE PcdDebugPropertyMask的DEBUG_PROPERTY_DEBUG_ASSERT_ENABLED位已清零。
 */
BOOLEAN EFIAPI DebugAssertEnabled();

/**
 * @brief 如果DEBUG()宏已启用，则返回TRUE。\n
 *        如果PcdDebugPropertyMask的DEBUG_PROPERTY_DEBUG_PRINT_ENABLED位已置位，则本函数返回TRUE。\n
 *        否则返回FALSE。
 *
 * @retval TRUE  PcdDebugPropertyMask的DEBUG_PROPERTY_DEBUG_PRINT_ENABLED位已置位。
 * @retval FALSE PcdDebugPropertyMask的DEBUG_PROPERTY_DEBUG_PRINT_ENABLED位已清零。
 */
BOOLEAN EFIAPI DebugPrintEnabled();

/**
 * @brief 如果ErrorLevel和PcdFixedDebugPrintErrorLevel中有任意一位同时置位，则返回TRUE。\n
 *        本函数比较ErrorLevel和PcdFixedDebugPrintErrorLevel的位掩码。
 *
 * @retval TRUE  当前ErrorLevel受支持。
 * @retval FALSE 当前ErrorLevel不受支持。
 */
BOOLEAN EFIAPI DebugPrintLevelEnabled(IN CONST UINTN ErrorLevel);

#define _ASSERT(Expression) DebugAssert(__FILE__, DEBUG_LINE_NUMBER, DEBUG_EXPRESSION_STRING (Expression))

/**
 * @brief 在表达式求值为FALSE时调用DebugAssert()的宏。\n
 *        如果未定义MDEPKG_NDEBUG且PcdDebugPropertyMask的DEBUG_PROPERTY_DEBUG_ASSERT_ENABLED位已置位，则本宏对Expression指定的布尔表达式求值。\n
 *        如果Expression求值为FALSE，则调用DebugAssert()，并传入源文件名、源行号和Expression。
 *
 * @param [in] Expression 布尔表达式。
 */
#if !defined (MDEPKG_NDEBUG)
#define ASSERT(Expression)				\
    do									\
	{									\
		if (DebugAssertEnabled())		\
		{								\
			if (!(Expression))			\
			{							\
				_ASSERT(Expression);	\
				ANALYZER_UNREACHABLE();	\
			}							\
		}								\
    } while (FALSE)
#else
#define ASSERT(Expression)		\
	do							\
	{							\
		if (FALSE)				\
		{						\
			(VOID)(Expression);	\
		}						\
    } while (FALSE)
#endif

/**
 * @brief 调用DebugPrint()的内部工作宏。\n
 *        本宏调用DebugPrint()，并传入调试错误级别、格式字符串和可变参数列表。\n
 *        EBC编译器、Microsoft Visual Studio .NET 2003以及Microsoft Windows Server 2003 Driver Development Kit（Microsoft WINSDK）3790.1830版均不支持__VA_ARGS__。
 *
 * @param [in] Expression 包含错误级别、格式字符串以及基于该格式字符串的可变参数列表的表达式。
 */

#define _DEBUG_PRINT(PrintLevel, ...)				\
    do												\
	{												\
		if (DebugPrintLevelEnabled(PrintLevel))		\
		{											\
			DebugPrint(PrintLevel, ##__VA_ARGS__);	\
		}											\
    } while (FALSE)
#define _DEBUGLIB_DEBUG(Expression)  _DEBUG_PRINT Expression

/**
 * @brief 调用DebugPrint()的宏。\n
 *        如果未定义MDEPKG_NDEBUG且PcdDebugPropertyMask的DEBUG_PROPERTY_DEBUG_PRINT_ENABLED位已置位，则本宏将Expression传递给DebugPrint()。
 *
 * @param [in] Expression 包含错误级别、格式字符串以及基于该格式字符串的可变参数列表的表达式。
 */
#if !defined (MDEPKG_NDEBUG)
#define DEBUG(Expression)					\
    do										\
	{										\
		if (DebugPrintEnabled())			\
		{									\
			_DEBUGLIB_DEBUG(Expression);	\
		}									\
    } while (FALSE)
#else
#define DEBUG(Expression)					\
    do										\
    {										\
		if (FALSE)							\
		{									\
			_DEBUGLIB_DEBUG(Expression);	\
		}									\
    } while (FALSE)
#endif

/**
 * @brief 在EFI_STATUS求值为错误码时调用DebugAssert()的宏。
 *
 * @note 如果未定义MDEPKG_NDEBUG且PcdDebugPropertyMask的DEBUG_PROPERTY_DEBUG_ASSERT_ENABLED位已置位，则本宏对StatusParameter指定的EFI_STATUS值求值。\n
 *       如果StatusParameter是错误码，则调用DebugAssert()，并传入源文件名、源行号和StatusParameter。
 *
 * @param [in] StatusParameter 要求值的EFI_STATUS值。
 */
#if !defined (MDEPKG_NDEBUG)
#define ASSERT_EFI_ERROR(StatusParameter)														\
    do																							\
	{																							\
		if (DebugAssertEnabled())																\
		{																						\
			if (EFI_ERROR(StatusParameter))													\
			{																					\
				DEBUG((DEBUG_ERROR, "\nASSERT_EFI_ERROR (Status = %r)\n", StatusParameter));	\
				_ASSERT(!EFI_ERROR(StatusParameter));											\
			}																					\
		}																						\
    } while (FALSE)
#else
#define ASSERT_EFI_ERROR(StatusParameter)	\
    do										\
    {										\
		if (FALSE)							\
    	{									\
			(VOID)(StatusParameter);		\
		}									\
    } while (FALSE)
#endif

#endif
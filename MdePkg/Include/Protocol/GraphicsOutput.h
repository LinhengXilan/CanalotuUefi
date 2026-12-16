/**
 * @file Include/Protocol/GraphicsOutput.h
 * @author LinhengXilan
 * @version 0.0.0.9
 * @date 2026-12-16
 *
 * @brief Graphics Output Protocol from the UEFI 2.0 specification.
 *        Abstraction of a very simple graphics device.
 *
 * @copyright Copyright (c) 2006 - 2018, Intel Corporation. All rights reserved.<BR>
 *            Copyright (c) 2026 LinhengXilan.
 *            SPDX-License-Identifier: BSD-2-Clause-Patent
 */

#ifndef __PROTOCOL_GRAPHICSOUTPUT_H__
#define __PROTOCOL_GRAPHICSOUTPUT_H__

#include <Uefi/UefiBaseType.h>

constexpr EFI_GUID EFI_GRAPHICS_OUTPUT_PROTOCOL_GUID = { 0x9042a9de, 0x23dc, 0x4a38, {0x96, 0xfb, 0x7a, 0xde, 0xd0, 0x80, 0x51, 0x6a } };

struct EFI_GRAPHICS_OUTPUT_PROTOCOL;

enum EFI_GRAPHICS_PIXEL_FORMAT
{
	PixelRedGreenBlueReserved8BitPerColor, ///< A pixel is 32-bits and byte zero represents red, byte one represents green, byte two represents blue, and byte three is reserved. \n
	                                       ///< This is the definition for the physical frame buffer.\n
	                                       ///< The byte values for the red, green, and blue components represent the color intensity.\n
	                                       ///< This color intensity value range from a minimum intensity of 0 to maximum intensity of 255.
	PixelBlueGreenRedReserved8BitPerColor, ///< A pixel is 32-bits and byte zero represents blue, byte one represents green,\n
	                                       ///< byte two represents red, and byte three is reserved. \n
	                                       ///< This is the definition for the physical frame buffer.\n
	                                       ///< The byte values for the red, green, and blue components represent the color intensity.\n
	                                       ///< This color intensity value range from a minimum intensity of 0 to maximum intensity of 255.
	PixelBitMask, ///< The Pixel definition of the physical frame buffer.
	PixelBltOnly, ///< This mode does not support a physical frame buffer.
	PixelFormatMax ///< Valid EFI_GRAPHICS_PIXEL_FORMAT enum values are less than this value.
};

struct EFI_PIXEL_BITMASK
{
	UINT32 RedMask;
	UINT32 GreenMask;
	UINT32 BlueMask;
	UINT32 ReservedMask;
};

struct EFI_GRAPHICS_OUTPUT_MODE_INFORMATION
{
	UINT32 Version; ///< The version of this data structure.\n
					///< A value of zero represents the EFI_GRAPHICS_OUTPUT_MODE_INFORMATION structure as defined in this specification.
	UINT32 HorizontalResolution; ///< The size of video screen in pixels in the X dimension.
	UINT32 VerticalResolution; ///< The size of video screen in pixels in the Y dimension.
	EFI_GRAPHICS_PIXEL_FORMAT PixelFormat; ///< Enumeration that defines the physical format of the pixel.\n
										   ///< A value of PixelBltOnly implies that a linear frame buffer is not available for this mode.
	EFI_PIXEL_BITMASK PixelInformation; ///< This bit-mask is only valid if PixelFormat is set to PixelPixelBitMask.\n
										///<0 A bit being set defines what bits are used for what purpose such as Red, Green, Blue, or Reserved.
	UINT32 PixelsPerScanLine; ///< Defines the number of pixel elements per video memory line.
};

/**
 * @brief Returns information for an available graphics mode that the graphics device and the set of active video output devices supports.
 *
 * @param [in]  This       The EFI_GRAPHICS_OUTPUT_PROTOCOL instance.
 * @param [in]  ModeNumber The mode number to return information on.
 * @param [out] SizeOfInfo A pointer to the size, in bytes, of the Info buffer.
 * @param [out] Info       A pointer to callee allocated buffer that returns information about ModeNumber.
 *
 * @retval EFI_SUCCESS           Valid mode information was returned.
 * @retval EFI_DEVICE_ERROR      A hardware error occurred trying to retrieve the video mode.
 * @retval EFI_INVALID_PARAMETER ModeNumber is not valid.
 */
using EFI_GRAPHICS_OUTPUT_PROTOCOL_QUERY_MODE = EFI_STATUS(EFIAPI*)(IN EFI_GRAPHICS_OUTPUT_PROTOCOL* This, IN UINT32 ModeNumber, OUT UINTN* SizeOfInfo, OUT EFI_GRAPHICS_OUTPUT_MODE_INFORMATION** Info);

/**
 * @brief Set the video device into the specified mode and clears the visible portions of the output display to black.
 *
 * @param [in] This       The EFI_GRAPHICS_OUTPUT_PROTOCOL instance.
 * @param [in] ModeNumber Abstraction that defines the current video mode.
 *
 * @retval EFI_SUCCESS      The graphics mode specified by ModeNumber was selected.
 * @retval EFI_DEVICE_ERROR The device had an error and could not complete the request.
 * @retval EFI_UNSUPPORTED  ModeNumber is not supported by this device.
 *
 */
using EFI_GRAPHICS_OUTPUT_PROTOCOL_SET_MODE = EFI_STATUS(EFIAPI*)(IN EFI_GRAPHICS_OUTPUT_PROTOCOL* This, IN UINT32 ModeNumber);

struct EFI_GRAPHICS_OUTPUT_BLT_PIXEL
{
	UINT8 Blue;
	UINT8 Green;
	UINT8 Red;
	UINT8 Reserved;
};

union EFI_GRAPHICS_OUTPUT_BLT_PIXEL_UNION
{
	EFI_GRAPHICS_OUTPUT_BLT_PIXEL Pixel;
	UINT32 Raw;
};

/**
 * @brief actions for BltOperations
 */
enum EFI_GRAPHICS_OUTPUT_BLT_OPERATION
{
	EfiBltVideoFill, ///< Write data from the BltBuffer pixel (0, 0) directly to every pixel of the video display rectangle (DestinationX, DestinationY) (DestinationX + Width, DestinationY + Height).\n
	                 ///< Only one pixel will be used from the BltBuffer.\n
	                 ///< Delta is NOT used.
	EfiBltVideoToBltBuffer, ///< Read data from the video display rectangle (SourceX, SourceY) (SourceX + Width, SourceY + Height) and place it in the BltBuffer rectangle (DestinationX, DestinationY ) (DestinationX + Width, DestinationY + Height).\n
	                        ///< If DestinationX or DestinationY is not zero then Delta must be set to the length in bytes of a row in the BltBuffer.
	EfiBltBufferToVideo, ///< Write data from the BltBuffer rectangle (SourceX, SourceY) (SourceX + Width, SourceY + Height) directly to the video display rectangle (DestinationX, DestinationY) (DestinationX + Width, DestinationY + Height).\n
	                     ///< If SourceX or SourceY is not zero then Delta must be set to the length in bytes of a row in the BltBuffer.
	EfiBltVideoToVideo, ///< Copy from the video display rectangle (SourceX, SourceY) (SourceX + Width, SourceY + Height) to the video display rectangle (DestinationX, DestinationY) (DestinationX + Width, DestinationY + Height).\n
	                    ///< The BltBuffer and Delta are not used in this mode.
	EfiGraphicsOutputBltOperationMax
};

/**
 * @brief Blt a rectangle of pixels on the graphics screen. Blt stands for BLock Transfer.
 *
 * @param [in]           This         Protocol instance pointer.
 * @param [in, optional] BltBuffer    The data to transfer to the graphics screen.\n
 *					                  Size is at least Width*Height*sizeof(EFI_GRAPHICS_OUTPUT_BLT_PIXEL).
 * @param [in]           BltOperation The operation to perform when copying BltBuffer on to the graphics screen.
 * @param [in]           SourceX      The X coordinate of source for the BltOperation.
 * @param [in]           SourceY      The Y coordinate of source for the BltOperation.
 * @param [in]           DestinationX The X coordinate of destination for the BltOperation.
 * @param [in]           DestinationY The Y coordinate of destination for the BltOperation.
 * @param [in]           Width        The width of a rectangle in the blt rectangle in pixels.
 * @param [in]           Height       The height of a rectangle in the blt rectangle in pixels.
 * @param [in, optional] Delta        Not used for EfiBltVideoFill or the EfiBltVideoToVideo operation.\n
 *					                  If a Delta of zero is used, the entire BltBuffer is being operated on.\n
 *					                  If a subrectangle of the BltBuffer is being used then Delta represents the number of bytes in a row of the BltBuffer.
 *
 * @retval EFI_SUCCESS           BltBuffer was drawn to the graphics screen.
 * @retval EFI_INVALID_PARAMETER BltOperation is not valid.
 * @retval EFI_DEVICE_ERROR      The device had an error and could not complete the request.
 */
using EFI_GRAPHICS_OUTPUT_PROTOCOL_BLT = EFI_STATUS(EFIAPI*)(IN EFI_GRAPHICS_OUTPUT_PROTOCOL* This, IN EFI_GRAPHICS_OUTPUT_BLT_PIXEL* BltBuffer OPTIONAL, IN EFI_GRAPHICS_OUTPUT_BLT_OPERATION BltOperation, IN UINTN SourceX, IN UINTN SourceY, IN UINTN DestinationX, IN UINTN DestinationY, IN UINTN Width, IN UINTN Height, IN UINTN Delta OPTIONAL);

struct EFI_GRAPHICS_OUTPUT_PROTOCOL_MODE
{
	UINT32 MaxMode; ///< The number of modes supported by QueryMode() and SetMode().
	UINT32 Mode; ///< Current Mode of the graphics device. Valid mode numbers are 0 to MaxMode -1.
	EFI_GRAPHICS_OUTPUT_MODE_INFORMATION* Info; ///< Pointer to read-only EFI_GRAPHICS_OUTPUT_MODE_INFORMATION data.
	UINTN SizeOfInfo; ///< Size of Info structure in bytes.
	EFI_PHYSICAL_ADDRESS FrameBufferBase; ///< Base address of graphics linear frame buffer.\n
	                                      ///< Offset zero in FrameBufferBase represents the upper left pixel of the display.
	UINTN FrameBufferSize; ///< Amount of frame buffer needed to support the active mode as defined by PixelsPerScanLine xVerticalResolution x PixelElementSize.
};

struct EFI_GRAPHICS_OUTPUT_PROTOCOL
{
	EFI_GRAPHICS_OUTPUT_PROTOCOL_QUERY_MODE QueryMode;
	EFI_GRAPHICS_OUTPUT_PROTOCOL_SET_MODE SetMode;
	EFI_GRAPHICS_OUTPUT_PROTOCOL_BLT Blt;
	EFI_GRAPHICS_OUTPUT_PROTOCOL_MODE* Mode; ///< Pointer to EFI_GRAPHICS_OUTPUT_PROTOCOL_MODE data.
};

inline EFI_GUID gEfiGraphicsOutputProtocolGuid = EFI_GRAPHICS_OUTPUT_PROTOCOL_GUID;

#endif
/*
* MIT License
*
* Copyright (c) Ryujinx Team and Contributors
*
* Permission is hereby granted, free of charge, to any person obtaining a copy of this software and associated documentation files (the "Software"), to deal in the Software without restriction, including without limitation the rights to use, copy, modify, merge, publish, distribute, sublicense, and/or sell copies of the Software, and to permit persons to whom the Software is furnished to do so, subject to the following conditions:
*
* The above copyright notice and this permission notice shall be included in all copies or substantial portions of the Software.
*
* THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY, FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM, OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE SOFTWARE.
*/

// Portions of this software are derived from Ryujinx.

#include "TextureConversion.h"

#include "Helpers.h"

constexpr uint32 GobStride = 64;
constexpr uint32 GobHeight = 8;
constexpr uint32 GobSize = GobStride * GobHeight;

class BlockLinearLayout
{
public:
	BlockLinearLayout(uint32 InWidth, uint32 InHeight, uint32 InGobBlocksInY, uint32 InGobBlocksInZ, uint32 InBytesPerPixel)
	{
		BytesPerPixel = InBytesPerPixel;
		BytesPerPixelShift = mm::Bit::Ctz(InBytesPerPixel);
		BlockHeightMask = InGobBlocksInY - 1;
		BlockDepthMask = InGobBlocksInZ - 1;
		BlockHeightShift = mm::Bit::Ctz(InGobBlocksInY);
		BlockDepthShift = mm::Bit::Ctz(InGobBlocksInZ);
		WidthShift = mm::Bit::Ctz(GobSize * InGobBlocksInY * InGobBlocksInZ);

		uint32 WidthInGobs = mm::Math::DivRoundUp(InWidth * BytesPerPixel, GobStride);

		RobSize = GobSize * InGobBlocksInY * InGobBlocksInZ * WidthInGobs;
		SliceSize = mm::Math::DivRoundUp(InHeight, InGobBlocksInY * GobHeight) * RobSize;
	}

	MM_FORCEINLINE void SetY(uint32 InY)
	{
		uint32 HeightGobs = InY / GobHeight;
		uint32 Offset = (HeightGobs >> BlockHeightShift) * RobSize;

		Offset += (HeightGobs & BlockHeightMask) * GobSize;
		Offset += ((InY & 0x7) >> 1) << 6;
		Offset += ((InY & 0x1) >> 0) << 4;

		YPart = Offset;
		YZPart = Offset + ZPart;
	}

	MM_FORCEINLINE void SetZ(uint32 InZ)
	{
		uint32 Offset = (InZ >> BlockDepthShift) * SliceSize;

		Offset += ((InZ & BlockDepthMask) * GobSize) << BlockHeightShift;

		ZPart = Offset;
		YZPart = Offset + YPart;
	}

	MM_FORCEINLINE uint32 GetOffsetWithLineOffset16(uint32 InX)
	{
		uint32 Offset = (InX / GobStride) << WidthShift;

		Offset += ((InX & 0x3F) >> 5) << 8;
		Offset += ((InX & 0x1F) >> 4) << 5;

		return Offset + YZPart;
	}

	MM_FORCEINLINE uint32 GetOffsetWithLineOffset64(uint32 InX)
	{
		uint32 Offset = (InX / GobStride) << WidthShift;

		return Offset + YZPart;
	}

	MM_FORCEINLINE uint32 GetOffset(uint32 InX)
	{
		InX <<= BytesPerPixelShift;

		uint32 Offset = (InX / GobStride) << WidthShift;

		Offset += ((InX & 0x3F) >> 5) << 8;
		Offset += ((InX & 0x1F) >> 4) << 5;
		Offset += (InX & 0xF);

		return Offset + YZPart;
	}

private:
	uint32 BytesPerPixel;
	uint32 BlockHeightMask;
	uint32 BlockDepthMask;
	uint32 BlockHeightShift;
	uint32 BlockDepthShift;
	uint32 BytesPerPixelShift;
	uint32 WidthShift;
	uint32 RobSize;
	uint32 SliceSize;
	uint32 YPart;
	uint32 YZPart;
	uint32 ZPart;
};

static uint32 AlignLayerSize(uint32 InSize, uint32 InHeight, uint32 InDepth, uint32 InBlockHeight, uint32 InGobBlocksInY, uint32 InGobBlocksInZ)
{
	InHeight = mm::Math::DivRoundUp(InHeight, InBlockHeight);

	while (InHeight <= (InGobBlocksInY >> 1) * GobHeight and InGobBlocksInY != 1)
	{
		InGobBlocksInY >>= 1;
	}

	while (InDepth <= (InGobBlocksInZ >> 1) and InGobBlocksInZ != 1)
	{
		InGobBlocksInZ >>= 1;
	}

	uint32 BlockOfGobsSize = InGobBlocksInY * InGobBlocksInZ * GobSize;
	uint32 SizeInBlockOfGobs = InSize / BlockOfGobsSize;

	if (InSize != SizeInBlockOfGobs * BlockOfGobsSize)
	{
		InSize = (SizeInBlockOfGobs + 1) * BlockOfGobsSize;
	}

	return InSize;
}

static void GetBlockLinearInfo(uint32& OutLayerSize, uint32* OutLevelOffsets, uint32 InWidth, uint32 InHeight, uint32 InDepth, uint32 InLevelCount, uint32 InLayerCount, uint32 InBlockWidth, uint32 InBlockHeight, uint32 InBytesPerPixel, uint32 InGobBlocksInY, uint32 InGobBlocksInZ)
{
	uint32 LayerSize = 0;
	uint32 LevelGobBlocksInY = InGobBlocksInY;
	uint32 LevelGobBlocksInZ = InGobBlocksInZ;

	for (uint32 i = 0; i < InLevelCount; ++i)
	{
		uint32 LevelWidth = mm::Math::Max(1U, InWidth >> i);
		uint32 LevelHeight = mm::Math::Max(1U, InHeight >> i);
		uint32 LevelDepth = mm::Math::Max(1U, InDepth >> i);

		LevelWidth = mm::Math::DivRoundUp(LevelWidth, InBlockWidth);
		LevelHeight = mm::Math::DivRoundUp(LevelHeight, InBlockHeight);

		while (LevelHeight <= (LevelGobBlocksInY >> 1) * GobHeight and LevelGobBlocksInY != 1)
		{
			LevelGobBlocksInY >>= 1;
		}

		while (LevelDepth <= (LevelGobBlocksInZ >> 1) and LevelGobBlocksInZ != 1)
		{
			LevelGobBlocksInZ >>= 1;
		}

		uint32 WidthInGobs = mm::Math::DivRoundUp(LevelWidth * InBytesPerPixel, GobStride);
		uint32 TotalBlocksOfGobsInZ = mm::Math::DivRoundUp(LevelDepth, LevelGobBlocksInZ);
		uint32 TotalBlocksOfGobsInY = mm::Math::DivRoundUp(mm::Math::DivRoundUp(LevelHeight, GobHeight), LevelGobBlocksInY);
		uint32 RobSize = WidthInGobs * LevelGobBlocksInY * LevelGobBlocksInZ * GobSize;

		OutLevelOffsets[i] = LayerSize;
		LayerSize += TotalBlocksOfGobsInZ * TotalBlocksOfGobsInY * RobSize;
	}

	if (InLayerCount > 1)
	{
		LayerSize = AlignLayerSize(LayerSize, InHeight, InDepth, InBlockHeight, InGobBlocksInY, InGobBlocksInZ);
	}

	OutLayerSize = LayerSize;
}

static void ConvertBlockLinearToLinear(void* InDstBuffer, const void* InSrcBuffer, uint32 InWidth, uint32 InHeight, uint32 InDepth, uint32 InLevelCount, uint32 InLayerCount, uint32 InBlockWidth, uint32 InBlockHeight, uint32 InBytesPerPixel, uint32 InGobBlocksInY, uint32 InGobBlocksInZ)
{
	uint32 LayerSize;
	uint32 LevelOffsets[16];

	GetBlockLinearInfo(LayerSize, LevelOffsets, InWidth, InHeight, InDepth, InLevelCount, InLayerCount, InBlockWidth, InBlockHeight, InBytesPerPixel, InGobBlocksInY, InGobBlocksInZ);

	uint32 DstLevelOffset = 0;
	uint32 LevelGobBlocksInY = InGobBlocksInY;
	uint32 LevelGobBlocksInZ = InGobBlocksInZ;
	uint32 GobsWidth = (GobStride / InBytesPerPixel);
	uint32 GobsHeight = InGobBlocksInY * GobHeight;

	for (uint32 i = 0; i < InLevelCount; ++i)
	{
		uint32 LevelWidth = mm::Math::Max(1U, InWidth >> i);
		uint32 LevelHeight = mm::Math::Max(1U, InHeight >> i);
		uint32 LevelDepth = mm::Math::Max(1U, InDepth >> i);

		LevelWidth = mm::Math::DivRoundUp(LevelWidth, InBlockWidth);
		LevelHeight = mm::Math::DivRoundUp(LevelHeight, InBlockHeight);

		while (LevelHeight <= (LevelGobBlocksInY >> 1) * GobHeight and LevelGobBlocksInY != 1)
		{
			LevelGobBlocksInY >>= 1;
		}

		while (LevelDepth <= (LevelGobBlocksInZ >> 1) and LevelGobBlocksInZ != 1)
		{
			LevelGobBlocksInZ >>= 1;
		}

		uint32 StrideTrunc16 = mm::Math::AlignDown(LevelWidth * InBytesPerPixel, 16);
		uint32 StrideTrunc64 = mm::Math::AlignDown(LevelWidth * InBytesPerPixel, 64);
		uint32 StartX = StrideTrunc16 / InBytesPerPixel;
		uint32 Stride = LevelWidth * InBytesPerPixel;
		uint32 Alignment = GobsWidth;

		if (LevelDepth < InGobBlocksInZ or LevelWidth <= GobsWidth or LevelHeight <= GobsHeight)
		{
			Alignment = GobStride / InBytesPerPixel;
		}

		uint32 AlignedWidth = mm::Math::AlignUp(LevelWidth, Alignment);

		BlockLinearLayout LayoutConverter(AlignedWidth, LevelHeight, LevelGobBlocksInY, LevelGobBlocksInZ, InBytesPerPixel);

		uint8* DstLevelPtr = mm::Mem::Offset<uint8>(InDstBuffer, DstLevelOffset);

		for (uint32 j = 0; j < InLayerCount; ++j)
		{
			const uint8* SrcLevelPtr = mm::Mem::Offset<uint8>(InSrcBuffer, j * LayerSize + LevelOffsets[i]);

			for (uint32 k = 0; k < LevelDepth; ++k)
			{
				LayoutConverter.SetZ(k);

				for (uint32 l = 0; l < LevelHeight; ++l)
				{
					LayoutConverter.SetY(l);

					for (uint32 m = 0; m < StrideTrunc64; m += 64)
					{
						const uint8* SrcPtr = SrcLevelPtr + LayoutConverter.GetOffsetWithLineOffset64(m);

						mm::Mem::Copy(DstLevelPtr, SrcPtr, 16);
						mm::Mem::Copy(DstLevelPtr + 16, SrcPtr + 0x20, 16);
						mm::Mem::Copy(DstLevelPtr + 32, SrcPtr + 0x100, 16);
						mm::Mem::Copy(DstLevelPtr + 48, SrcPtr + 0x120, 16);

						DstLevelPtr += 64;
					}

					for (uint32 m = StrideTrunc64; m < StrideTrunc16; m += 16)
					{
						const uint8* SrcPtr = SrcLevelPtr + LayoutConverter.GetOffsetWithLineOffset16(m);

						mm::Mem::Copy(DstLevelPtr, SrcPtr, 16);

						DstLevelPtr += 16;
					}

					for (uint32 m = StartX; m < LevelWidth; ++m)
					{
						const uint8* SrcPtr = SrcLevelPtr + LayoutConverter.GetOffset(m);

						mm::Mem::Copy(DstLevelPtr, SrcPtr, InBytesPerPixel);

						DstLevelPtr += InBytesPerPixel;
					}
				}
			}
		}

		DstLevelOffset += Stride * LevelHeight * LevelDepth * InLayerCount;
	}
}

static uint32 GetLinearTextureSize(uint32 InWidth, uint32 InHeight, uint32 InDepth, uint32 InLevelCount, uint32 InLayerCount, uint32 InBlockWidth, uint32 InBlockHeight, uint32 InBytesPerPixel)
{
	uint32 LayerSize = 0;

	for (uint32 i = 0; i < InLevelCount; ++i)
	{
		uint32 LevelWidth = mm::Math::Max(1U, InWidth >> i);
		uint32 LevelHeight = mm::Math::Max(1U, InHeight >> i);
		uint32 LevelDepth = mm::Math::Max(1U, InDepth >> i);

		LevelWidth = mm::Math::DivRoundUp(LevelWidth, InBlockWidth);
		LevelHeight = mm::Math::DivRoundUp(LevelHeight, InBlockHeight);

		uint32 Stride = LevelWidth * InBytesPerPixel;

		LayerSize += Stride * LevelHeight * LevelDepth;
	}

	return LayerSize * InLayerCount;
}

uint32 grlib::TextureGetLinearSize(uint32 InWidth, uint32 InHeight, uint32 InDepth, uint32 InLevelCount, uint32 InLayerCount, grlib::Format InFormat)
{
	uint32 BytesPerPixel = grlib::GetPixelSize(InFormat);
	uint32 BlockSize = grlib::GetBlockSize(InFormat);

	return GetLinearTextureSize(InWidth, InHeight, InDepth, InLevelCount, InLayerCount, BlockSize, BlockSize, BytesPerPixel);
}

static uint32 GetGobBlocksInY(uint32 InHeight)
{
	return 1U << mm::Math::Clamp(mm::Bit::Width(InHeight + (InHeight / 2)) - 4, 0, 4);
}

static uint32 GetGobBlocksInZ(uint32 InDepth)
{
	return 1U << mm::Math::Clamp(mm::Bit::Width(InDepth + (InDepth / 2)) - 1, 0, 4);
}

void grlib::TextureBlockLinearToLinear(void* InBuffer, const void* InData, uint32 InWidth, uint32 InHeight, uint32 InDepth, uint32 InLevelCount, uint32 InLayerCount, grlib::Format InFormat)
{
	uint32 BytesPerPixel = grlib::GetPixelSize(InFormat);
	uint32 BlockSize = grlib::GetBlockSize(InFormat);
	uint32 GobBlocksInY;
	uint32 GobBlocksInZ;

	if (InDepth == 1)
	{
		GobBlocksInY = GetGobBlocksInY(mm::Math::DivRoundUp(InHeight, BlockSize));
		GobBlocksInZ = 1;
	}
	else
	{
		GobBlocksInY = 1;
		GobBlocksInZ = GetGobBlocksInZ(InDepth);
	}

	ConvertBlockLinearToLinear(InBuffer, InData, InWidth, InHeight, InDepth, InLevelCount, InLayerCount, BlockSize, BlockSize, BytesPerPixel, GobBlocksInY, GobBlocksInZ);
}

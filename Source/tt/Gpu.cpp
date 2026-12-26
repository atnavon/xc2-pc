#include "Gpu.h"

tt::Gpu::Gpu()
{
	Reset();
}

tt::Gpu::~Gpu()
{
}

void tt::Gpu::Reset()
{
	mm::Mem::Zero(this, sizeof(tt::Gpu));
}

void tt::Gpu::ClearState()
{
	Fade = 0;
	ObjPaletteStart = 0;
	ObjTileStart = 0;
	ObjScrollX = 0;
	ObjScrollY = 0;
	FrontPaletteStart = 0;
	FrontTileStart = 0;
	FrontScrollX = 0;
	FrontScrollY = 0;
	BackPaletteStart = 0;
	BackTileStart = 0;
	BackScrollX = 0;
	BackScrollY = 0;
	UiPaletteStart = 0;
	UiTileStart = 0;
	UiSizeX = 0;
	UiSizeY = 0;
	OverlayPalette = nullptr;
	OverlayPixels = nullptr;
	OverlayStride = 0;

	mm::Mem::Zero(FrontLineScroll);
	mm::Mem::Zero(BackLineScroll);

	for (uint32 i = 0; i < tt::OBJECT_MAX; ++i)
	{
		ClearObj(i);
	}
}

void tt::Gpu::Flush(void* InDrawBuffer)
{
	mm::Mem::Zero(ObjAttrTable);

	uint8 ObjectIndices[tt::OBJECT_MAX];
	uint8 ObjectCount = 0;
	uint8 PriorityMin = UINT8_MAX;

	for (uint32 i = 0; i < tt::OBJECT_MAX; ++i)
	{
		uint8 ObjectIndex = tt::OBJECT_MAX - i - 1;
		tt::Object& Object = ObjTable[ObjectIndex];

		if (Object.TileCountX)
		{
			ObjectIndices[ObjectCount++] = ObjectIndex;

			PriorityMin = mm::Math::Min(PriorityMin, Object.Priority);
		}
	}

	uint8 SortedObjectIndices[tt::OBJECT_MAX + 1];
	uint8 SortedObjectCount = 0;

	while (ObjectCount > 0)
	{
		uint8 NewObjectCount = 0;
		uint8 NewPriorityMin = UINT8_MAX;

		for (uint32 i = 0; i < ObjectCount; ++i)
		{
			tt::Object& Object = ObjTable[ObjectIndices[i]];

			if (Object.Priority == PriorityMin)
			{
				SortedObjectIndices[SortedObjectCount++] = ObjectIndices[i];
			}
			else
			{
				if (i != NewObjectCount)
				{
					ObjectIndices[NewObjectCount] = ObjectIndices[i];
				}

				NewObjectCount++;

				if (Object.Priority < NewPriorityMin and Object.Priority > PriorityMin)
				{
					NewPriorityMin = Object.Priority;
				}
			}
		}

		ObjectCount = NewObjectCount;
		PriorityMin = NewPriorityMin;
	}

	for (uint32 i = 0; i < SortedObjectCount; ++i)
	{
		tt::Object& Object = ObjTable[SortedObjectIndices[i]];
		int16 ObjectWidth = Object.TileCountX * tt::TILE_SIZE_PIXELS;
		int16 ObjectHeight = Object.TileCountY * tt::TILE_SIZE_PIXELS;

		if (Object.X <= -ObjectWidth or Object.X >= tt::SCREEN_WIDTH)
		{
			continue;
		}

		if (Object.Y <= -ObjectHeight or Object.Y >= tt::SCREEN_HEIGHT)
		{
			continue;
		}

		uint32 PosX;
		uint32 PosY;
		uint32 DrawX;
		uint32 DrawY;
		uint32 DrawWidth;
		uint32 DrawHeight;

		if (Object.X < 0)
		{
			PosX = 0;
			DrawX = -Object.X;
			DrawWidth = ObjectWidth;
		}
		else
		{
			PosX = Object.X;
			DrawX = 0;
			DrawWidth = mm::Math::Min(ObjectWidth, tt::SCREEN_WIDTH - Object.X);
		}

		if (Object.Y < 0)
		{
			PosY = 0;
			DrawY = -Object.Y;
			DrawHeight = ObjectHeight;
		}
		else
		{
			PosY = Object.Y;
			DrawY = 0;
			DrawHeight = mm::Math::Min(ObjectHeight, tt::SCREEN_HEIGHT - Object.Y);
		}

		bool bFlipX = Object.Flip & tt::SPRITE_FLIP_X;
		bool bFlipY = Object.Flip & tt::SPRITE_FLIP_Y;
		uint32 TileBufferOffsX = bFlipX ? (ObjectWidth - 1 - DrawX) : DrawX;
		uint32 TileBufferOffsY = bFlipY ? (ObjectHeight - 1 - DrawY) : DrawY;

		const uint32* TileStream = &TileBuffer[ObjTileStart + Object.Address.TileIndex][mm::Math::Index2D(TileBufferOffsY, TileBufferOffsX / tt::TILE_SIZE_PIXELS, Object.TileCountX)];
		tt::ObjAttr ObjAttr;

		ObjAttr.PaletteIndex = ObjPaletteStart + Object.Address.PaletteIndex;
		ObjAttr.Priority = Object.Priority >> 4;

		for (uint32 y = DrawY; y < DrawHeight; ++y)
		{
			int32 BitCursor = (PosX - Object.X);
			uint32 PixelRow = 0;
			const uint32* TileRowStream = TileStream;

			for (uint32 x = DrawX; x < DrawWidth; ++x)
			{
				if (bFlipX)
				{
					if (x == DrawX or not (BitCursor % tt::TILE_SIZE_PIXELS))
					{
						PixelRow = *TileRowStream-- >> tt::BPP * (BitCursor % tt::TILE_SIZE_PIXELS);
					}

					ObjAttr.Value = PixelRow & 0xF;

					PixelRow >>= tt::BPP;
				}
				else
				{
					if (x == DrawX or not (BitCursor % tt::TILE_SIZE_PIXELS))
					{
						PixelRow = *TileRowStream++ << tt::BPP * (BitCursor % tt::TILE_SIZE_PIXELS);
					}

					ObjAttr.Value = PixelRow >> 28;

					PixelRow <<= tt::BPP;
				}

				if (ObjAttr.Value)
				{
					ObjAttrTable[PosY + (y - DrawY)][PosX + (x - DrawX)] = ObjAttr;
				}

				BitCursor++;
			}

			if (bFlipY)
			{
				TileStream -= Object.TileCountX;
			}
			else
			{
				TileStream += Object.TileCountX;
			}
		}
	}

	for (int16 y = 0; y < tt::SCREEN_HEIGHT; ++y)
	{
		const mm::Col3b* FrontPalette = nullptr;
		const mm::Col3b* BackPalette = nullptr;
		uint32 FrontPixelRow;
		uint32 BackPixelRow;

		for (int16 x = 0; x < tt::SCREEN_WIDTH; ++x)
		{
			tt::ObjAttr& ObjAttr = ObjAttrTable[y][x];

			uint32 FrontX = x + FrontScrollX + FrontLineScroll[y];
			uint32 FrontY = y + FrontScrollY;
			uint32 BackX = x + BackScrollX + BackLineScroll[y];
			uint32 BackY = y + BackScrollY;
			const uint8* OverlayPixel = nullptr;

			if (OverlayPixels and bOverlayEnable)
			{
				OverlayPixel = mm::Mem::OffsetStride<uint8>(OverlayPixels, FrontX, OverlayStride, FrontY);
			}

			if (UiSizeX or UiSizeY)
			{
				bool bUiX = false;
				bool bUiY = false;

				if (UiSizeX)
				{
					uint16 UiPos;
					uint16 UiWidth;

					if (UiSizeX > 0)
					{
						UiPos = x / tt::TILE_SIZE_PIXELS;
						UiWidth = UiSizeX;
					}
					else
					{
						UiPos = (tt::SCREEN_WIDTH - x - 1) / tt::TILE_SIZE_PIXELS;
						UiWidth = -UiSizeX;
					}

					bUiX = UiPos < UiWidth;

					if (UiPos == UiWidth)
					{
						FrontPalette = nullptr;
					}
				}
				else
				{
					bUiX = true;
				}

				if (UiSizeY)
				{
					uint16 UiPos;
					uint16 UiHeight;

					if (UiSizeY > 0)
					{
						UiPos = y / tt::TILE_SIZE_PIXELS;
						UiHeight = UiSizeY;
					}
					else
					{
						UiPos = (tt::SCREEN_HEIGHT - y - 1) / tt::TILE_SIZE_PIXELS;
						UiHeight = -UiSizeY;
					}

					bUiY = UiPos < UiHeight;
				}
				else
				{
					bUiY = true;
				}

				if (bUiX and bUiY)
				{
					if (not FrontPalette or not (x % tt::TILE_SIZE_PIXELS))
					{
						tt::TileAttr Attr = UiAttrTable[y / 8][x / tt::TILE_SIZE_PIXELS];
						uint16 TileIndex = Attr.TileIndex & ~(tt::UI_FLIP_X | tt::UI_FLIP_Y);
						bool bFlipX = Attr.TileIndex & tt::UI_FLIP_X;
						bool bFlipY = Attr.TileIndex & tt::UI_FLIP_Y;

						FrontPalette = PaletteTable[UiPaletteStart + Attr.PaletteIndex];
						FrontPixelRow = TileBuffer[UiTileStart + TileIndex][bFlipY ? (tt::TILE_SIZE_PIXELS - (y % 8) - 1) : (y % 8)];

						if (bFlipX)
						{
							FrontPixelRow = ((mm::Bit::SwapEndian(FrontPixelRow) << 4) & 0xF0F0F0F0) | ((mm::Bit::SwapEndian(FrontPixelRow) >> 4) & 0x0F0F0F0F);
						}
					}

					FrontX = 1;
					OverlayPixel = nullptr;
				}
			}

			if (not FrontPalette or not (FrontX % tt::TILE_SIZE_PIXELS))
			{
				if (OverlayPixel)
				{
					FrontPalette = OverlayPalette;
					FrontPixelRow = 0;
				}
				else
				{
					tt::TileAttr Attr = FrontAttrTable[(FrontY / tt::TILE_SIZE_PIXELS) % tt::FRONT_SIZE_TILES][(FrontX / tt::TILE_SIZE_PIXELS) % tt::FRONT_SIZE_TILES];

					FrontPalette = PaletteTable[FrontPaletteStart + Attr.PaletteIndex];
					FrontPixelRow = TileBuffer[FrontTileStart + Attr.TileIndex][FrontY % tt::TILE_SIZE_PIXELS] << (tt::BPP * (FrontX % tt::TILE_SIZE_PIXELS));
				}
			}

			if (not BackPalette or not (BackX % tt::TILE_SIZE_PIXELS))
			{
				tt::TileAttr Attr = BackAttrTable[(BackY / tt::TILE_SIZE_PIXELS) % tt::BACK_SIZE_TILES][(BackX / tt::TILE_SIZE_PIXELS) % tt::BACK_SIZE_TILES];

				BackPalette = PaletteTable[BackPaletteStart + Attr.PaletteIndex];
				BackPixelRow = TileBuffer[BackTileStart + Attr.TileIndex][BackY % tt::TILE_SIZE_PIXELS] << (tt::BPP * (BackX % tt::TILE_SIZE_PIXELS));
			}

			int32 ObjPrio = ObjAttr.Priority;

			if (not ObjAttr.Value)
			{
				ObjPrio = -1;
			}

			uint8 FrontValue = 0;
			uint8 BackValue = 0;

			if (ObjPrio < (tt::SPRITE_PRIO_FRONT >> 4))
			{
				if (OverlayPixel)
				{
					FrontValue = *OverlayPixel;
				}
				else
				{
					FrontValue = FrontPixelRow >> 28;
				}
			}

			if (ObjPrio < (tt::SPRITE_PRIO_BACK >> 4))
			{
				BackValue = BackPixelRow >> 28;
			}

			mm::Col3b Color;

			if (FrontValue)
			{
				Color = FrontPalette[FrontValue];
			}
			else if (BackValue)
			{
				Color = BackPalette[BackValue];
			}
			else
			{
				Color = PaletteTable[ObjAttr.PaletteIndex][ObjAttr.Value];
			}

			Color.R = Color.R * Fade / 255;
			Color.G = Color.G * Fade / 255;
			Color.B = Color.B * Fade / 255;

			mm::Cast<mm::Col3b>(InDrawBuffer)[mm::Math::Index2D(y, x, tt::SCREEN_WIDTH)] = Color;

			FrontPixelRow <<= tt::BPP;
			BackPixelRow <<= tt::BPP;
		}
	}

	if (ColorMode == tt::ColorMode_4bit)
	{
		uint32* Buffer = mm::Cast<uint32>(InDrawBuffer);

		for (uint32 i = 0; i < tt::SCREEN_WIDTH * tt::SCREEN_HEIGHT * sizeof(mm::Col3b) / sizeof(uint32); ++i)
		{
			uint32 Pixels = Buffer[i] & 0xF0F0F0F0;

			Buffer[i] = Pixels | (Pixels >> 4);
		}
	}
	else if (ColorMode == tt::ColorMode_3bit)
	{
		uint32* Buffer = mm::Cast<uint32>(InDrawBuffer);

		for (uint32 i = 0; i < tt::SCREEN_WIDTH * tt::SCREEN_HEIGHT * sizeof(mm::Col3b) / sizeof(uint32); ++i)
		{
			uint32 Pixels = Buffer[i] & 0xE0E0E0E0;

			Buffer[i] = Pixels | (Pixels >> 3) | ((Pixels & 0xC0C0C0C0) >> 6);
		}
	}
	else if (ColorMode == tt::ColorMode_2bit)
	{
		uint32* Buffer = mm::Cast<uint32>(InDrawBuffer);

		for (uint32 i = 0; i < tt::SCREEN_WIDTH * tt::SCREEN_HEIGHT * sizeof(mm::Col3b) / sizeof(uint32); ++i)
		{
			uint32 Pixels = Buffer[i] & 0xC0C0C0C0;

			Buffer[i] = Pixels | (Pixels >> 2) | (Pixels >> 4) | (Pixels >> 6);
		}
	}
}

void tt::Gpu::SetObjScrollX(int16 InValue)
{
	ObjScrollX = InValue;
}

void tt::Gpu::SetObjScrollY(int16 InValue)
{
	ObjScrollY = InValue;
}

void tt::Gpu::SetFrontScrollX(int16 InValue)
{
	FrontScrollX = InValue;
}

void tt::Gpu::SetFrontScrollY(int16 InValue)
{
	FrontScrollY = InValue;
}

void tt::Gpu::SetBackScrollX(int16 InValue)
{
	BackScrollX = InValue;
}

void tt::Gpu::SetBackScrollY(int16 InValue)
{
	BackScrollY = InValue;
}

void tt::Gpu::SetUiSizeX(int8 InValue)
{
	UiSizeX = InValue;
}

void tt::Gpu::SetUiSizeY(int8 InValue)
{
	UiSizeY = InValue;
}

void tt::Gpu::SetObjPaletteStart(uint8 InIndex)
{
	ObjPaletteStart = InIndex;
}

void tt::Gpu::SetFrontPaletteStart(uint8 InIndex)
{
	FrontPaletteStart = InIndex;
}

void tt::Gpu::SetBackPaletteStart(uint8 InIndex)
{
	BackPaletteStart = InIndex;
}

void tt::Gpu::SetUiPaletteStart(uint8 InIndex)
{
	UiPaletteStart = InIndex;
}

void tt::Gpu::SetFade(uint8 InFade)
{
	Fade = InFade;
}

void tt::Gpu::ClearFront()
{
	mm::Mem::Zero(FrontAttrTable);
}

void tt::Gpu::ClearBack()
{
	mm::Mem::Zero(BackAttrTable);
}

void tt::Gpu::ClearUi()
{
	mm::Mem::Zero(UiAttrTable);
}

void tt::Gpu::SetOverlayEnable(bool bInEnable)
{
	bOverlayEnable = bInEnable;
}

void tt::Gpu::SetOverlay(const void* InPixels, const mm::Col3b* InPalette, uint32 InStride)
{
	OverlayPixels = InPixels;
	OverlayPalette = InPalette;
	OverlayStride = InStride;
	bOverlayEnable = true;
}

void tt::Gpu::ClearOverlay()
{
	OverlayPixels = nullptr;
	OverlayPalette = nullptr;
	OverlayStride = 0;
	bOverlayEnable = false;
}

void tt::Gpu::SetFront(uint8 InX, uint8 InY, const tt::TileAttr& InAttr)
{
	FrontAttrTable[InY][InX] = InAttr;
}

void tt::Gpu::SetBack(uint8 InX, uint8 InY, const tt::TileAttr& InAttr)
{
	BackAttrTable[InY][InX] = InAttr;
}

void tt::Gpu::SetUi(uint8 InX, uint8 InY, const tt::TileAttr& InAttr)
{
	UiAttrTable[InY][InX] = InAttr;
}

void tt::Gpu::SetObj(uint8 InIndex, uint8 InFlip, uint8 InPriority, int16 InX, int16 InY, const tt::TileAttr& InAttr, uint16 InWidth, uint16 InHeight)
{
	ObjTable[InIndex].Flip = InFlip;
	ObjTable[InIndex].Priority = InPriority;
	ObjTable[InIndex].X = ObjScrollX + InX;
	ObjTable[InIndex].Y = ObjScrollY + InY;
	ObjTable[InIndex].Address = InAttr;
	ObjTable[InIndex].TileCountX = InWidth / tt::TILE_SIZE_PIXELS;
	ObjTable[InIndex].TileCountY = InHeight / tt::TILE_SIZE_PIXELS;
}

void tt::Gpu::ClearObj(uint8 InIndex)
{
	ObjTable[InIndex].TileCountX = 0;
}

void tt::Gpu::SetPalette(uint8 InIndex, const mm::Col3b* InPalette)
{
	mm::Mem::CopyN(PaletteTable[InIndex], InPalette, tt::PALETTE_COLOR_MAX);
}

void tt::Gpu::SetPalette(uint8 InIndex, uint8 InColorIndex, const mm::Col3b& InColor)
{
	PaletteTable[InIndex][InColorIndex] = InColor;
}

void tt::Gpu::SetTile(uint16 InIndex, const void* InData, uint32 InSize)
{
	mm::Mem::Copy(TileBuffer[InIndex], InData, InSize);
}

void tt::Gpu::SetTile(uint16 InIndex, uint32 InOffset, uint32 InValue)
{
	TileBuffer[InIndex][InOffset] = InValue;
}

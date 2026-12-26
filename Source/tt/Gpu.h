#pragma once

#include "tt.h"

MM_NAMESPACE(tt)

static constexpr int16 SCREEN_WIDTH = 320;
static constexpr int16 SCREEN_HEIGHT = 240;
static constexpr uint32 OBJECT_MAX = 64;
static constexpr uint32 PALETTE_MAX = 64;
static constexpr uint32 PALETTE_COLOR_MAX = 16;
static constexpr uint32 TILE_MAX = 4096;
static constexpr uint32 TILE_SIZE_PIXELS = 8;
static constexpr uint32 BPP = 4;
static constexpr uint32 FRONT_SIZE_TILES = 64;
static constexpr uint32 BACK_SIZE_TILES = 64;
static constexpr uint32 UI_WIDTH_TILES = 64;
static constexpr uint32 UI_HEIGHT_TILES = 32;
static constexpr uint16 SPRITE_FLIP_X = 0x1;
static constexpr uint16 SPRITE_FLIP_Y = 0x2;
static constexpr uint16 SPRITE_PRIO_FRONT = 0x80;
static constexpr uint16 SPRITE_PRIO_BACK = 0x40;
static constexpr uint16 UI_FLIP_X = 0x400;
static constexpr uint16 UI_FLIP_Y = 0x800;

enum ColorMode : uint8
{
	ColorMode_8bit,
	ColorMode_4bit,
	ColorMode_3bit,
	ColorMode_2bit,
};

struct ObjAttr
{
	uint16 Value : 4;
	uint16 PaletteIndex : 8;
	uint16 Priority : 4;
};

struct TileAttr
{
	uint16 TileIndex : 12;
	uint16 PaletteIndex : 4;
};

struct Object
{
	uint8 Flip;
	uint8 Priority;
	int16 X;
	int16 Y;
	tt::TileAttr Address;
	uint8 TileCountX;
	uint8 TileCountY;
};

class Gpu : public mm::NoCopy
{
public:
	Gpu();
	~Gpu();
	void Reset();
	void ClearState();
	void Flush(void* InDrawBuffer);
	void SetObjScrollX(int16 InValue);
	void SetObjScrollY(int16 InValue);
	void SetFrontScrollX(int16 InValue);
	void SetFrontScrollY(int16 InValue);
	void SetBackScrollX(int16 InValue);
	void SetBackScrollY(int16 InValue);
	void SetUiSizeX(int8 InValue);
	void SetUiSizeY(int8 InValue);
	void SetObjPaletteStart(uint8 InIndex);
	void SetFrontPaletteStart(uint8 InIndex);
	void SetBackPaletteStart(uint8 InIndex);
	void SetUiPaletteStart(uint8 InIndex);
	void SetFade(uint8 InFade);
	void ClearFront();
	void ClearBack();
	void ClearUi();
	void SetOverlayEnable(bool bInEnable);
	void SetOverlay(const void* InPixels, const mm::Col3b* InPalette, uint32 InStride);
	void ClearOverlay();
	void SetFront(uint8 InX, uint8 InY, const tt::TileAttr& InAttr);
	void SetBack(uint8 InX, uint8 InY, const tt::TileAttr& InAttr);
	void SetUi(uint8 InX, uint8 InY, const tt::TileAttr& InAttr);
	void SetObj(uint8 InIndex, uint8 InFlip, uint8 InPriority, int16 InX, int16 InY, const tt::TileAttr& InAttr, uint16 InWidth, uint16 InHeight);
	void ClearObj(uint8 InIndex);
	void SetPalette(uint8 InIndex, const mm::Col3b* InPalette);
	void SetPalette(uint8 InIndex, uint8 InColorIndex, const mm::Col3b& InColor);
	void SetTile(uint16 InIndex, const void* InData, uint32 InSize);
	void SetTile(uint16 InIndex, uint32 InOffset, uint32 InValue);

private:
	tt::ColorMode ColorMode;
	bool bOverlayEnable;
	const void* OverlayPixels;
	const mm::Col3b* OverlayPalette;
	uint32 OverlayStride;
	uint8 Fade;
	uint8 ObjPaletteStart;
	uint16 ObjTileStart;
	int16 ObjScrollX;
	int16 ObjScrollY;
	uint8 FrontPaletteStart;
	uint16 FrontTileStart;
	int16 FrontScrollX;
	int16 FrontScrollY;
	uint8 BackPaletteStart;
	uint16 BackTileStart;
	int16 BackScrollX;
	int16 BackScrollY;
	uint8 UiPaletteStart;
	uint16 UiTileStart;
	int8 UiSizeX;
	int8 UiSizeY;
	uint32 TileBuffer[tt::TILE_MAX][tt::TILE_SIZE_PIXELS];
	mm::Col3b PaletteTable[tt::PALETTE_MAX][tt::PALETTE_COLOR_MAX];
	int16 FrontLineScroll[tt::SCREEN_HEIGHT];
	int16 BackLineScroll[tt::SCREEN_HEIGHT];
	tt::Object ObjTable[tt::OBJECT_MAX];
	tt::TileAttr FrontAttrTable[tt::FRONT_SIZE_TILES][tt::FRONT_SIZE_TILES];
	tt::TileAttr BackAttrTable[tt::BACK_SIZE_TILES][tt::BACK_SIZE_TILES];
	tt::TileAttr UiAttrTable[tt::UI_HEIGHT_TILES][tt::UI_WIDTH_TILES];
	tt::ObjAttr ObjAttrTable[tt::SCREEN_HEIGHT][tt::SCREEN_WIDTH];
};

MM_NAMESPACE_END()

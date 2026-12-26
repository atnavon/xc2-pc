#pragma once

#include "gf.h"

MM_NAMESPACE(gf)

class GfMenuHanaUtil : public mm::NoInstance
{
public:
	static bool IsOpenCircuit(uint32 InBladeId, uint32 InPartsId, GfHanaResult& OutResult);
	static uint32 GetEquipParts(uint32 InBladeId, uint32 InPartsId);
	static bool IsEquipParts(uint32 InBladeId, uint32 InPartsId, uint32 InItemId, GfHanaResult& OutResult);
	static bool IsMakeParts(uint32 InPartsId, uint32 InItemId, GfHanaResult& OutResult);
	static bool IsCrystalParts(uint32 InPartsId, uint32 InItemId, GfHanaResult& OutResult);
	static uint32 GetHanaCount();
	static uint32 GetSortGroupId(uint32 InPartsId);
	static uint32 GetMakeSortGroupId(uint32 InPartsId);
	static bool IsHanaItemType(GfItemType InItemType);
};

MM_NAMESPACE_END()

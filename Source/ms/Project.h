#pragma once

#include "ms.h"

MM_NAMESPACE(ms)

class Project : public mm::NoCopy
{
public:
	explicit Project(const void* InBinData, uint32 InSize);
	uint32 GetColorCount() const;
	bool GetColorName(uint32 InIndex, char* Buffer, uint32 BufferSize) const;
	bool GetColorValue(uint32 InIndex, uint32& OutColor) const;
	uint32 GetGroupCount() const;
	uint32 GetGroupId(uint32 InGroupIndex) const;
	const char* GetGroupName(uint32 InGroupIndex) const;
	uint32 GetGroupTagCount(uint32 InGroupIndex) const;
	uint32 GetGroupTag(uint32 InGroupIndex, uint32 InIndex) const;
	const char* GetTagName(uint32 InTagIndex) const;
	uint32 GetTagParamCount(uint32 InTagIndex) const;
	uint32 GetTagParam(uint32 InTagIndex, uint32 InIndex) const;
	const char* GetParamName(uint32 InParamIndex) const;
	uint32 GetParamItemCount(uint32 InParamIndex) const;
	uint32 GetParamItem(uint32 InParamIndex, uint32 InIndex) const;
	const char* GetItemName(uint32 InItemIndex) const;

private:
	const ms::bin::ColorList* ColorList = nullptr;
	const ms::bin::HashTable* ColorNameTable = nullptr;
	const ms::bin::OffsetList* GroupList = nullptr;
	const ms::bin::OffsetList* TagList = nullptr;
	const ms::bin::OffsetList* ParamList = nullptr;
	const ms::bin::OffsetList* ItemList = nullptr;
};

MM_NAMESPACE_END()

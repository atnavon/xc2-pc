#pragma once

#include "ui.h"

#include "mm/Vector.h"

MM_NAMESPACE(ui)

struct BuildDataObj
{
	mm::Vector<const ui::bin::ObjParam*> BinParams;
};

union BuildDataValue
{
	int32 Integer;
	float Scalar;
	const char* String;
};

class BuildData : public mm::NoCopy
{
public:
	static void Initialize();

	explicit BuildData(mm::MemHandle InMemHandle);
	~BuildData();
	void Clear();
	void Deserialize(const void* InBinData, uint32 InSize);
	uint32 GetObjCount() const;
	bool GetParam(uint32 InObjIndex, const char* InParamName, ui::BuildDataValue& OutValue);

private:
	mm::MemHandle MemHandle;
	mm::Vector<ui::BuildDataObj> Objects;
	mm::Vector<const char *> Strings;
};

MM_NAMESPACE_END()

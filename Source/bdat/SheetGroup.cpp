#include "SheetGroup.h"

bdat::BaseSheetGroup::BaseSheetGroup(uint32 InArchiveIndex, const char* const* InSheetNames, const bdat::Sheet** InSheets, uint32 InSheetCount, const char* const* InPropertyNames, const bdat::Property** InProperties, uint32 InPropertyCount)
{
	ArchiveIndex = InArchiveIndex;
	SheetNames = InSheetNames;
	Sheets = InSheets;
	SheetCount = InSheetCount;
	PropertyNames = InPropertyNames;
	Properties = InProperties;
	PropertyCount = InPropertyCount;

	bdat::Manager::RegisterListener(ArchiveIndex, this);
}

bdat::BaseSheetGroup::~BaseSheetGroup()
{
	bdat::Manager::UnregisterListener(ArchiveIndex, this);
}

void bdat::BaseSheetGroup::IListener_Load()
{
	for (uint32 i = 0; i < SheetCount; ++i)
	{
		const bdat::Sheet* Sheet = bdat::Manager::GetSheet(ArchiveIndex, SheetNames[i]);

		Sheets[i] = Sheet;

		for (uint32 j = 0; j < PropertyCount; ++j)
		{
			Properties[i * PropertyCount + j] = Sheet ? Sheet->GetProperty(PropertyNames[j]) : nullptr;
		}
	}
}

void bdat::BaseSheetGroup::IListener_Unload()
{
	for (uint32 i = 0; i < SheetCount; ++i)
	{
		Sheets[i] = nullptr;
	}

	for (uint32 i = 0; i < SheetCount * PropertyCount; ++i)
	{
		Properties[i] = nullptr;
	}
}

bdat::Value bdat::BaseSheetGroup::GetValue(const bdat::Sheet* InSheet, uint32 InPropertyIndex, uint32 InRowId, bdat::ValueType InType) const
{
	const bdat::Property* Property = GetProperty(InSheet, InPropertyIndex);

	if (not Property)
	{
		return bdat::Value();
	}

	return InSheet->GetValueCheck(Property, InRowId, InType);
}

bdat::Value bdat::BaseSheetGroup::GetArrayValue(const bdat::Sheet* InSheet, uint32 InPropertyIndex, uint32 InRowId, uint32 InIndex, bdat::ValueType InType) const
{
	const bdat::Property* Property = GetProperty(InSheet, InPropertyIndex);

	if (not Property)
	{
		return bdat::Value();
	}

	return InSheet->GetArrayValueCheck(Property, InRowId, InIndex, InType);
}

bool bdat::BaseSheetGroup::GetFlagValue(const bdat::Sheet* InSheet, uint32 InPropertyIndex, uint32 InRowId, uint32 InFlagPropertyIndex) const
{
	const bdat::Property* Property = GetProperty(InSheet, InPropertyIndex);
	const bdat::Property* FlagProperty = GetProperty(InSheet, InFlagPropertyIndex);

	if (not Property or not FlagProperty)
	{
		return false;
	}

	return InSheet->GetFlagValue(Property, InRowId, FlagProperty) != 0;
}

const bdat::Property* bdat::BaseSheetGroup::GetProperty(const bdat::Sheet* InSheet, uint32 InPropertyIndex) const
{
	if (not InSheet)
	{
		return nullptr;
	}

	for (uint32 i = 0; i < SheetCount; ++i)
	{
		if (Sheets[i] == InSheet)
		{
			return Properties[i * PropertyCount + InPropertyIndex];
		}
	}

	MM_ASSERT(false);

	return nullptr;
}

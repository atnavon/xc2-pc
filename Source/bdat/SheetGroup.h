#pragma once

#include "bdat.h"

#include "Manager.h"
#include "Sheet.h"

MM_NAMESPACE(bdat)

class BaseSheetGroup : public bdat::IListener
{
public:
	explicit BaseSheetGroup(uint32 InArchiveIndex, const char* const* InSheetNames, const bdat::Sheet** InSheets, uint32 InSheetCount, const char* const* InPropertyNames, const bdat::Property** InProperties, uint32 InPropertyCount);
	virtual ~BaseSheetGroup() override;
	virtual void IListener_Load() override;
	virtual void IListener_Unload() override;
	bdat::Value GetValue(const bdat::Sheet* InSheet, uint32 InPropertyIndex, uint32 InRowId, bdat::ValueType InType) const;
	bdat::Value GetArrayValue(const bdat::Sheet* InSheet, uint32 InPropertyIndex, uint32 InRowId, uint32 InIndex, bdat::ValueType InType) const;
	bool GetFlagValue(const bdat::Sheet* InSheet, uint32 InPropertyIndex, uint32 InRowId, uint32 InFlagPropertyIndex) const;
	const bdat::Property* GetProperty(const bdat::Sheet* InSheet, uint32 InPropertyIndex) const;

private:
	uint32 ArchiveIndex = 0;
	const char* const* SheetNames = nullptr;
	const bdat::Sheet** Sheets = nullptr;
	uint32 SheetCount = 0;
	const char* const* PropertyNames = nullptr;
	const bdat::Property** Properties = nullptr;
	uint32 PropertyCount = 0;
};

template <uint32 TSheetCount, uint32 TPropertyCount>
class SheetGroup : public bdat::BaseSheetGroup
{
public:
	explicit SheetGroup(uint32 InArchiveIndex, const char* const (&InSheetNames)[TSheetCount], const char* const (&InPropertyNames)[TPropertyCount])
		: BaseSheetGroup(InArchiveIndex, InSheetNames, SheetStorage, TSheetCount, InPropertyNames, PropertyStorage, TPropertyCount)
	{
	}

private:
	const bdat::Sheet* SheetStorage[TSheetCount] = {};
	const bdat::Property* PropertyStorage[TSheetCount * TPropertyCount] = {};
};

MM_NAMESPACE_END()

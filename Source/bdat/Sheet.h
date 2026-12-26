#pragma once

#include "bdat.h"

MM_NAMESPACE(bdat)

#pragma pack(push, 1)

inline constexpr uint32 SHEET_MAGIC = 'TADB';

enum SheetFlags : uint16
{
	SheetFlag_None = 0x0,
	SheetFlag_Scramble = 0x2,
};

struct Property
{
	uint16 VariableOffset;
	uint16 NextPropertyOffset;
	uint16 NameOffset;
};

enum VariableType : uint8
{
	VariableType_None,
	VariableType_Scalar,
	VariableType_Array,
	VariableType_Flag,
};

enum ValueType : uint8
{
	ValueType_None,
	ValueType_UInt8,
	ValueType_UInt16,
	ValueType_UInt32,
	ValueType_Int8,
	ValueType_Int16,
	ValueType_Int32,
	ValueType_String,
	ValueType_Float,
};

struct Variable
{
	bdat::VariableType Type;
};

struct VariableScalar : bdat::Variable
{
	bdat::ValueType ValueType;
	uint16 ValueOffset;
};

struct VariableArray : bdat::VariableScalar
{
	uint16 ValueCount;
};

struct VariableFlag : bdat::Variable
{
	uint8 Shift;
	uint32 Mask;
	uint16 PropertyOffset;
};

struct Value
{
	bdat::ValueType Type = bdat::ValueType_None;
	union
	{
		uint8 UInt8;
		uint16 UInt16;
		uint32 UInt32;
		int8 Int8;
		int16 Int16;
		int32 Int32;
		float Float;
		const char* String;
	};
};

#define BDAT_SPECIALIZE_SHEET_GET_VALUE(type, name) \
	MM_FORCEINLINE type Get##name(const bdat::Property* InProperty, uint32 InRowId) const { return GetValue(InProperty, InRowId).name; } \
	MM_FORCEINLINE type Get##name(uint32 InPropertyIndex, uint32 InRowId) const { return GetValue(InPropertyIndex, InRowId).name; } \
	MM_FORCEINLINE type Get##name(const char* InPropertyName, uint32 InRowId) const { return GetValue(InPropertyName, InRowId).name; } \
	MM_FORCEINLINE type Get##name##Check(const bdat::Property* InProperty, uint32 InRowId) const { return GetValueCheck(InProperty, InRowId, bdat::ValueType_##name).name; } \
	MM_FORCEINLINE type Get##name##Check(uint32 InPropertyIndex, uint32 InRowId) const { return GetValueCheck(InPropertyIndex, InRowId, bdat::ValueType_##name).name; } \
	MM_FORCEINLINE type Get##name##Check(const char* InPropertyName, uint32 InRowId) const { return GetValueCheck(InPropertyName, InRowId, bdat::ValueType_##name).name; } \
	MM_FORCEINLINE type Get##name##Array(const bdat::Property* InProperty, uint32 InRowId, uint32 InIndex) const { return GetArrayValue(InProperty, InRowId, InIndex).name; } \
	MM_FORCEINLINE type Get##name##Array(uint32 InPropertyIndex, uint32 InRowId, uint32 InIndex) const { return GetArrayValue(InPropertyIndex, InRowId, InIndex).name; } \
	MM_FORCEINLINE type Get##name##Array(const char* InPropertyName, uint32 InRowId, uint32 InIndex) const { return GetArrayValue(InPropertyName, InRowId, InIndex).name; } \
	MM_FORCEINLINE type Get##name##ArrayCheck(const bdat::Property* InProperty, uint32 InRowId, uint32 InIndex) const { return GetArrayValueCheck(InProperty, InRowId, InIndex, bdat::ValueType_##name).name; } \
	MM_FORCEINLINE type Get##name##ArrayCheck(uint32 InPropertyIndex, uint32 InRowId, uint32 InIndex) const { return GetArrayValueCheck(InPropertyIndex, InRowId, InIndex, bdat::ValueType_##name).name; } \
	MM_FORCEINLINE type Get##name##ArrayCheck(const char* InPropertyName, uint32 InRowId, uint32 InIndex) const { return GetArrayValueCheck(InPropertyName, InRowId, InIndex, bdat::ValueType_##name).name; }

struct Sheet
{
	uint32 Magic;
	bdat::SheetFlags Flags;
	uint16 NameOffset;
	uint16 RowSize;
	uint16 PropertiesHashTableOffset;
	uint16 PropertiesHashTableSize;
	uint16 RowDataOffsets;
	uint16 RowCount;
	uint16 FirstRowId;
	MM_UNUSED_FIELD(uint16);
	uint16 ScrambleKey;
	uint32 StringDataOffset;
	uint32 StringDataSize;
	uint16 PropertiesOffset;
	uint16 PropertyCount;

	uint32 GetPropertyCount() const;
	const bdat::Property* GetProperty(uint32 InIndex) const;
	const bdat::Property* GetProperty(const char* InName) const;
	bdat::Value GetValue(const bdat::Property* InProperty, uint32 InRowId) const;
	bdat::Value GetValue(uint32 InPropertyIndex, uint32 InRowId) const;
	bdat::Value GetValue(const char* InPropertyName, uint32 InRowId) const;
	bdat::Value GetValueCheck(const bdat::Property* InProperty, uint32 InRowId, bdat::ValueType InType) const;
	bdat::Value GetValueCheck(uint32 InPropertyIndex, uint32 InRowId, bdat::ValueType InType) const;
	bdat::Value GetValueCheck(const char* InPropertyName, uint32 InRowId, bdat::ValueType InType) const;
	bdat::Value GetArrayValue(const bdat::Property* InProperty, uint32 InRowId, uint32 InIndex) const;
	bdat::Value GetArrayValue(uint32 InPropertyIndex, uint32 InRowId, uint32 InIndex) const;
	bdat::Value GetArrayValue(const char* InPropertyName, uint32 InRowId, uint32 InIndex) const;
	bdat::Value GetArrayValueCheck(const bdat::Property* InProperty, uint32 InRowId, uint32 InIndex, bdat::ValueType InType) const;
	bdat::Value GetArrayValueCheck(uint32 InPropertyIndex, uint32 InRowId, uint32 InIndex, bdat::ValueType InType) const;
	bdat::Value GetArrayValueCheck(const char* InPropertyName, uint32 InRowId, uint32 InIndex, bdat::ValueType InType) const;
	uint32 GetFlagValue(const bdat::Property* InProperty, uint32 InRowId, const bdat::Property* InFlagProperty) const;
	uint32 GetFlagValue(uint32 InPropertyIndex, uint32 InRowId, uint32 InFlagPropertyIndex) const;
	uint32 GetFlagValue(const char* InPropertyName, uint32 InRowId, const char* InFlagPropertyName) const;
	bdat::ValueType GetValueType(const bdat::Property* InProperty) const;
	bdat::ValueType GetValueType(uint32 InPropertyIndex) const;
	bdat::ValueType GetValueType(const char* InPropertyName) const;
	bdat::Value ReadValueScalar(const bdat::Property* InProperty, uint32 InRowIndex) const;
	bdat::Value ReadValueArray(const bdat::Property* InProperty, uint32 InRowIndex, uint32 InIndex) const;
	bdat::Value ReadValue(const void* InData, bdat::ValueType InType) const;
	bdat::Value ConvertValue(bdat::Value InValue, bdat::ValueType InFromType, bdat::ValueType InToType) const;
	uint32 GetFirstRowId() const;
	uint32 GetLastRowId() const;
	uint32 GetRowCount() const;
	const char* GetName() const;
	bool IsValidRowId(uint32 InRowId) const;

	BDAT_SPECIALIZE_SHEET_GET_VALUE(uint8, UInt8)
	BDAT_SPECIALIZE_SHEET_GET_VALUE(uint16, UInt16)
	BDAT_SPECIALIZE_SHEET_GET_VALUE(uint32, UInt32);
	BDAT_SPECIALIZE_SHEET_GET_VALUE(int8, Int8);
	BDAT_SPECIALIZE_SHEET_GET_VALUE(int16, Int16);
	BDAT_SPECIALIZE_SHEET_GET_VALUE(int32, Int32);
	BDAT_SPECIALIZE_SHEET_GET_VALUE(const char*, String);
	BDAT_SPECIALIZE_SHEET_GET_VALUE(float, Float);
};

class SheetIterator
{
public:
	explicit SheetIterator(const bdat::Sheet* InSheet, uint32 InRowId)
		: Sheet(InSheet)
		, RowId(InRowId)
	{
	}

	MM_FORCEINLINE bool operator !=(const bdat::SheetIterator& InOther) const
	{
		return RowId != InOther.RowId;
	}

	MM_FORCEINLINE void operator ++()
	{
		RowId++;
	}

	MM_FORCEINLINE uint32 operator *()
	{
		return RowId;
	}

	MM_FORCEINLINE explicit operator bool() const
	{
		return RowId <= Sheet->GetLastRowId();
	}

private:
	const bdat::Sheet* Sheet;
	uint32 RowId;
};

inline bdat::SheetIterator begin(const bdat::Sheet* InSheet)
{
	return bdat::SheetIterator(InSheet, InSheet->GetFirstRowId());
}

inline bdat::SheetIterator end(const bdat::Sheet* InSheet)
{
	return bdat::SheetIterator(InSheet, InSheet->GetLastRowId() + 1);
}

#pragma pack(pop)

MM_NAMESPACE_END()

#include "Sheet.h"

static bdat::Value EmptyValue;

uint32 bdat::Sheet::GetPropertyCount() const
{
	return PropertyCount;
}

const bdat::Property* bdat::Sheet::GetProperty(uint32 InIndex) const
{
	MM_ASSERT(InIndex < PropertyCount);

	return mm::Mem::Offset<bdat::Property>(this, PropertiesOffset, InIndex);
}

const bdat::Property* bdat::Sheet::GetProperty(const char* InName) const
{
	uint32 Hash = 0;
	uint32 Length = mm::Math::Min(mm::String::Length(InName), 8);

	for (uint32 i = 0; i < Length; ++i)
	{
		Hash = InName[i] + 7 * Hash;
	}

	uint16 IterPropertyOffset = *mm::Mem::Offset<uint16>(this, PropertiesHashTableOffset, Hash % PropertiesHashTableSize);

	while (IterPropertyOffset)
	{
		const bdat::Property* Property = mm::Mem::Offset<bdat::Property>(this, IterPropertyOffset);
		const char* PropertyName = mm::Mem::Offset<const char>(this, Property->NameOffset);

		if (mm::String::Equals(InName, PropertyName))
		{
			return Property;
		}

		IterPropertyOffset = Property->NextPropertyOffset;
	}

	return nullptr;
}

bdat::Value bdat::Sheet::GetValue(const bdat::Property* InProperty, uint32 InRowId) const
{
	MM_ASSERT(InProperty);

	uint32 RowIndex = InRowId - FirstRowId;

	if (RowIndex >= RowCount)
	{
		if (InRowId != 0)
		{
			mm::Log::Fatal("BdatSheet", "Invalid entry %s[%d]", GetName(), InRowId);
		}

		return EmptyValue;
	}

	return ReadValueScalar(InProperty, RowIndex);
}

bdat::Value bdat::Sheet::GetValue(uint32 InPropertyIndex, uint32 InRowId) const
{
	const bdat::Property* Property = GetProperty(InPropertyIndex);

	return GetValue(Property, InRowId);
}

bdat::Value bdat::Sheet::GetValue(const char* InPropertyName, uint32 InRowId) const
{
	const bdat::Property* Property = GetProperty(InPropertyName);

	if (not Property)
	{
		return EmptyValue;
	}

	return GetValue(Property, InRowId);
}

bdat::Value bdat::Sheet::GetValueCheck(const bdat::Property* InProperty, uint32 InRowId, bdat::ValueType InType) const
{
	if (not InProperty)
	{
		return EmptyValue;
	}

	bdat::Value Value = GetValue(InProperty, InRowId);

	const bdat::VariableScalar* Variable = mm::Mem::Offset<bdat::VariableScalar>(this, InProperty->VariableOffset);

	if (Variable->ValueType != InType)
	{
		Value = ConvertValue(Value, Variable->ValueType, InType);
	}

	return Value;
}

bdat::Value bdat::Sheet::GetValueCheck(uint32 InPropertyIndex, uint32 InRowId, bdat::ValueType InType) const
{
	const bdat::Property* Property = GetProperty(InPropertyIndex);

	return GetValueCheck(Property, InRowId, InType);
}

bdat::Value bdat::Sheet::GetValueCheck(const char* InPropertyName, uint32 InRowId, bdat::ValueType InType) const
{
	const bdat::Property* Property = GetProperty(InPropertyName);

	return GetValueCheck(Property, InRowId, InType);
}

bdat::Value bdat::Sheet::GetArrayValue(const bdat::Property* InProperty, uint32 InRowId, uint32 InIndex) const
{
	MM_ASSERT(InProperty);

	uint32 RowIndex = InRowId - FirstRowId;

	if (RowIndex >= RowCount)
	{
		if (InRowId != 0)
		{
			mm::Log::Fatal("BdatSheet", "Invalid entry %s[%d]", GetName(), InRowId);
		}

		return EmptyValue;
	}

	return ReadValueArray(InProperty, RowIndex, InIndex);
}

bdat::Value bdat::Sheet::GetArrayValue(uint32 InPropertyIndex, uint32 InRowId, uint32 InIndex) const
{
	const bdat::Property* Property = GetProperty(InPropertyIndex);

	return GetArrayValue(Property, InRowId, InIndex);
}

bdat::Value bdat::Sheet::GetArrayValue(const char* InPropertyName, uint32 InRowId, uint32 InIndex) const
{
	const bdat::Property* Property = GetProperty(InPropertyName);

	if (not Property)
	{
		return EmptyValue;
	}

	return GetArrayValue(Property, InRowId, InIndex);
}

bdat::Value bdat::Sheet::GetArrayValueCheck(const bdat::Property* InProperty, uint32 InRowId, uint32 InIndex, bdat::ValueType InType) const
{
	if (not InProperty)
	{
		return EmptyValue;
	}

	bdat::Value Value = GetArrayValue(InProperty, InRowId, InIndex);

	const bdat::VariableScalar* Variable = mm::Mem::Offset<bdat::VariableScalar>(this, InProperty->VariableOffset);

	if (Variable->ValueType != InType)
	{
		Value = ConvertValue(Value, Variable->ValueType, InType);
	}

	return Value;
}

bdat::Value bdat::Sheet::GetArrayValueCheck(uint32 InPropertyIndex, uint32 InRowId, uint32 InIndex, bdat::ValueType InType) const
{
	const bdat::Property* Property = GetProperty(InPropertyIndex);

	return GetArrayValueCheck(Property, InRowId, InIndex, InType);
}

bdat::Value bdat::Sheet::GetArrayValueCheck(const char* InPropertyName, uint32 InRowId, uint32 InIndex, bdat::ValueType InType) const
{
	const bdat::Property* Property = GetProperty(InPropertyName);

	return GetArrayValueCheck(Property, InRowId, InIndex, InType);
}

uint32 bdat::Sheet::GetFlagValue(const bdat::Property* InProperty, uint32 InRowId, const bdat::Property* InFlagProperty) const
{
	MM_ASSERT(InProperty);
	MM_ASSERT(InFlagProperty);

	uint32 RowIndex = InRowId - FirstRowId;

	if (RowIndex >= RowCount)
	{
		if (InRowId != 0)
		{
			mm::Log::Fatal("BdatSheet", "Invalid entry %s[%d]", GetName(), InRowId);
		}

		return 0;
	}

	const bdat::VariableFlag* FlagVariable = mm::Mem::Offset<bdat::VariableFlag>(this, InFlagProperty->VariableOffset);

	if (FlagVariable->Type != bdat::VariableType_Flag)
	{
		return 0;
	}

	if (FlagVariable->PropertyOffset != mm::Mem::OffsetOf(this, InProperty))
	{
		return 0;
	}

	const bdat::VariableScalar* Variable = mm::Mem::Offset<bdat::VariableScalar>(this, InProperty->VariableOffset);
	uint32 Value;

	switch (Variable->ValueType)
	{
		case bdat::ValueType_UInt8:
			Value = ReadValueScalar(InProperty, RowIndex).UInt8;
			break;
		case bdat::ValueType_UInt16:
			Value = ReadValueScalar(InProperty, RowIndex).UInt16;
			break;
		case bdat::ValueType_UInt32:
			Value = ReadValueScalar(InProperty, RowIndex).UInt32;
			break;
		default:
			return 0;
	}

	return (Value & FlagVariable->Mask) >> FlagVariable->Shift;
}

uint32 bdat::Sheet::GetFlagValue(uint32 InPropertyIndex, uint32 InRowId, uint32 InFlagPropertyIndex) const
{
	const bdat::Property* Property = GetProperty(InPropertyIndex);
	const bdat::Property* FlagProperty = GetProperty(InFlagPropertyIndex);

	return GetFlagValue(Property, InRowId, FlagProperty);
}

uint32 bdat::Sheet::GetFlagValue(const char* InPropertyName, uint32 InRowId, const char* InFlagPropertyName) const
{
	const bdat::Property* Property = GetProperty(InPropertyName);

	if (not Property)
	{
		return 0;
	}

	const bdat::Property* FlagProperty = GetProperty(InFlagPropertyName);

	if (not FlagProperty)
	{
		return 0;
	}

	return GetFlagValue(Property, InRowId, FlagProperty);
}

bdat::ValueType bdat::Sheet::GetValueType(const bdat::Property* InProperty) const
{
	const bdat::VariableScalar* Variable = mm::Mem::Offset<bdat::VariableScalar>(this, InProperty->VariableOffset);

	MM_ASSERT(mm::OneOf(Variable->Type, bdat::VariableType_Scalar, bdat::VariableType_Array));

	return Variable->ValueType;
}

bdat::ValueType bdat::Sheet::GetValueType(uint32 InPropertyIndex) const
{
	const bdat::Property* Property = GetProperty(InPropertyIndex);

	return GetValueType(Property);
}

bdat::ValueType bdat::Sheet::GetValueType(const char* InPropertyName) const
{
	const bdat::Property* Property = GetProperty(InPropertyName);

	if (not Property)
	{
		return bdat::ValueType_None;
	}

	return GetValueType(Property);
}

bdat::Value bdat::Sheet::ReadValueScalar(const bdat::Property* InProperty, uint32 InRowIndex) const
{
	const bdat::VariableScalar* Variable = mm::Mem::Offset<bdat::VariableScalar>(this, InProperty->VariableOffset);

	if (Variable->Type != bdat::VariableType_Scalar)
	{
		return EmptyValue;
	}

	const void* ValueData = mm::Mem::Offset(this, RowDataOffsets + (InRowIndex * RowSize) + Variable->ValueOffset);

	return ReadValue(ValueData, Variable->ValueType);
}

bdat::Value bdat::Sheet::ReadValueArray(const bdat::Property* InProperty, uint32 InRowIndex, uint32 InIndex) const
{
	const bdat::VariableArray* Variable = mm::Mem::Offset<bdat::VariableArray>(this, InProperty->VariableOffset);

	if (Variable->Type != bdat::VariableType_Array)
	{
		return EmptyValue;
	}

	if (InIndex >= Variable->ValueCount)
	{
		return EmptyValue;
	}

	uint32 ValueSize = 0;

	switch (Variable->ValueType)
	{
		case bdat::ValueType_UInt8:
		case bdat::ValueType_Int8:
			ValueSize = 1;
			break;
		case bdat::ValueType_UInt16:
		case bdat::ValueType_Int16:
			ValueSize = 2;
			break;
		case bdat::ValueType_UInt32:
		case bdat::ValueType_Int32:
		case bdat::ValueType_String:
		case bdat::ValueType_Float:
			ValueSize = 4;
			break;
	}

	const void* ValueData = mm::Mem::Offset(this, RowDataOffsets + (InRowIndex * RowSize) + Variable->ValueOffset + (InIndex * ValueSize));

	return ReadValue(ValueData, Variable->ValueType);
}

bdat::Value bdat::Sheet::ReadValue(const void* InData, bdat::ValueType InType) const
{
	bdat::Value Value = EmptyValue;

	switch (InType)
	{
		case bdat::ValueType_UInt8:
			Value.Type = bdat::ValueType_UInt8;
			Value.UInt8 = *mm::Cast<uint8>(InData);
			break;
		case bdat::ValueType_UInt16:
			Value.Type = bdat::ValueType_UInt16;
			Value.UInt16 = *mm::Cast<uint16>(InData);
			break;
		case bdat::ValueType_UInt32:
			Value.Type = bdat::ValueType_UInt32;
			Value.UInt32 = *mm::Cast<uint32>(InData);
			break;
		case bdat::ValueType_Int8:
			Value.Type = bdat::ValueType_Int8;
			Value.Int8 = *mm::Cast<int8>(InData);
			break;
		case bdat::ValueType_Int16:
			Value.Type = bdat::ValueType_Int16;
			Value.Int16 = *mm::Cast<int16>(InData);
			break;
		case bdat::ValueType_Int32:
			Value.Type = bdat::ValueType_Int32;
			Value.Int32 = *mm::Cast<int32>(InData);
			break;
		case bdat::ValueType_String:
			Value.Type = bdat::ValueType_String;
			Value.String = mm::Mem::Offset<const char>(this, *mm::Cast<uint32>(InData));
			break;
		case bdat::ValueType_Float:
			Value.Type = bdat::ValueType_Float;
			Value.Float = *mm::Cast<float>(InData);
			break;
	}

	return Value;
}

bdat::Value bdat::Sheet::ConvertValue(bdat::Value InValue, bdat::ValueType InFromType, bdat::ValueType InToType) const
{
	bdat::Value Value = EmptyValue;

	switch (InToType)
	{
		case bdat::ValueType_Int16:
		{
			Value.Type = bdat::ValueType_Int16;

			switch (InFromType)
			{
				case bdat::ValueType_Int8:
					Value.Int16 = InValue.Int8;
					break;
				case bdat::ValueType_UInt8:
					Value.Int16 = InValue.UInt8;
					break;
				default:
					MM_UNREACHABLE();
			}

			break;
		}
		case bdat::ValueType_UInt16:
		{
			Value.Type = bdat::ValueType_UInt16;

			switch (InFromType)
			{
				case bdat::ValueType_UInt8:
					Value.UInt16 = InValue.UInt8;
					break;
				default:
					MM_UNREACHABLE();
			}

			break;
		}
		case bdat::ValueType_Int32:
		{
			Value.Type = bdat::ValueType_Int32;

			switch (InFromType)
			{
				case bdat::ValueType_Int8:
					Value.Int32 = InValue.Int8;
					break;
				case bdat::ValueType_UInt8:
					Value.Int32 = InValue.UInt8;
					break;
				case bdat::ValueType_Int16:
					Value.Int32 = InValue.Int16;
					break;
				case bdat::ValueType_UInt16:
					Value.Int32 = InValue.UInt16;
					break;
				default:
					MM_UNREACHABLE();
			}

			break;
		}
		case bdat::ValueType_UInt32:
		{
			Value.Type = bdat::ValueType_UInt32;

			switch (InFromType)
			{
				case bdat::ValueType_UInt8:
					Value.UInt32 = InValue.UInt8;
					break;
				case bdat::ValueType_UInt16:
					Value.UInt32 = InValue.UInt16;
					break;
				default:
					MM_UNREACHABLE();
			}

			break;
		}
		default:
		{
			MM_UNREACHABLE();
		}
	}

	return Value;
}

uint32 bdat::Sheet::GetFirstRowId() const
{
	return FirstRowId;
}

uint32 bdat::Sheet::GetLastRowId() const
{
	return FirstRowId + RowCount - 1;
}

uint32 bdat::Sheet::GetRowCount() const
{
	return RowCount;
}

const char* bdat::Sheet::GetName() const
{
	return mm::Mem::Offset<char>(this, NameOffset);
}

bool bdat::Sheet::IsValidRowId(uint32 InRowId) const
{
	return InRowId >= GetFirstRowId() and InRowId <= GetLastRowId();
}

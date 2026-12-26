#include "GfVoiceName.h"

#include "GfBdat_Vo_Field_Filter.h"
#include "GfGameCondition.h"

#include "bdat/Sheet.h"

GfVoiceName::GfVoiceName(const char* InName)
{
	Name = InName;
	NameLength = Name.GetLength();

	if (NameLength == 8)
	{
		CharLength = 2;
	}
	else if (NameLength == 9)
	{
		if (Name[8] >= 'a')
		{
			CharLength = 2;
		}
		else
		{
			CharLength = 3;
		}
	}
	else
	{
		CharLength = 0;
	}

	if (GetCharId() == 15)
	{
		char Suffix = GfGameCondition::IsCondition(1421) ? 'b' : 'a';

		if (NameLength == 9)
		{
			Name[8] = Suffix;
		}
		else if (NameLength == 8)
		{
			Name.Append(Suffix);
			NameLength++;
		}
	}

	for (uint32 IterFilterId : Vo_Field_Filter)
	{
		if (Name.Equals(Vo_Field_Filter_TargetFile(IterFilterId)))
		{
			uint32 ConditionId = Vo_Field_Filter_Condition(IterFilterId);

			if (GfGameCondition::IsCondition(ConditionId))
			{
				Name = Vo_Field_Filter_ChangeFile(IterFilterId);
			}
		}
	}

	if (Name.IsEmpty())
	{
		CharLength = 0;
	}
}

GfVoiceName::GfVoiceName(const GfVoiceName& InOther)
{
	Name = InOther.Name;
	NameLength = InOther.NameLength;
	CharLength = InOther.CharLength;
}

const char* GfVoiceName::GetName() const
{
	return Name;
}

uint32 GfVoiceName::GetCharId() const
{
	uint32 CharaId = 0;
	uint32 Multiplier = 1;

	for (uint32 i = 0; i < CharLength; ++i)
	{
		CharaId += (Name[CharLength - i - 1] - '0') * Multiplier;
		Multiplier *= 10;
	}

	return CharaId;
}

bool GfVoiceName::GetCharPath(mm::Str16& OutPath) const
{
	if (not CharLength)
	{
		return false;
	}

	OutPath.Clear();

	if (not Name.IsEmpty())
	{
		if (CharLength == NO_INDEX)
		{
			OutPath.Append(Name);
		}
		else
		{
			OutPath.Append(Name, CharLength);
		}
	}

	OutPath.Append('/');

	return true;
}

bool GfVoiceName::IsValid() const
{
	return CharLength != 0;
}

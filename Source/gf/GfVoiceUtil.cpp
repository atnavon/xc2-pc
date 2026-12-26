#include "GfVoiceUtil.h"

#include "GfDataBlade.h"
#include "GfDataObjAcc.h"
#include "GfGameVoice.h"

static uint8 IndexMapFieldDriver[] = { 50, 51, 52, 53, 54, 55, 57, 59, 1, 62, 64, 65, 66, 66, 66, 68, 70, 72, 73, 77, 78, 80, 82, 2, 2, 84, 85, 87, 88, 88, 95, 96, 96, 98, 98, 98, 65, 94, 95 };
static uint8 IndexMapFieldBlade[] = { 50, 51, 52, 53, 54, 56, 58, 59, 1, 61, 63, 65, 66, 66, 66, 67, 69, 71, 73, 79, 79, 81, 83, 2, 2, 84, 85, 86, 88, 88, 94, 97, 97, 98, 98, 98, 65, 94, 95 };
static uint8 Param1MapField[] = { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 1, 0, 1, 2, 0, 0, 0 };
static uint8 Param2MapFieldDriver[] = { 2, 1, 1, 2, 2, 1, 1, 1, 2, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 2, 2, 1, 1, 1, 1, 2, 1, 1, 1, 1, 1, 1, 1, 1, 1 };
static uint8 Param2MapFieldCommonBlade[] = { 2, 1, 1, 2, 2, 1, 1, 1, 2, 1, 1, 1, 1, 1, 1, 2, 2, 2, 2, 1, 1, 1, 1, 2, 2, 1, 1, 1, 1, 2, 1, 1, 1, 1, 1, 1, 1, 1, 1 };
static uint8 Param2MapFieldRareBlade[] = { 2, 1, 1, 2, 2, 1, 1, 1, 2, 1, 1, 1, 1, 1, 1, 2, 2, 2, 1, 1, 1, 1, 1, 2, 2, 1, 1, 1, 1, 2, 1, 1, 1, 1, 1, 1, 1, 1, 1 };

GfVoiceHandle GfVoiceUtil::PlayFieldVoice(const GfObjIdent& InObjIdent, GfFieldVoiceType InType, uint32 InPriority)
{
	GfDataObjAcc DataAcc(InObjIdent);
	const uint8* IndexMap;
	const uint8* Param2Map;

	if (DataAcc.GetType() == GfObjType_Driver)
	{
		IndexMap = IndexMapFieldDriver;
		Param2Map = Param2MapFieldDriver;
	}
	else if (DataAcc.GetType() == GfObjType_Blade)
	{
		IndexMap = IndexMapFieldBlade;

		if (GfDataBlade::IsRareBlade(DataAcc.GetId()))
		{
			Param2Map = Param2MapFieldRareBlade;
		}
		else
		{
			Param2Map = Param2MapFieldCommonBlade;
		}
	}
	else
	{
		return GfVoiceHandle();
	}

	uint32 Index = IndexMap[InType];
	uint32 Param1 = Param1MapField[InType];
	uint32 Param2 = mm::ThreadRand::IntExc(Param2Map[InType]);
	mm::Str16 VoiceName;

	VoiceName.Append(DataAcc.GetVoice());
	VoiceName.AppendFormat("%02d", Index);
	VoiceName.AppendFormat("%02d", Param1 + 1);
	VoiceName.AppendFormat("%02d", Param2 + 1);

	if (mm::String::Equals(DataAcc.GetVoice(), "15"))
	{
		VoiceName.Append('a');
	}

	return GfGameVoice::PlayVoice(InObjIdent, VoiceName, InPriority, false);
}

GfVoiceHandle GfVoiceUtil::PlayFieldVoice(const GfObjIdent& InObjIdent, GfFieldVoiceType InType, uint32 InParam1, uint32 InParam2, uint32 InPriority)
{
	GfDataObjAcc DataAcc(InObjIdent);
	const uint8* IndexMap;

	if (DataAcc.GetType() == GfObjType_Driver)
	{
		IndexMap = IndexMapFieldDriver;
	}
	else if (DataAcc.GetType() == GfObjType_Blade)
	{
		IndexMap = IndexMapFieldBlade;
	}
	else
	{
		return GfVoiceHandle();
	}

	uint32 Index = IndexMap[InType];
	mm::Str16 VoiceName;

	VoiceName.Append(DataAcc.GetVoice());
	VoiceName.AppendFormat("%02d", Index);
	VoiceName.AppendFormat("%02d", InParam1 + 1);
	VoiceName.AppendFormat("%02d", InParam2 + 1);

	if (mm::String::Equals(DataAcc.GetVoice(), "15"))
	{
		VoiceName.Append('a');
	}

	GfObjIdent ObjIdent;

	if (DataAcc.GetType() == GfObjType_Driver)
	{
		ObjIdent = GfObjIdent(GfObjType_Driver, DataAcc.GetId());
	}
	else if (DataAcc.GetType() == GfObjType_Blade)
	{
		ObjIdent = GfObjIdent(GfObjType_Blade, DataAcc.GetId());
	}

	return GfGameVoice::PlayVoice(ObjIdent, VoiceName, InPriority, false);
}

static uint8 IndexMapSalvage[] = { 60, 60, 60, 60, 60, 50, 60, 60, 60, 60, 60, 60, 60, 60, 60, 60, 60, 60, 60, 60, 60, 60, 60 };
static uint8 Param2MapSalvage[] = { 1, 2, 3, 4, 5, 1, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22 };

GfVoiceHandle GfVoiceUtil::PlaySalvageVoice(GfObjHandle InObjHandle, uint32 InIndex)
{
	GfDataObjAcc DataAcc(InObjHandle);

	if (DataAcc.GetType() != GfObjType_Driver or DataAcc.GetId() != GfDriverId_Rex)
	{
		return GfVoiceHandle();
	}

	uint32 Index = IndexMapSalvage[InIndex];
	uint32 Param1 = 1;
	uint32 Param2 = Param2MapSalvage[InIndex];

	mm::Str16 VoiceName;

	VoiceName.Append(DataAcc.GetVoice());
	VoiceName.AppendFormat("%02d", Index);
	VoiceName.AppendFormat("%02d", Param1);
	VoiceName.AppendFormat("%02d", Param2);

	return GfGameVoice::PlayVoice(GfObjIdent(InObjHandle), VoiceName, 1, false);
}

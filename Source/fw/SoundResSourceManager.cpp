#include "SoundResSourceManager.h"

#include "SoundManager.h"
#include "SoundResSource.h"
#include "SoundVariableTable.h"

fw::SoundResSourceManager::SoundResSourceManager()
{
}

fw::SoundResSourceManager::~SoundResSourceManager()
{
}

void fw::SoundResSourceManager::Clear()
{
	SourceMap.Finalize();
	Resources.Finalize();
}

void fw::SoundResSourceManager::BeginPush(uint32 InInitialCapacity, mm::MemHandle InMemHandle)
{
	SourceMap.Initialize(InMemHandle);
	Resources.Initialize(InMemHandle, InInitialCapacity);
}

void fw::SoundResSourceManager::EndPush()
{
	for (fw::SoundResSource* Resource : Resources)
	{
		for (const fw::SoundResSourceSimple& Source : Resource->GetSimpleSources())
		{
			SourceMap[Source.Name] = &Source;
		}

		for (const fw::SoundResSourceComplex& Source : Resource->GetComplexSources())
		{
			SourceMap[Source.Name] = &Source;
		}
	}
}

void fw::SoundResSourceManager::PushResource(fw::SoundResSource* InResource)
{
	Resources.Add(InResource);
}

uint32 fw::SoundResSourceManager::FindComplexIndex(const fw::SoundResSourceComplex* InSource, const fw::SoundVariableTable& InVariableTable)
{
	if (InSource->VariableNames.IsEmpty())
	{
		return NO_INDEX;
	}

	mm::InlineVector<int32, 8> Values;

	for (uint32 i = 0; i < InSource->VariableNames.GetSize(); ++i)
	{
		int32 Value;

		if (not InVariableTable.GetValue(InSource->VariableNames[i], Value))
		{
			return NO_INDEX;
		}

		Values.Add(Value);
	}

	for (uint32 i = 0; i < InSource->Permutations.GetSize(); ++i)
	{
		bool bMismatch = false;

		for (uint32 j = 0; j < InSource->Permutations[i].VariableValues.GetSize(); ++j)
		{
			int32 ExpectedValue = InSource->Permutations[i].VariableValues[j];

			if (ExpectedValue >= 0 and ExpectedValue != Values[j])
			{
				bMismatch = true;

				break;
			}
		}

		if (not bMismatch)
		{
			return i;
		}
	}

	return NO_INDEX;
}

fw::SoundHandle fw::SoundResSourceManager::Play(const char* InSoundName, float InVolume, const fw::SoundVariableTable& InVariableTable, fw::SoundCategory InCategory, const fw::SoundResSourceVolumeCallback& InVolumeCallback)
{
	const fw::SoundResSourceBase* Source = SourceMap.FindRef(InSoundName);

	if (not Source)
	{
		return fw::SoundHandle();
	}

	const fw::SoundResSourceData* SourceData = nullptr;

	switch (Source->Type)
	{
		case fw::SoundResSourceType_Simple:
		{
			const fw::SoundResSourceSimple* SimpleSource = mm::BaseCast<fw::SoundResSourceSimple>(Source);

			SourceData = &SimpleSource->Data;

			break;
		}
		case fw::SoundResSourceType_Complex:
		{
			const fw::SoundResSourceComplex* ComplexSource = mm::BaseCast<fw::SoundResSourceComplex>(Source);
			uint32 ComplexIndex = FindComplexIndex(ComplexSource, InVariableTable);

			if (ComplexIndex != NO_INDEX)
			{
				SourceData = &ComplexSource->Permutations[ComplexIndex].Data;
			}

			break;
		}
	}

	if (not SourceData)
	{
		return fw::SoundHandle();
	}

	fw::SoundPack* SoundPack = fw::SoundManager::Get().FindPack(SourceData->PackName);

	if (not SoundPack)
	{
		return fw::SoundHandle();
	}

	if (InVolumeCallback)
	{
		float VolumeFactor = 1.0f;

		InVolumeCallback(*SourceData, VolumeFactor);

		InVolume *= VolumeFactor;
	}

	return fw::SoundManager::Get().PlaySe(SourceData->SourceId, SoundPack, InVolume, InCategory);
}

void fw::SoundResSourceManager::Stop(fw::SoundHandle InHandle, float InFadeTime)
{
	fw::SoundManager::Get().Stop(InHandle, InFadeTime);
}

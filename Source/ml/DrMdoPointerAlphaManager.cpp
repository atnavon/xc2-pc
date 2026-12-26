#include "DrMdoPointerAlphaManager.h"

#include "mm/PackedBufferBuilder.h"

void ml::DrMdoPointerAlphaManager::Reserve(mm::PackedBufferBuilder& InBuilder, uint32 InObjectCount)
{
	InBuilder.Reserve<ml::DrMdoPointerAlphaManager>();
	InBuilder.Reserve<ml::DrMdoPointerAlpha>(InObjectCount);
	InBuilder.Reserve<ml::DrMdoPointerAlpha*>(InObjectCount);
}

ml::DrMdoPointerAlphaManager* ml::DrMdoPointerAlphaManager::Create(mm::PackedBufferBuilder& InBuilder, uint32 InObjectCount)
{
	ml::DrMdoPointerAlphaManager* Manager = InBuilder.Add<ml::DrMdoPointerAlphaManager>();

	Manager->Objects = InBuilder.AddMany<ml::DrMdoPointerAlpha>(InObjectCount);
	Manager->ActiveObjects = InBuilder.AddMany<ml::DrMdoPointerAlpha*>(InObjectCount);
	Manager->ObjectCount = InObjectCount;
	Manager->ActiveObjectCount = 0;

	return Manager;
}

void ml::DrMdoPointerAlphaManager::Update(float InDeltaTime)
{
	uint32 NewActiveObjectCount = 0;
	float DeltaAlpha = InDeltaTime * 0.1f;

	for (uint32 i = 0; i < ActiveObjectCount; ++i)
	{
		ml::DrMdoPointerAlpha* ActiveObject = ActiveObjects[i];

		ActiveObjects[NewActiveObjectCount] = ActiveObject;

		if (ActiveObject->Flags.Test(ml::DrMdoPointerAlphaFlag_Update))
		{
			ActiveObject->Flags.Clear(ml::DrMdoPointerAlphaFlag_Update);

			if (ActiveObject->Flags.Test(ml::DrMdoPointerAlphaFlag_FadeIn))
			{
				ActiveObject->Alpha += DeltaAlpha;

				if (ActiveObject->Alpha > 1.0f)
				{
					ActiveObject->Alpha = 1.0f;
				}
			}
			else
			{
				ActiveObject->Alpha -= DeltaAlpha;

				if (ActiveObject->Alpha < 0.0f)
				{
					ActiveObject->Alpha = 0.0f;
				}
			}

			NewActiveObjectCount++;
		}
		else
		{
			ActiveObject->Flags.Clear();
			ActiveObject->Alpha = 1.0f;
		}
	}

	ActiveObjectCount = NewActiveObjectCount;
}

float ml::DrMdoPointerAlphaManager::ResetAlpha(const void* InPointer, bool bInFadeIn)
{
	ml::DrMdoPointerAlpha* PointerObject = nullptr;

	for (uint32 i = 0; i < ActiveObjectCount; ++i)
	{
		ml::DrMdoPointerAlpha* ActiveObject = ActiveObjects[i];

		if (ActiveObject->Pointer == InPointer)
		{
			PointerObject = ActiveObject;

			break;
		}
	}

	if (not PointerObject)
	{
		for (uint32 i = 0; i < ObjectCount; ++i)
		{
			ml::DrMdoPointerAlpha* Object = &Objects[i];

			if (not Object->Flags.Test(ml::DrMdoPointerAlphaFlag_Active))
			{
				Object->Pointer = InPointer;
				Object->Flags.Set(ml::DrMdoPointerAlphaFlag_Active);
				ActiveObjects[ActiveObjectCount++] = Object;
				PointerObject = Object;

				break;
			}
		}
	}

	float Alpha = bInFadeIn ? 1.0f : 0.0f;

	if (PointerObject)
	{
		PointerObject->Flags.Set(ml::DrMdoPointerAlphaFlag_Update);

		if (bInFadeIn)
		{
			PointerObject->Flags.Set(ml::DrMdoPointerAlphaFlag_FadeIn);
		}
		else
		{
			PointerObject->Flags.Clear(ml::DrMdoPointerAlphaFlag_FadeIn);
		}

		PointerObject->Alpha = Alpha;
	}

	return Alpha;
}

float ml::DrMdoPointerAlphaManager::UpdateAlpha(const void* InPointer, bool bInFadeIn)
{
	ml::DrMdoPointerAlpha* PointerObject = nullptr;

	for (uint32 i = 0; i < ActiveObjectCount; ++i)
	{
		ml::DrMdoPointerAlpha* ActiveObject = ActiveObjects[i];

		if (ActiveObject->Pointer == InPointer)
		{
			PointerObject = ActiveObject;

			break;
		}
	}

	if (not PointerObject)
	{
		for (uint32 i = 0; i < ObjectCount; ++i)
		{
			ml::DrMdoPointerAlpha* Object = &Objects[i];

			if (not Object->Flags.Test(ml::DrMdoPointerAlphaFlag_Active))
			{
				Object->Pointer = InPointer;
				Object->Flags.Set(ml::DrMdoPointerAlphaFlag_Active);
				ActiveObjects[ActiveObjectCount++] = Object;
				PointerObject = Object;

				break;
			}
		}
	}

	if (PointerObject)
	{
		PointerObject->Flags.Set(ml::DrMdoPointerAlphaFlag_Update);

		if (bInFadeIn)
		{
			PointerObject->Flags.Set(ml::DrMdoPointerAlphaFlag_FadeIn);
		}
		else
		{
			PointerObject->Flags.Clear(ml::DrMdoPointerAlphaFlag_FadeIn);
		}

		return PointerObject->Alpha;
	}
	else
	{
		return 1.0f;
	}
}

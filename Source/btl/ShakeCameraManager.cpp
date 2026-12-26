#include "ShakeCameraManager.h"

#include "ShakeCameraElement.h"

btl::ShakeCameraManager::ShakeCameraManager()
{
}

btl::ShakeCameraManager::~ShakeCameraManager()
{
	DeleteAll();
}

void btl::ShakeCameraManager::Update(const fw::UpdateInfo& InUpdateInfo)
{
	for (auto Iter = Elements.Iter(); Iter; ++Iter)
	{
		btl::ShakeCameraElement* Element = *Iter;

		if (bStopEternalShake)
		{
			Element->StopEternalShake();
		}

		float DeltaTime;

		if (Element->IsRealTime())
		{
			DeltaTime = InUpdateInfo.ElapsedRealTime;
		}
		else
		{
			DeltaTime = InUpdateInfo.ElapsedGameTime;
		}

		if (Element->Update(DeltaTime))
		{
			mm::Delete(GfMem_Program, Element);

			Iter.RemoveCurrent();
		}
	}

	bStopEternalShake = false;
}

void btl::ShakeCameraManager::Register(btl::ShakeCameraElement* InElement)
{
	if (Elements.IsFull())
	{
		mm::Delete(GfMem_Program, Elements[0]);

		Elements.RemoveAt(0);
	}

	Elements.Add(InElement);
}

void btl::ShakeCameraManager::DeleteAll()
{
	for (btl::ShakeCameraElement* Element : Elements)
	{
		mm::Delete(GfMem_Program, Element);
	}

	Elements.Clear();
}

void btl::ShakeCameraManager::ApplyShake(mm::Vec3& InOutEye, mm::Vec3& InOutAt)
{
	mm::Vec3 EyeOffset = mm::Vec3::Zero;
	mm::Vec3 AtOffset = mm::Vec3::Zero;

	for (btl::ShakeCameraElement* Element : Elements)
	{
		mm::Vec3 ElementEyeOffset;
		mm::Vec3 ElementAtOffset;

		Element->CalcShift(InOutEye, InOutAt, ElementEyeOffset, ElementAtOffset);

		for (uint32 i = 0; i < 3; ++i)
		{
			if (ElementEyeOffset[i] * EyeOffset[i] < 0.0f)
			{
				EyeOffset[i] += ElementEyeOffset[i];
			}
			else if (mm::Math::Abs(ElementEyeOffset[i]) > mm::Math::Abs(EyeOffset[i]))
			{
				EyeOffset[i] = ElementEyeOffset[i];
			}

			if (ElementAtOffset[i] * AtOffset[i] < 0.0f)
			{
				AtOffset[i] += ElementAtOffset[i];
			}
			else if (mm::Math::Abs(ElementAtOffset[i]) > mm::Math::Abs(AtOffset[i]))
			{
				AtOffset[i] = ElementAtOffset[i];
			}
		}
	}

	InOutEye += EyeOffset;
	InOutAt += AtOffset;
}

void btl::ShakeCameraManager::StopEternalShake()
{
	bStopEternalShake = true;
}

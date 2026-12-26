#include "SeamlessManager.h"

#include "FrameManager.h"
#include "Manager.h"

#include "ml/Scene.h"
#include "ml/SceneAccSystem.h"

event::SeamlessManager::SeamlessManager()
{
}

event::SeamlessManager::~SeamlessManager()
{
}

void event::SeamlessManager::IManager_OnMessage(event::MessageType InType)
{
	switch (InType)
	{
		case event::MessageType_InitLast:
		case event::MessageType_ClearFirst:
		{
			Clear();

			break;
		}
		case event::MessageType_Update:
		{
			Update();

			break;
		}
	}
}

void event::SeamlessManager::Clear()
{
	if (Flags.Test(event::SeamlessManagerFlag_Reading))
	{
		SetReadEnable(false, mm::Vec3::Zero);
	}

	FramePoints.Clear();
	FirstPoints.Clear();

	Flags.Clear();
}

void event::SeamlessManager::Update()
{
	if (FramePoints.IsEmpty())
	{
		return;
	}

	float Frame = event::FrameManager::Get().GetFrameInfo().Frame;

	Flags.Clear(event::SeamlessManagerFlag_Frame);

	for (auto Iter = FramePoints.Iter(); Iter; ++Iter)
	{
		const event::SeamlessFramePoint& FramePoint = *Iter;

		if (Frame < (FramePoint.Frame + 5.0))
		{
			FrameReadPos = FramePoint.Pos;
			Flags.Clear(event::SeamlessManagerFlag_First);
			Flags.Set(event::SeamlessManagerFlag_Frame);

			SetReadEnable(true, FrameReadPos);

			break;
		}
		else
		{
			Iter.RemoveCurrent();
		}
	}
}

void event::SeamlessManager::AddFirstPoint(const char* InSceneName, const event::PosAxis& InPosAxis)
{
	for (event::SeamlessFirstPoint& FirstPoint : FirstPoints)
	{
		if (FirstPoint.SceneName.Equals(InSceneName))
		{
			FirstPoint.PosAxis = InPosAxis;
			FirstPoint.Pos = InPosAxis.CalcPos();

			return;
		}
	}

	event::SeamlessFirstPoint& FirstPoint = FirstPoints.Add();

	FirstPoint.SceneName = InSceneName;
	FirstPoint.PosAxis = InPosAxis;
	FirstPoint.Pos = InPosAxis.CalcPos();
}

void event::SeamlessManager::AddFramePoint(float InFrame, const event::PosAxis& InPosAxis)
{
	if (not FramePoints.IsEmpty())
	{
		if (FramePoints[0].Frame >= InFrame)
		{
			FramePoints.Clear();
		}
		else if (FramePoints.IsFull())
		{
			FramePoints.RemoveAt(0);
		}
	}

	event::SeamlessFramePoint& FirstPoint = FramePoints.Add();

	FirstPoint.Frame = InFrame;
	FirstPoint.Pos = InPosAxis.CalcPos();
}

void event::SeamlessManager::ReadFirstPoint(const char* InSceneName)
{
	Flags.Clear(event::SeamlessManagerFlag_First);

	for (event::SeamlessFirstPoint& FirstPoint : FirstPoints)
	{
		if (FirstPoint.SceneName.Equals(InSceneName))
		{
			FirstPoint.Pos = FirstPoint.PosAxis.CalcPos();

			FirstReadPos = FirstPoint.Pos;
			Flags.Clear(event::SeamlessManagerFlag_Frame);
			Flags.Set(event::SeamlessManagerFlag_First);

			SetReadEnable(true, FirstReadPos);

			break;
		}
	}
}

void event::SeamlessManager::ReadNextPoint(const char* InSceneName)
{
	Flags.Clear(event::SeamlessManagerFlag_First);

	for (uint32 i = 1 ; i < FirstPoints.GetSize(); ++i)
	{
		if (FirstPoints[i - 1].SceneName.Equals(InSceneName))
		{
			event::SeamlessFirstPoint& FirstPoint = FirstPoints[i];

			FirstReadPos = FirstPoint.Pos;
			Flags.Clear(event::SeamlessManagerFlag_Frame);
			Flags.Set(event::SeamlessManagerFlag_First);

			SetReadEnable(true, FirstReadPos);

			break;
		}
	}
}

void event::SeamlessManager::SetReadEnable(bool bInEnable, const mm::Vec3& InReadPos)
{
	ml::SceneAccSystem SystemAcc(event::Manager::Get().GetScene()->GetRenderer(), 0);

	SystemAcc.SetSeamPreload(bInEnable);

	if (bInEnable)
	{
		SystemAcc.SetSeamPreloadPos(InReadPos);

		Flags.Set(event::SeamlessManagerFlag_Reading);
	}
	else
	{
		Flags.Clear(event::SeamlessManagerFlag_Reading);
	}
}

bool event::SeamlessManager::IsFramePointActive() const
{
	return not FramePoints.IsEmpty();
}

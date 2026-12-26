#include "ObjLayout.h"

#include "LayoutData.h"
#include "ObjAcc.h"
#include "ObjList.h"
#include "Util.h"

#include "layer/AccLayoutObj.h"
#include "layer/AccManager.h"
#include "layer/AccObj.h"
#include "layer/ObjLayout.h"

ui::ObjLayout* ui::ObjLayout::Create(ui::ObjLayout* InLayoutObj, bool bInPriorityTable, const ui::Name& InName)
{
	layer::Obj* LayerObj;

	if (InLayoutObj)
	{
		layer::AccLayoutObj LayoutAcc(InLayoutObj->GetLayerObj());

		LayerObj = LayoutAcc.CreateLayoutObj();
	}
	else
	{
		layer::AccManager ManagerAcc;

		LayerObj = ManagerAcc.CreateLayoutObj();
	}

	if (not LayerObj)
	{
		return nullptr;
	}

	layer::AccObj ObjAcc(LayerObj);

	ObjAcc.SetDebugName(InName.Text);

	layer::AccLayoutObj LayoutAcc(LayerObj);

	if (bInPriorityTable)
	{
		LayoutAcc.CreatePriorityTable(ui::PRIORITY_MAX);
	}

	LayoutAcc.SetAnchorMode(layer::LayoutAnchorMode_AutoCenter);

	ui::ObjLayout* LayoutObj = mm::New<ui::ObjLayout>(MM_TAG_ALLOC(ui::Mem_Proc), LayerObj, InName);

	return LayoutObj;
}

ui::ObjLayout::ObjLayout(layer::Obj* InLayerObj, const ui::Name& InName)
	: ui::Obj(InLayerObj, InName, ui::ObjType_Layout)
{
	ObjList = mm::New<ui::ObjList>(MM_TAG_ALLOC(ui::Mem_Proc));
}

ui::ObjLayout::~ObjLayout()
{
	mm::Delete(ui::Mem_Proc, ObjList);
}

void ui::ObjLayout::Initialize()
{
	ui::Obj::Initialize();

	if (ObjList)
	{
		ObjList->Initialize();
	}
}

void ui::ObjLayout::Update()
{
	bool bTerminate = false;

	if (Flags.Test(ui::ObjFlag_Duplicate) and GetParentObj())
	{
		bTerminate = GetParentObj()->IsTerm();
	}
	else
	{
		bTerminate = Flags.Test(ui::ObjFlag_Terminate);
	}

	if (not bTerminate and Flags.Test(ui::ObjFlag_Suspend))
	{
		return;
	}

	ui::Obj::Update();

	if (not ObjList)
	{
		return;
	}

	if (ObjList->IsTerminateAll())
	{
		return;
	}

	ObjList->Update();

	if (ParentHandle and (Transform.IsSizeDirty() or ObjList->IsSizeDirty()))
	{
		UpdateSize();
	}
}

void ui::ObjLayout::Apply()
{
	ui::Obj::Apply();

	if (Flags.Test(ui::ObjFlag_Suspend))
	{
		return;
	}

	ObjList->Apply();
}

mm::Vec2i16 ui::ObjLayout::GetDisplayOffset(bool bInCenter) const
{
	mm::Vec2i16 Offset = DisplayOffset;

	if (bInCenter)
	{
		Offset.X += mm::Math::Trunc(GetPixelSize().X * Transform.GetScale().X * 0.5f);
		Offset.Y += mm::Math::Trunc(GetPixelSize().Y * Transform.GetScale().Y * 0.5f);
	}

	return Offset;
}

ui::ObjHandle ui::ObjLayout::CreateDuplicate(ui::ObjHandle InLayoutHandle) const
{
	ui::ObjLayout* LayoutObj = ui::Util::GetLayoutObj(InLayoutHandle);

	if (not LayoutObj)
	{
		return ui::ObjHandle();
	}

	ui::ObjLayout* DuplicateObj = ui::ObjLayout::Create(LayoutObj, true, ui::Name(Name, NameHash));

	if (not DuplicateObj)
	{
		return ui::ObjHandle();
	}

	DuplicateObj->LayoutData = LayoutData;

	ui::ObjHandle DuplicateHandle = LayoutObj->AddChild(DuplicateObj, InLayoutHandle);

	if (DuplicateHandle)
	{
		for (ui::Obj* Obj : ObjList->GetObjects())
		{
			if (not Obj->Duplicate(DuplicateHandle))
			{
				LayoutObj->RemoveChild(DuplicateObj);
				DuplicateHandle = ui::ObjHandle();

				break;
			}
		}
	}

	DuplicateObj->Release();

	return DuplicateHandle;
}

void ui::ObjLayout::UpdateSize()
{
	bool bAnyFound = false;
	int16 Left = ui::Util::GetScreenSize().X;
	int16 Bottom = ui::Util::GetScreenSize().Y;
	int16 Right = 0;
	int16 Top = 0;

	for (ui::Obj* Obj : ObjList->GetObjects())
	{
		if (ui::ObjAcc ObjAcc = ui::ObjAcc(Obj->GetHandle()))
		{
			if (not ObjAcc.IsIgnoreSize() and (ObjAcc.IsDisp() or ObjAcc.IsAlwaysInLayout()))
			{
				mm::Recti16 Rect = ObjAcc.GetRect(false, true);

				Left = mm::Math::Min(Left, Rect.X);
				Bottom = mm::Math::Min(Bottom, Rect.Y);
				Right = mm::Math::Max(Right, Rect.X + Rect.Width);
				Top = mm::Math::Max(Top, Rect.Y + Rect.Height);

				bAnyFound = true;
			}
		}
	}

	ObjList->ClearSizeDirty();

	if (not bAnyFound)
	{
		Left = 0;
		Bottom = 0;
	}

	mm::Vec2i16 PixelSize = mm::Vec2i16(mm::Math::Max(Right - Left, Left - Right), mm::Math::Max(Top - Bottom, Bottom - Top));

	DisplayInfo.SetPixelSize(PixelSize);
	DisplayOffset.X = Left + mm::Math::Trunc((PixelSize.X - (PixelSize.X * Transform.GetScale().X)) * 0.5f);
	DisplayOffset.Y = Bottom + mm::Math::Trunc((PixelSize.Y - (PixelSize.Y * Transform.GetScale().Y)) * 0.5f);
}

ui::ObjHandle ui::ObjLayout::AddChild(ui::Obj* InObj, ui::ObjHandle InParentHandle)
{
	ui::ObjHandle ObjHandle = ObjList->RegisterObj(InObj);

	if (ObjHandle)
	{
		InObj->SetParent(InParentHandle);
	}

	return ObjHandle;
}

void ui::ObjLayout::RemoveChild(ui::Obj* InObj)
{
	ObjList->ReleaseObj(InObj);
}

ui::Obj* ui::ObjLayout::SearchChildObj(const ui::Name& InName) const
{
	if (InName and ObjList)
	{
		if (ui::Obj* Obj = ObjList->SearchObj(InName))
		{
			return Obj;
		}

		for (ui::Obj* ChildObj : ObjList->GetObjects())
		{
			if (ChildObj->GetType() == ui::ObjType_Layout)
			{
				if (ui::Obj* Obj = mm::RTTI::Cast<ui::ObjLayout>(ChildObj)->SearchChildObj(InName))
				{
					return Obj;
				}
			}
		}
	}

	return nullptr;
}

ui::ObjHandle ui::ObjLayout::SearchChild(const ui::Name& InName) const
{
	if (ui::Obj* Obj = SearchChildObj(InName))
	{
		return Obj->GetHandle();
	}

	return ui::ObjHandle();
}

ui::Obj* ui::ObjLayout::SearchDuplicatedChildObj(const ui::Name& InName, uint32 InDuplicateIndex) const
{
	if (InName and ObjList)
	{
		if (ui::Obj* Obj = ObjList->SearchDuplicateObj(InName, InDuplicateIndex))
		{
			return Obj;
		}

		for (ui::Obj* ChildObj : ObjList->GetObjects())
		{
			if (ChildObj->GetType() == ui::ObjType_Layout)
			{
				if (ui::Obj* Obj = mm::RTTI::Cast<ui::ObjLayout>(ChildObj)->SearchDuplicatedChildObj(InName, InDuplicateIndex))
				{
					return Obj;
				}
			}
		}
	}

	return nullptr;
}

ui::ObjHandle ui::ObjLayout::SearchDuplicatedChild(const ui::Name& InName, uint32 InDuplicateIndex) const
{
	if (ui::Obj* Obj = SearchDuplicatedChildObj(InName, InDuplicateIndex))
	{
		return Obj->GetHandle();
	}

	return ui::ObjHandle();
}

uint32 ui::ObjLayout::CountChildren(ui::NameList InNameList) const
{
	uint32 ObjCount = 0;

	if (InNameList)
	{
		while (true)
		{
			if (SearchChildObj(InNameList(ObjCount)))
			{
				ObjCount++;
			}
			else
			{
				break;
			}
		}
	}

	return ObjCount;
}

void ui::ObjLayout::SetLayoutData(ui::LayoutData* InLayoutData)
{
	LayoutData = InLayoutData;
}

void ui::ObjLayout::SetViewport(const mm::Recti16& InRect)
{
	layer::AccLayoutObj LayoutAcc(LayerObj);

	LayoutAcc.SetViewport(InRect);
	LayoutAcc.SetViewportMode(true);
}

ui::LayoutData* ui::ObjLayout::GetLayoutData()
{
	return LayoutData;
}

ui::ObjList& ui::ObjLayout::GetObjList()
{
	return *ObjList;
}

bool ui::ObjLayout::IsTerminateAll() const
{
	if (not Flags.Test(ui::ObjFlag_Terminate))
	{
		return false;
	}

	if (not ObjList)
	{
		return true;
	}

	return ObjList->IsTerminateAll();
}

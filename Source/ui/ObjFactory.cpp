#include "ObjFactory.h"

#include "AnimationManager.h"
#include "BuildData.h"
#include "BuildInfoBdat.h"
#include "BuildInfoUIO.h"
#include "ColorLibrary.h"
#include "EventManager.h"
#include "FontManager.h"
#include "Group.h"
#include "InputLayer.h"
#include "InputManager.h"
#include "InputPad.h"
#include "InputPointer.h"
#include "LayoutData.h"
#include "ObjImage.h"
#include "ObjLayout.h"
#include "ObjPolygon.h"
#include "ObjScreen.h"
#include "ObjText.h"
#include "ResourcePack.h"
#include "StreamManager.h"
#include "Util.h"

#include "bdat/Manager.h"
#include "bdat/Sheet.h"

#include "fw/CommonResource.h"
#include "fw/Framework.h"
#include "fw/ModelObj.h"

#include "grlib/ColorTarget.h"

ui::ObjFactory::ObjFactory()
{
	ui::Util::InitializeObjMap(8096);

	ui::BuildData::Initialize();

	Builds.Initialize(ui::Mem_Proc, 32);
}

ui::ObjFactory::~ObjFactory()
{
	for (ui::ObjFactoryBuild& Build : Builds)
	{
		mm::Delete(fw::Mem_Proc, Build.BuildInfo);
		mm::Release(Build.ResourcePack);
	}

	for (ui::ObjFactoryPreloadResource& PreloadResource : PreloadResources)
	{
		mm::Delete(fw::Mem_Proc, PreloadResource.BuildInfo);
		mm::Release(PreloadResource.ResourcePack);
	}

	ui::Util::FinalizeObjMap();
}

void ui::ObjFactory::Update()
{
	for (ui::ObjFactoryPreloadResource& PreloadResource : PreloadResources)
	{
		if (not PreloadResource.ResourcePack)
		{
			PreloadResource.BuildInfo->Update();

			if (PreloadResource.BuildInfo->IsReady())
			{
				PreloadResource.ResourcePack = mm::New<ui::ResourcePack>(MM_TAG_ALLOC(ui::Mem_Proc), PreloadResource.BuildInfo->GetName());
				PreloadResource.ResourcePack->Load(PreloadResource.BuildInfo, ui::Mem_Resource);
			}
		}
	}

	for (auto Iter = Builds.Iter(); Iter; ++Iter)
	{
		ui::ObjFactoryBuild& Build = *Iter;

		if (Build.ResourcePack)
		{
			if (not Build.ResourcePack->IsLoading())
			{
				Build.ResourcePack->Ready();

				if (Build.ResourcePack->IsValid())
				{
					CreateRootObj(Build);
				}

				if (Build.bPreload)
				{
					Build.BuildInfo = nullptr;
					Build.ResourcePack = nullptr;
				}
				else
				{
					mm::Delete(fw::Mem_Proc, Build.BuildInfo);
					mm::Release(Build.ResourcePack);
				}

				Iter.RemoveCurrent();
			}
		}
		else
		{
			Build.BuildInfo->Update();

			if (not Build.BuildInfo->IsValid())
			{
				mm::Delete(fw::Mem_Proc, Build.BuildInfo);

				Iter.RemoveCurrent();
			}
			else if (Build.BuildInfo->IsReady())
			{
				Build.ResourcePack = mm::New<ui::ResourcePack>(MM_TAG_ALLOC(ui::Mem_Proc), Build.Params.Name);
				Build.ResourcePack->Load(Build.BuildInfo, ui::Mem_Resource);
			}
		}
	}
}

void ui::ObjFactory::AddBuild(const ui::ObjBuildParams& InParams)
{
	for (const ui::ObjFactoryBuild& Build : Builds)
	{
		if (Build.Params.GroupType == InParams.GroupType and mm::String::Equals(Build.Params.Name, InParams.Name))
		{
			return;
		}
	}

	ui::ResourcePack* Resource = nullptr;
	ui::BuildInfo* BuildInfo = nullptr;
	bool bPreload = false;

	for (const ui::ObjFactoryPreloadResource& PreloadResource : PreloadResources)
	{
		if (PreloadResource.ResourcePack)
		{
			if (mm::String::Equals(PreloadResource.ResourcePack->GetName(), InParams.Name))
			{
				Resource = PreloadResource.ResourcePack;
				BuildInfo = PreloadResource.BuildInfo;
				bPreload = true;

				break;
			}
		}
	}

	if (not bPreload)
	{
		switch (InParams.InfoType)
		{
			case ui::ObjBuildInfoType_Bdat:
				BuildInfo = mm::New<ui::BuildInfoBdat>(MM_TAG_ALLOC(fw::Mem_Proc), InParams.Name);
				break;
			case ui::ObjBuildInfoType_UIO:
				BuildInfo = mm::New<ui::BuildInfoUIO>(MM_TAG_ALLOC(fw::Mem_Proc), InParams.Name);
				break;
			default:
				return;
		}
	}

	ui::ObjFactoryBuild& Build = Builds.Add();

	Build.Params = InParams;
	Build.BuildInfo = BuildInfo;
	Build.ResourcePack = Resource;
	Build.bPreload = bPreload;
}

void ui::ObjFactory::CreateRootObj(const ui::ObjFactoryBuild& InBuild)
{
	bool bPriorityTable = true;

	if (InBuild.Params.GroupType == ui::GroupType_Fade)
	{
		bPriorityTable = false;
	}

	ui::ObjLayout* LayoutObj = ui::ObjLayout::Create(nullptr, bPriorityTable, ui::Name(InBuild.ResourcePack->GetName()));

	LayoutObj->SetPriority(InBuild.Params.Priority + ui::Util::GetGroupPriority(InBuild.Params.GroupType));

	ui::ObjHandle ObjHandle = InBuild.Params.Group->RegisterObj(LayoutObj, InBuild.ResourcePack->GetName(), InBuild.Params.LayerId, InBuild.ResourcePack);

	InBuild.Params.Group->Resume();

	SetupChildObjects(ObjHandle, InBuild);
	SetupObjInput(ObjHandle, InBuild);

	LayoutObj->Release();

	ui::EventManager::Get().PushGameEvent(ui::GameEvent_RootLayoutInit(InBuild.Params.GroupType, InBuild.Params.LayerId), ObjHandle);
}

void ui::ObjFactory::SetupChildObjects(ui::ObjHandle InRootObjHandle, const ui::ObjFactoryBuild& InBuild)
{
	ui::ObjLayout* RootLayoutObj = ui::Util::GetLayoutObj(InRootObjHandle);

	if (not RootLayoutObj)
	{
		return;
	}

	if (not InBuild.ResourcePack)
	{
		return;
	}

	uint32 ObjCount = InBuild.BuildInfo->GetObjCount();

	for (uint32 i = 0; i < ObjCount; ++i)
	{
		const ui::BuildInfoObj& ObjBuildInfo = InBuild.BuildInfo->GetObjBuildInfo(i);

		ui::ObjHandle ParentLayoutHandle = InRootObjHandle;
		ui::ObjLayout* ParentLayoutObj = RootLayoutObj;

		if (ObjBuildInfo.Parent)
		{
			ParentLayoutHandle = RootLayoutObj->SearchChild(ObjBuildInfo.Parent);
			ParentLayoutObj = ui::Util::GetLayoutObj(ParentLayoutHandle);
		}

		if (not ParentLayoutObj)
		{
			continue;
		}

		ui::Obj* Obj = nullptr;

		switch (ObjBuildInfo.Type)
		{
			case ui::ObjType_Text:
			{
				if (ObjBuildInfo.TextId)
				{
					ui::ObjText* TextObj = ui::ObjText::Create(ParentLayoutObj, ObjBuildInfo.Name);

					TextObj->SetAlignHor(ui::TextAlignHor(ObjBuildInfo.TextAlignHor));
					TextObj->SetAlignVert(ui::TextAlignVert(ObjBuildInfo.TextAlignVert));
					TextObj->SetBorderWeight(ObjBuildInfo.TextBorderWeight);
					TextObj->SetSlopeRotation(mm::Math::DegToRad(ObjBuildInfo.TextSlopeRotation));

					if (not mm::String::IsNullOrEmpty(ObjBuildInfo.TextFacePattern))
					{
						uint32 FacePatternIndex;

						if (ui::FontManager::Get().GetFacePatternIndex(ObjBuildInfo.TextFacePattern, FacePatternIndex))
						{
							TextObj->SetFacePattern(FacePatternIndex);
						}
					}

					TextObj->SetText(ui::Str(ui::Util::GetBdatSheet(ui::BdatSheet_menu_ms), ObjBuildInfo.TextId));

					Obj = TextObj;
				}

				break;
			}
			case ui::ObjType_Image:
			{
				if (ObjBuildInfo.Resource)
				{
					fw::CommonResource* Resource = InBuild.ResourcePack->SearchResource(ui::Util::MakePathImage(ObjBuildInfo.Resource));

					if (Resource)
					{
						ui::ObjImage* ImageObj;

						if (ObjBuildInfo.bImageCapture)
						{
							const ui::CaptureInfo* CaptureInfo = InBuild.ResourcePack->SearchCapture(ObjBuildInfo.Name);

							if (not CaptureInfo)
							{
								break;
							}

							ImageObj = ui::ObjImage::Create(ParentLayoutObj, CaptureInfo, ObjBuildInfo.Name);
						}
						else
						{
							uint32 StreamListHandle = 0;

							if (ObjBuildInfo.ImageList)
							{
								if (const bdat::Sheet* Sheet = bdat::Manager::GetSheet(ObjBuildInfo.ImageList))
								{
									StreamListHandle = ui::StreamManager::Get().RegisterList(Sheet);
								}
							}

							ImageObj = ui::ObjImage::Create(ParentLayoutObj, Resource->GetAssetData(), StreamListHandle, ObjBuildInfo.bImageMask, ObjBuildInfo.Name);

							if (ObjBuildInfo.ImageIndex != NO_INDEX)
							{
								if (ImageObj->HasAnimation())
								{
									ImageObj->StartAnimationIndex(ObjBuildInfo.ImageIndex, false);
								}
								else
								{
									ImageObj->SetImageIndex(ObjBuildInfo.ImageIndex);
								}
							}

							if (StreamListHandle)
							{
								ImageObj->SetStreamImage(true);

								if (ObjBuildInfo.bLocalize)
								{
									ImageObj->SetLocalize(true);
								}
							}
						}

						ImageObj->SetFlipHor(ObjBuildInfo.bImageFlipHor);
						ImageObj->SetFlipVert(ObjBuildInfo.bImageFlipVert);

						Obj = ImageObj;
					}
				}

				break;
			}
			case ui::ObjType_Layout:
			{
				fw::CommonResource* Resource = nullptr;

				if (ObjBuildInfo.Resource)
				{
					Resource = InBuild.ResourcePack->SearchResource(ui::Util::MakePathLayout(ObjBuildInfo.Resource));
				}

				ui::ObjLayout* LayoutObj = ui::ObjLayout::Create(ParentLayoutObj, true, ObjBuildInfo.Name);

				if (Resource)
				{
					ui::LayoutData* LayoutData = ui::LayoutData::Create(Resource->GetAssetData(), ParentLayoutObj->GetLayoutData());

					LayoutObj->SetLayoutData(LayoutData);
					LayoutData->Release();
				}
				else if (ui::LayoutData* ParentLayoutData = ParentLayoutObj->GetLayoutData())
				{
					LayoutObj->SetLayoutData(ParentLayoutData);
				}

				Obj = LayoutObj;

				break;
			}
			case ui::ObjType_Screen:
			{
				if (ObjBuildInfo.bScreenOnMemory)
				{
					ui::ObjScreen* ScreenObj = ui::ObjScreen::Create(ParentLayoutObj, ObjBuildInfo.ScreenWidth, ObjBuildInfo.ScreenHeight, 0, ObjBuildInfo.Name);

					Obj = ScreenObj;
				}
				else
				{
					const ui::RenderViewInfo* RenderViewInfo = InBuild.ResourcePack->SearchRenderView(ObjBuildInfo.Name);

					if (not RenderViewInfo)
					{
						break;
					}

					fw::ModelObj* ModelObj = nullptr;

					if (not ObjBuildInfo.Resource)
					{
						break;
					}

					fw::CommonResource* EnvResource = InBuild.ResourcePack->SearchResource(ui::Util::MakePathEnv(ObjBuildInfo.Resource));

					if (not EnvResource)
					{
						break;
					}

					fw::ModelObjParams ModelParams;

					ModelParams.Path = EnvResource->GetAssetPath();
					ModelParams.Data = EnvResource->GetAssetData();
					ModelParams.Scene = fw::Framework::Get().GetScene();
					ModelParams.ViewIndex = RenderViewInfo->ViewIndex;

					ModelObj = fw::ModelObj::Create(ModelParams);

					ui::ObjScreen* ScreenObj = ui::ObjScreen::Create(ParentLayoutObj, RenderViewInfo->ColorTarget, mm::Vec2i16(ObjBuildInfo.ScreenWidth, ObjBuildInfo.ScreenHeight), ModelObj, ObjBuildInfo.Name);

					ModelObj->Release();

					Obj = ScreenObj;
				}

				break;
			}
			case ui::ObjType_Polygon:
			{
				if (not ObjBuildInfo.PolyShapeType)
				{
					break;
				}

				ui::PolygonShapeParams ShapeParams;

				if (ObjBuildInfo.AttachLayout)
				{
					mm::Recti16 LayoutRect;

					if (not ParentLayoutObj->GetLayoutData()->GetSlotRect(ObjBuildInfo.AttachLayout, LayoutRect))
					{
						break;
					}

					ShapeParams.PixelSize = LayoutRect.Size;
				}
				else if (ObjBuildInfo.PolyShapeType == ui::PolygonShapeType_Particle)
				{
					ShapeParams.PixelSize = mm::Vec2i16(64);
				}
				else
				{
					break;
				}

				ShapeParams.Type = ui::PolygonShapeType(ObjBuildInfo.PolyShapeType);

				switch (ObjBuildInfo.PolyShapeType)
				{
					case ui::PolygonShapeType_Face:
					{
						ShapeParams.Face.VertexCount = ObjBuildInfo.PolyShapeFaceVertexCount;

						break;
					}
					case ui::PolygonShapeType_Ring:
					{
						ShapeParams.Ring.SegmentCount = ObjBuildInfo.PolyShapeRingDiv;
						ShapeParams.Ring.Width = mm::Math::FDiv(ObjBuildInfo.PolyShapeRingWidth, ShapeParams.PixelSize.Y / 2);

						break;
					}
					case ui::PolygonShapeType_Particle:
					{
						fw::CommonResource* Resource = InBuild.ResourcePack->SearchResource(ui::Util::MakePathParticle(ObjBuildInfo.PolyParticleName));

						if (not Resource)
						{
							break;
						}

						ShapeParams.Particle.BinData = Resource->GetAssetData();

						break;
					}
				}

				void* BinImageData = nullptr;

				if (ObjBuildInfo.Resource)
				{
					fw::CommonResource* Resource = InBuild.ResourcePack->SearchResource(ui::Util::MakePathImage(ObjBuildInfo.Resource));

					if (not Resource)
					{
						break;
					}

					BinImageData = Resource->GetAssetData();
				}

				if (ObjBuildInfo.PolyShapeType == ui::PolygonShapeType_Particle)
				{
					if (not ShapeParams.Particle.BinData)
					{
						break;
					}
				}

				ui::ObjPolygon* PolygonObj = ui::ObjPolygon::Create(ParentLayoutObj, ShapeParams, BinImageData, ObjBuildInfo.Name);

				Obj = PolygonObj;

				break;
			}
		}

		if (not Obj)
		{
			continue;
		}

		if (Obj->GetType() != ui::ObjType_Text)
		{
			Obj->ImportDisplayInfo();
		}

		Obj->SetPriority(ObjBuildInfo.Priority);

		if (ParentLayoutObj->AddChild(Obj, ParentLayoutHandle))
		{
			if (not mm::String::IsNullOrEmpty(ObjBuildInfo.AttachLayout))
			{
				ui::LayoutData* ParentLayoutData = ParentLayoutObj->GetLayoutData();

				if (not ParentLayoutData or not ParentLayoutData->AttachObj(ObjBuildInfo.AttachLayout, Obj))
				{
					if (ui::ObjLayout* LayoutObj = mm::RTTI::Cast<ui::ObjLayout>(Obj))
					{
						if (ui::LayoutData* LayoutData = LayoutObj->GetLayoutData())
						{
							LayoutData->AttachObj(ObjBuildInfo.AttachLayout, Obj);
						}
					}
				}
			}

			ui::Transform& Transform = Obj->GetTransform();

			Transform.SetPosition(Transform.GetPosition() + ObjBuildInfo.Offset);
			Transform.SetRotation(mm::Math::DegToRad(ObjBuildInfo.Rotation));

			if (ObjBuildInfo.ColorMul)
			{
				mm::Col3 Color;

				if (ui::ColorLibrary::Get().Find(ObjBuildInfo.ColorMul, Color))
				{
					Obj->SetColorMul(mm::Col4(Color, 1.0f));
				}
			}

			if (ObjBuildInfo.ColorAdd)
			{
				mm::Col3 Color;

				if (ui::ColorLibrary::Get().Find(ObjBuildInfo.ColorAdd, Color))
				{
					Obj->SetColorAdd(Color);
				}
			}

			Obj->SetAlpha(ObjBuildInfo.Alpha);
			Obj->SetBlendAdd(ObjBuildInfo.BlendType);

			if (Obj->GetType() == ui::ObjType_Text)
			{
				if (ObjBuildInfo.TextPropertyId)
				{
					const bdat::Sheet* PropertySheet = ui::Util::GetBdatSheet(ui::BdatSheet_MNU_TextProperty);
					mm::Col4 Color;

					Color.R = mm::Math::FDiv(PropertySheet->GetUInt8("col_r", ObjBuildInfo.TextPropertyId), UINT8_MAX);
					Color.G = mm::Math::FDiv(PropertySheet->GetUInt8("col_g", ObjBuildInfo.TextPropertyId), UINT8_MAX);
					Color.B = mm::Math::FDiv(PropertySheet->GetUInt8("col_b", ObjBuildInfo.TextPropertyId), UINT8_MAX);
					Color.A = Obj->GetAlpha();

					Obj->SetColorMul(Color);
				}
			}

			if (Obj->GetType() != ui::ObjType_Layout)
			{
				Obj->SetCenter(true);
			}

			Transform.SetScale(Transform.GetScale() * ObjBuildInfo.Scale);

			if (ObjBuildInfo.bHide)
			{
				Obj->SetDisp(false);
			}

			if (ui::ObjImage* ImageObj = mm::RTTI::Cast<ui::ObjImage>(Obj))
			{
				if (ImageObj->HasAnimation())
				{
					ui::AnimationManager::Get().RegisterObj(ImageObj->GetHandle());
				}
			}

			if (ObjBuildInfo.bSaveDefaultColor)
			{
				Obj->SaveDefaultColor();
			}

			if (ObjBuildInfo.bIgnoreSize)
			{
				Obj->SetIgnoreSize(true);
			}

			if (ObjBuildInfo.ColorLink)
			{
				ui::Obj* LinkObj = RootLayoutObj->SearchChildObj(ObjBuildInfo.ColorLink);

				Obj->SetColorLinkObj(LinkObj);
			}

			if (ObjBuildInfo.MaskLink)
			{
				ui::Obj* LinkObj = RootLayoutObj->SearchChildObj(ObjBuildInfo.MaskLink);

				mm::RTTI::Cast<ui::ObjImage>(Obj)->SetMaskObj(mm::RTTI::Cast<ui::ObjImage>(LinkObj));
			}
		}

		Obj->Release();
	}
}

static constexpr const char* ButtonPropertyNames[] =
{
	"pad_decide",
	"pad_cancel",
	"pad_A",
	"pad_B",
	"pad_X",
	"pad_Y",
	"pad_UP",
	"pad_DOWN",
	"pad_RIGHT",
	"pad_LEFT",
	"pad_L1",
	"pad_L2",
	"pad_L3",
	"pad_R1",
	"pad_R2",
	"pad_R3",
	"pad_START",
	"pad_SELECT",
	"pad_LS_UP",
	"pad_LS_DOWN",
	"pad_LS_RIGHT",
	"pad_LS_LEFT",
	"pad_RS_UP",
	"pad_RS_DOWN",
	"pad_RS_RIGHT",
	"pad_RS_LEFT",
};

void ui::ObjFactory::SetupObjInput(ui::ObjHandle InRootObjHandle, const ui::ObjFactoryBuild& InBuild)
{
	ui::ObjLayout* RootLayoutObj = ui::Util::GetLayoutObj(InRootObjHandle);
	uint32 ObjCount = InBuild.BuildInfo->GetObjCount();

	for (uint32 i = 0; i < ObjCount; ++i)
	{
		const ui::BuildInfoObj& ObjBuildInfo = InBuild.BuildInfo->GetObjBuildInfo(i);

		if (not ObjBuildInfo.InputType)
		{
			continue;
		}

		if (not ObjBuildInfo.InputId)
		{
			continue;
		}

		ui::ObjHandle ObjHandle = RootLayoutObj->SearchChild(ui::Name(ObjBuildInfo.Name));

		if (not ui::Util::IsValidObj(ObjHandle))
		{
			continue;
		}

		uint32 Priority = ui::Util::GetGroupPriority(InBuild.Params.GroupType) + ObjBuildInfo.Priority;
		const bdat::Sheet* ActionSheet = ui::Util::GetBdatSheet(ui::BdatSheet_MNU_InputAct);
		const bdat::Sheet* LayerSheet = nullptr;

		switch (ObjBuildInfo.InputType)
		{
			case ui::InputType_Pad:
				LayerSheet = ui::Util::GetBdatSheet(ui::BdatSheet_MNU_InputPad);
				break;
			case ui::InputType_Pointer:
				LayerSheet = ui::Util::GetBdatSheet(ui::BdatSheet_MNU_InputPointer);
				break;
		}

		if (not LayerSheet)
		{
			continue;
		}

		mm::InlineVector<ui::InputButton, ui::InputButtonType_COUNT> Buttons;

		for (uint32 j = 0; j < mm::CountOf(ButtonPropertyNames); ++j)
		{
			if (const bdat::Property* Property = LayerSheet->GetProperty(ButtonPropertyNames[j]))
			{
				uint8 ActionId = LayerSheet->GetUInt8(Property, ObjBuildInfo.InputId);

				if (not ActionId)
				{
					continue;
				}

				ui::InputButton& Button = Buttons.Add();

				Button.Type = (ui::InputButtonType)(j + 1);
				Button.ActionType = (ui::InputActionType)ActionSheet->GetUInt8("act_id", ActionId);
				Button.TextIds[0] = ActionSheet->GetUInt16("text", ActionId);

				for (uint32 k = 1; k < mm::CountOf(Button.TextIds); ++k)
				{
					if (const bdat::Property* TextProperty = ActionSheet->GetProperty(mm::Str16::Format("text%d", k + 1)))
					{
						Button.TextIds[k] = ActionSheet->GetUInt16(TextProperty, ActionId);
					}
				}

				Button.bRepeat = ActionSheet->GetUInt8("repeat", ActionId);
				Button.bActionEnable = true;
			}
		}

		ui::InputLayer* InputLayer = nullptr;

		if (ObjBuildInfo.InputType == ui::InputType_Pad)
		{
			ui::InputPadParams Params;

			Params.Buttons = Buttons;

			uint8 RepeatMode = LayerSheet->GetUInt8("repeat", ObjBuildInfo.InputId);

			Params.bRepeat = RepeatMode != 0;
			Params.bLoop = LayerSheet->GetUInt8("loop", ObjBuildInfo.InputId);
			Params.bLoopRepeat = RepeatMode == 2;
			Params.bShift = LayerSheet->GetUInt8("shift", ObjBuildInfo.InputId) != 0;
			Params.SelectType = ui::PadSelectType(LayerSheet->GetUInt8("pad_select", ObjBuildInfo.InputId));
			Params.SelectTextId = LayerSheet->GetUInt16("select_text", ObjBuildInfo.InputId);
			Params.KeySort = LayerSheet->GetUInt8("key_sort", ObjBuildInfo.InputId);

			InputLayer = mm::New<ui::InputPad>(MM_TAG_ALLOC(ui::Mem_Proc), ObjHandle, Priority, Params);
		}
		else if (ObjBuildInfo.InputType == ui::InputType_Pointer)
		{
			ui::InputPointerParams Params;

			Params.Buttons = Buttons;
			Params.bSnap = LayerSheet->GetUInt8("snap", ObjBuildInfo.InputId) != 0;
			Params.Speed = LayerSheet->GetUInt16("pointer_speed", ObjBuildInfo.InputId);
			Params.SelectTextId = LayerSheet->GetUInt16("select_text", ObjBuildInfo.InputId);
			Params.KeySort = LayerSheet->GetUInt8("key_sort", ObjBuildInfo.InputId);

			InputLayer = mm::New<ui::InputPointer>(MM_TAG_ALLOC(ui::Mem_Proc), ObjHandle, Priority, Params);
		}

		if (not InputLayer)
		{
			continue;
		}

		InBuild.Params.Group->AttachInput(InBuild.ResourcePack->GetName(), InputLayer);

		if (ObjBuildInfo.bInputDisable)
		{
			if (ui::InputHandle InputHandle = ui::InputManager::Get().SearchInputHandle(ObjHandle))
			{
				ui::InputManager::Get().DisableInput(InputHandle);
			}
		}

		InputLayer->Release();
	}
}

void ui::ObjFactory::AddPreloadResource(ui::ObjBuildInfoType InType, const char* InName)
{
	for (const ui::ObjFactoryPreloadResource& PreloadResource : PreloadResources)
	{
		if (mm::String::Equals(PreloadResource.BuildInfo->GetName(), InName))
		{
			return;
		}
	}

	ui::BuildInfo* BuildInfo;

	switch (InType)
	{
		case ui::ObjBuildInfoType_Bdat:
			BuildInfo = mm::New<ui::BuildInfoBdat>(MM_TAG_ALLOC(fw::Mem_Proc), InName);
			break;
		case ui::ObjBuildInfoType_UIO:
			BuildInfo = mm::New<ui::BuildInfoUIO>(MM_TAG_ALLOC(fw::Mem_Proc), InName);
			break;
		default:
			return;
	}

	ui::ObjFactoryPreloadResource& PreloadResource = PreloadResources.Add();

	PreloadResource.BuildInfo = BuildInfo;
}

void ui::ObjFactory::RemovePreloadResource(const char* InName)
{
	for (auto Iter = PreloadResources.Iter(); Iter; ++Iter)
	{
		const ui::ObjFactoryPreloadResource& PreloadResource = *Iter;

		if (mm::String::Equals(PreloadResource.BuildInfo->GetName(), InName))
		{
			mm::Delete(fw::Mem_Proc, PreloadResource.BuildInfo);
			mm::Release(PreloadResource.ResourcePack);

			Iter.RemoveCurrent();

			break;
		}
	}
}

void ui::ObjFactory::ClearPreloadResources()
{
	for (const ui::ObjFactoryPreloadResource& PreloadResource : PreloadResources)
	{
		mm::Delete(fw::Mem_Proc, PreloadResource.BuildInfo);
		mm::Release(PreloadResource.ResourcePack);
	}

	PreloadResources.Clear();
}

bool ui::ObjFactory::IsLoading() const
{
	if (not Builds.IsEmpty())
	{
		return true;
	}

	for (const ui::ObjFactoryPreloadResource& PreloadResource : PreloadResources)
	{
		if (PreloadResource.ResourcePack and PreloadResource.ResourcePack->IsLoading())
		{
			return true;
		}
	}

	return false;
}

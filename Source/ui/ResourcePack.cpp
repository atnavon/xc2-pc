#include "ResourcePack.h"

#include "BuildInfo.h"
#include "Obj.h"
#include "Util.h"

#include "fw/CommonResource.h"
#include "fw/LocalizeResource.h"
#include "fw/RenderResource.h"

#include "grlib/ColorTarget.h"

#include "layer/AccManager.h"

#include "ml/SceneAccSystem.h"

#include "mm/InlineVector.h"

ui::ResourcePack::ResourcePack(const char* InName)
	: mm::RefObj(ui::Mem_Proc)
{
	Name = InName;
}

ui::ResourcePack::~ResourcePack()
{
	ReleaseCaptures();
	ReleaseRenderViews();
	ReleaseResources();
}

struct ResourceLoadInfo
{
	mm::Str128 Path;
	bool bOptional;
	bool bLocalize;
	bool bRenderResource;
};

struct RenderViewLoadInfo
{
	uint32 Width;
	uint32 Height;
	ui::Name Name;
};

struct CaptureLoadInfo
{
	uint32 Width;
	uint32 Height;
	ui::Name Name;
};

void ui::ResourcePack::Load(ui::BuildInfo* InBuildInfo, mm::MemHandle InMemHandle)
{
	MemHandle = InMemHandle;

	static mm::InlineVector<ResourceLoadInfo, 96> ResourceLoadInfos;
	static mm::InlineVector<RenderViewLoadInfo, 8> RenderViewLoadInfos;
	static mm::InlineVector<CaptureLoadInfo, 8> CaptureLoadInfos;

	ResourceLoadInfos.Clear();
	RenderViewLoadInfos.Clear();
	CaptureLoadInfos.Clear();

	uint32 ObjCount = InBuildInfo->GetObjCount();

	for (uint32 i = 0; i < ObjCount; ++i)
	{
		const ui::BuildInfoObj& ObjBuildInfo = InBuildInfo->GetObjBuildInfo(i);

		if (ObjBuildInfo.Resource)
		{
			mm::Str128 ResourcePath;

			switch (ObjBuildInfo.Type)
			{
				case ui::ObjType_Image:
				case ui::ObjType_Polygon:
				case ui::ObjType_ImageDataOnly:
				{
					ResourcePath = ui::Util::MakePathImage(ObjBuildInfo.Resource);

					if (ObjBuildInfo.bImageCapture and ObjBuildInfo.ImageCaptureWidth and ObjBuildInfo.ImageCaptureHeight)
					{
						CaptureLoadInfo& CaptureLoadInfo = CaptureLoadInfos.Add();

						CaptureLoadInfo.Width = ObjBuildInfo.ImageCaptureWidth;
						CaptureLoadInfo.Height = ObjBuildInfo.ImageCaptureHeight;
						CaptureLoadInfo.Name = ObjBuildInfo.Name;
					}

					break;
				}
				case ui::ObjType_Layout:
				case ui::ObjType_LayoutDataOnly:
				{
					ResourcePath = ui::Util::MakePathLayout(ObjBuildInfo.Resource);

					break;
				}
				case ui::ObjType_Screen:
				{
					ResourcePath = ui::Util::MakePathEnv(ObjBuildInfo.Resource);

					break;
				}
				case ui::ObjType_FontFamily:
				{
					ResourcePath = ui::Util::MakePathFontData(ObjBuildInfo.Resource);

					break;
				}
				case ui::ObjType_FontStyleSet:
				{
					ResourcePath = ui::Util::MakePathFontStyle(ObjBuildInfo.Resource);

					break;
				}
				case ui::ObjType_MSProj:
				{
					ResourcePath = ui::Util::MakePathMSProj(ObjBuildInfo.Resource);

					break;
				}
			}

			if (not ResourcePath.IsEmpty())
			{
				bool bDuplicate = false;

				for (const ResourceLoadInfo& ResourceLoadInfo : ResourceLoadInfos)
				{
					if (ResourceLoadInfo.Path.Equals(ResourcePath))
					{
						bDuplicate = true;

						break;
					}
				}

				if (not bDuplicate)
				{
					ResourceLoadInfo& ResourceLoadInfo = ResourceLoadInfos.Add();

					ResourceLoadInfo.Path = ResourcePath;
					ResourceLoadInfo.bOptional = ObjBuildInfo.bDLC;
					ResourceLoadInfo.bLocalize = ObjBuildInfo.bLocalize;
					ResourceLoadInfo.bRenderResource = true;
				}
			}
		}

		if (ObjBuildInfo.PolyParticleName)
		{
			mm::Str128 ResourcePath = ui::Util::MakePathParticle(ObjBuildInfo.PolyParticleName);
			bool bDuplicate = false;

			for (const ResourceLoadInfo& ResourceLoadInfo : ResourceLoadInfos)
			{
				if (ResourceLoadInfo.Path.Equals(ResourcePath))
				{
					bDuplicate = true;

					break;
				}
			}

			if (not bDuplicate)
			{
				ResourceLoadInfo& LoadInfo = ResourceLoadInfos.Add();

				LoadInfo.Path = ResourcePath;
				LoadInfo.bOptional = ObjBuildInfo.bDLC;
				LoadInfo.bLocalize = false;
				LoadInfo.bRenderResource = false;
			}
		}

		if (ObjBuildInfo.Type == ui::ObjType_Screen and not ObjBuildInfo.bScreenOnMemory)
		{
			layer::AccManager LayerManagerAcc;

			RenderViewLoadInfo& RenderViewLoadInfo = RenderViewLoadInfos.Add();

			RenderViewLoadInfo.Width = mm::Math::Trunc(ObjBuildInfo.ScreenWidth * LayerManagerAcc.GetRenderScale());
			RenderViewLoadInfo.Height = mm::Math::Trunc(ObjBuildInfo.ScreenHeight * LayerManagerAcc.GetRenderScale());
			RenderViewLoadInfo.Name = ObjBuildInfo.Name;
		}
	}

	if (not ResourceLoadInfos.IsEmpty())
	{
		ReleaseResources();

		ResourceInfos.Initialize(InMemHandle, ResourceLoadInfos.GetSize());

		for (const ResourceLoadInfo& ResourceLoadInfo : ResourceLoadInfos)
		{
			fw::CommonResource* Resource;

			if (ResourceLoadInfo.bRenderResource)
			{
				if (ResourceLoadInfo.bLocalize)
				{
					Resource = fw::LocalizeResource::Request(InMemHandle, ResourceLoadInfo.Path);
				}
				else
				{
					Resource = fw::RenderResource::Request(InMemHandle, ResourceLoadInfo.Path);
				}
			}
			else
			{
				Resource = fw::CommonResource::Request(InMemHandle, ResourceLoadInfo.Path);
			}

			if (Resource)
			{
				ui::ResourceInfo& ResourceInfo = ResourceInfos.Add();

				ResourceInfo.Resource <<= Resource;
				ResourceInfo.bOptional = ResourceLoadInfo.bOptional;
			}
		}
	}

	if (not RenderViewLoadInfos.IsEmpty())
	{
		ReleaseRenderViews();

		RenderViewInfos.Initialize(InMemHandle, RenderViewLoadInfos.GetSize());

		for (const RenderViewLoadInfo& RenderViewLoadInfo : RenderViewLoadInfos)
		{
			ui::RenderViewInfo& RenderViewInfo = RenderViewInfos.Add();

			RenderViewInfo.NameHash = RenderViewLoadInfo.Name.NameHash;
			RenderViewInfo.Width = RenderViewLoadInfo.Width;
			RenderViewInfo.Height = RenderViewLoadInfo.Height;
			RenderViewInfo.ViewIndex = RenderViewInfos.GetSize();
			RenderViewInfo.ColorTarget = nullptr;

			ml::DrRenderViewParams RenderViewParams;

			RenderViewParams.ViewIndex = RenderViewInfo.ViewIndex;
			RenderViewParams.Width = RenderViewInfo.Width;
			RenderViewParams.Height = RenderViewInfo.Height;
			RenderViewParams.ClearColor = mm::Col4::White;
			RenderViewParams.bClear = true;
			RenderViewParams.bOffscreenAlpha = false;
			RenderViewParams.bOverlay = false;

			ml::SceneAccSystem SceneAcc;

			RenderViewInfo.Handle = SceneAcc.AddRenderView(RenderViewParams);
		}
	}

	if (not CaptureLoadInfos.IsEmpty())
	{
		ReleaseCaptures();

		CaptureInfos.Initialize(InMemHandle, CaptureLoadInfos.GetSize());

		for (const CaptureLoadInfo& CaptureLoadInfo : CaptureLoadInfos)
		{
			ui::CaptureInfo& CaptureInfo = CaptureInfos.Add();

			CaptureInfo.NameHash = CaptureLoadInfo.Name.NameHash;
			CaptureInfo.Width = CaptureLoadInfo.Width;
			CaptureInfo.Height = CaptureLoadInfo.Height;
			CaptureInfo.ColorTarget = mm::New<grlib::ColorTarget>(MM_TAG_ALLOC(InMemHandle));
		}
	}
}

void ui::ResourcePack::Ready()
{
	for (auto Iter = ResourceInfos.Iter(); Iter; ++Iter)
	{
		ui::ResourceInfo& ResourceInfo = *Iter;

		if (ResourceInfo.bOptional and ResourceInfo.Resource->IsLoaded() and not ResourceInfo.Resource->GetAssetSize())
		{
			Iter.RemoveCurrent();
		}
	}

	for (ui::RenderViewInfo& RenderViewInfo : RenderViewInfos)
	{
		ml::SceneAccSystem SceneAcc;

		RenderViewInfo.ColorTarget = SceneAcc.GetRenderViewColorTarget(RenderViewInfo.ViewIndex);
	}
}

fw::CommonResource* ui::ResourcePack::SearchResource(const char* InPath)
{
	if (not IsValid())
	{
		return nullptr;
	}

	for (ui::ResourceInfo& ResourceInfo : ResourceInfos)
	{
		const char* AssetPath = ResourceInfo.Resource->GetAssetPath();

		if (ResourceInfo.Resource->IsLoaded() and mm::String::Equals(AssetPath, InPath))
		{
			return ResourceInfo.Resource;
		}
	}

	return nullptr;
}

const ui::RenderViewInfo* ui::ResourcePack::SearchRenderView(const ui::Name& InName)
{
	if (not IsValid())
	{
		return nullptr;
	}

	if (RenderViewInfos.IsEmpty())
	{
		return nullptr;
	}

	for (const ui::RenderViewInfo& RenderViewInfo : RenderViewInfos)
	{
		if (RenderViewInfo.NameHash == InName.NameHash)
		{
			return &RenderViewInfo;
		}
	}

	return nullptr;
}

const ui::CaptureInfo* ui::ResourcePack::SearchCapture(const ui::Name& InName)
{
	if (not IsValid())
	{
		return nullptr;
	}

	if (CaptureInfos.IsEmpty())
	{
		return nullptr;
	}

	for (const ui::CaptureInfo& CaptureInfo : CaptureInfos)
	{
		if (CaptureInfo.NameHash == InName.NameHash)
		{
			return &CaptureInfo;
		}
	}

	return nullptr;
}

void ui::ResourcePack::ReleaseResources()
{
	ResourceInfos.Finalize();
}

void ui::ResourcePack::ReleaseRenderViews()
{
	for (const ui::RenderViewInfo& RenderViewInfo : RenderViewInfos)
	{
		ml::SceneAccSystem SceneAcc;

		SceneAcc.RemoveRenderView(RenderViewInfo.ViewIndex);
	}

	RenderViewInfos.Finalize();
}

void ui::ResourcePack::ReleaseCaptures()
{
	for (const ui::CaptureInfo& CaptureInfo : CaptureInfos)
	{
		mm::Delete(MemHandle, CaptureInfo.ColorTarget);
	}

	CaptureInfos.Finalize();
}

bool ui::ResourcePack::IsLoading() const
{
	if (ResourceInfos.IsEmpty())
	{
		return false;
	}

	for (const ui::ResourceInfo& ResourceInfo : ResourceInfos)
	{
		if (not ResourceInfo.Resource->IsLoaded())
		{
			return true;
		}
	}

	for (const ui::RenderViewInfo& RenderViewInfo : RenderViewInfos)
	{
		ml::SceneAccSystem SceneAcc;

		if (not SceneAcc.IsRenderViewReady(RenderViewInfo.ViewIndex, RenderViewInfo.Handle))
		{
			return true;
		}
	}

	return false;
}

bool ui::ResourcePack::IsValid() const
{
	if (ResourceInfos.IsEmpty())
	{
		return false;
	}

	for (const ui::ResourceInfo& ResourceInfo : ResourceInfos)
	{
		if (ResourceInfo.Resource->IsLoaded())
		{
			if (not ResourceInfo.Resource->GetAssetSize())
			{
				return false;
			}
		}
	}

	return true;
}

const char* ui::ResourcePack::GetName() const
{
	return Name;
}

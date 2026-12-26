#pragma once

#include "ui.h"

#include "mm/InlineString.h"
#include "mm/RefObj.h"
#include "mm/Vector.h"

MM_NAMESPACE(ui)

struct ResourceInfo
{
	mm::Ref<fw::CommonResource> Resource;
	bool bOptional;
};

struct RenderViewInfo
{
	uint32 NameHash;
	uint32 Width;
	uint32 Height;
	uint8 ViewIndex;
	uint32 Handle;
	grlib::ColorTarget* ColorTarget;
};

struct CaptureInfo
{
	uint32 NameHash;
	uint32 Width;
	uint32 Height;
	grlib::ColorTarget* ColorTarget;
};

class ResourcePack : public mm::RefObj
{
public:
	explicit ResourcePack(const char* InName);
	virtual ~ResourcePack() override;
	void Load(ui::BuildInfo* InBuildInfo, mm::MemHandle InMemHandle);
	void Ready();
	fw::CommonResource* SearchResource(const char* InPath);
	const ui::RenderViewInfo* SearchRenderView(const ui::Name& InName);
	const ui::CaptureInfo* SearchCapture(const ui::Name& InName);
	void ReleaseResources();
	void ReleaseRenderViews();
	void ReleaseCaptures();
	bool IsLoading() const;
	bool IsValid() const;
	const char* GetName() const;

private:
	mm::Vector<ui::ResourceInfo> ResourceInfos;
	mm::Vector<ui::RenderViewInfo> RenderViewInfos;
	mm::Vector<ui::CaptureInfo> CaptureInfos;
	mm::MemHandle MemHandle;
	mm::Str32 Name;
};

MM_NAMESPACE_END()

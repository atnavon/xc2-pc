#pragma once

#include "ui.h"

#include "mm/InlineString.h"
#include "mm/IntrusiveList.h"
#include "mm/PtrSingleton.h"

MM_NAMESPACE(ui)

class StreamManager : public mm::PtrSingleton<ui::StreamManager>
{
public:
	StreamManager();
	virtual ~StreamManager() override;
	void Update();
	void CreateImage(ui::Name InName, ui::ObjHandle InLayoutObjHandle, const char* InFileName, ui::ObjHandle InMaskObjHandle);
	void CreateImage2(ui::Name InName, ui::ObjHandle InLayoutObjHandle, const char* InFileName, ui::ObjHandle InMaskObjHandle);
	void DeleteImage(ui::Name InName, ui::ObjHandle InLayoutObjHandle);
	void Start(uint32 InListHandle, ui::ObjHandle InObjHandle, uint32 InImageIndex);
	uint32 RegisterList(const bdat::Sheet* InSheet);
	uint32 GetListImageCount(uint32 InListHandle) const;

private:
	mm::Ref<fw::CommonResource> FallbackResource;
	mm::IntrusiveList<ui::StreamImageList> Lists;
	mm::IntrusiveList<ui::StreamImage> Images;
	mm::IntrusiveList<ui::StreamDynamicImage> DynamicImages;
};

struct StreamImageList
{
	MM_INTRUSIVE_LIST_OBJ(ui::StreamImageList);
	uint32 Handle = 0;
	const bdat::Sheet* Sheet = nullptr;
};

struct StreamImage
{
	MM_INTRUSIVE_LIST_OBJ(ui::StreamImage);
	ui::ObjHandle ObjHandle;
	fw::CommonResource* Resource = nullptr;
};

struct StreamDynamicImage
{
	MM_INTRUSIVE_LIST_OBJ(ui::StreamDynamicImage);
	mm::Str32 ObjName;
	uint32 ObjNameHash = 0;
	ui::ObjHandle LayoutObjHandle;
	ui::ObjHandle MaskObjHandle;
	fw::CommonResource* Resource;
	fw::CommonResource* StreamingResource;
	bool bStreaming = false;
};

MM_NAMESPACE_END()

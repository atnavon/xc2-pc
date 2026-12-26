#pragma once

#include "ml.h"

#include "mm/Bitmap.h"

MM_NAMESPACE(ml)

enum DrMdoZSortLayer : uint32
{
	DrMdoZSortLayer_LateAlphaFront = 0,
	DrMdoZSortLayer_LateAlphaBack = 3,
	DrMdoZSortLayer_WorldFront = 4,
	DrMdoZSortLayer_WorldBack = 505,
	DrMdoZSortLayer_EarlyAlphaFront = 506,
	DrMdoZSortLayer_EarlyAlphaBack = 509,
	DrMdoZSortLayer_CloudFront = 510,
	DrMdoZSortLayer_CloudBack = 511,
	DrMdoZSortLayer_COUNT,
};

class DrMdoZSortManager : public mm::NoCopy
{
public:
	explicit DrMdoZSortManager(ml::DrManager* InDrawManager);
	~DrMdoZSortManager();
	void BeginUpdateView();
	void EndUpdateView();
	void SetupRender();
	void RenderDepthPrepass();
	void RenderThicknessFirst();
	void RenderThicknessSecond();
	void RenderOpacity();
	void RenderGBufferLast();
	void RenderRefraction();
	void RenderAlpha();
	void RenderSpAlpha();
	void AddObj(ml::DrMdoZSortObj* InSortObj, uint32 InLayer);
	void AddObjWorldFront(ml::DrMdoZSortObj* InSortObj);
	void AddObjWorldBack(ml::DrMdoZSortObj* InSortObj);
	void AddObjWorld(ml::DrMdoZSortObj* InSortObj, const mm::Vec3& InPosition);
	void AddObjEarlyAlpha(ml::DrMdoZSortObj* InSortObj, const mm::Vec3& InPosition);
	void AddObjLateAlpha(ml::DrMdoZSortObj* InSortObj, const mm::Vec3& InPosition);
	void AddObjCloudBack(ml::DrMdoZSortObj* InSortObj);
	void AddObjSeamEnv(ml::DrMdoZSortObj* InSortObj);

private:
	ml::DrManager* DrawManager = nullptr;
	mm::Vec3 CameraPos = mm::Vec3::Zero;
	float DepthRange = 300;
	float DepthExponent = 0.8f;
	ml::DrMdoZSortObj* SeamEnvSortObj = nullptr;
	ml::DrMdoZSortObj* RenderListHead = nullptr;
	ml::DrMdoZSortObj* RenderListTail = nullptr;
	ml::DrMdoZSortObj** LayerHeads = nullptr;
	ml::DrMdoZSortObj** LayerTails = nullptr;
	mm::Bitmap32 LayersBitmap;
	void* WorkBuffer = nullptr;
};

MM_NAMESPACE_END()

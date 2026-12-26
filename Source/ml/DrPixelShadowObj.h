#pragma once

#include "ml.h"

#include "grlib/Buffer2.h"

#include "mm/IntrusiveList.h"

MM_NAMESPACE(ml)

enum DrPixelShadowObjFlag : uint8
{
	DrPixelShadowObjFlag_Render,
	DrPixelShadowObjFlag_CharShadow,
	DrPixelShadowObjFlag_Active,
	DrPixelShadowObjFlag_COUNT,
};

MM_ENUM_BITMAP(DrPixelShadowObjFlag, DrPixelShadowObjFlags);

enum DrPixelShadowType : uint32
{
	DrPixelShadowType_Directional,
};

class DrPixelShadowObj : public mm::NoCopy
{
public:
	explicit DrPixelShadowObj(ml::DrManager* InDrawManager, ml::DrPixelShadowType InType, ml::DrLightObj* InLightObj);
	virtual ~DrPixelShadowObj();
	virtual void BeginUpdateView();
	virtual void EndUpdateView();
	virtual bool ClipTest(const mm::Vec3& InCenter, float InRadius) const;
	void SetSharedTarget(ml::DrPixelShadowSharedTarget* InTarget);
	void RenderReset();
	void RenderBegin();
	bool RenderEnd();
	bool IsRender() const;
	bool IsCharShadow() const;
	ml::DrPixelShadowType GetType() const;
	ml::DrLightObj* GetLightObj() const;
	ml::DrPixelShadowSharedTarget* GetSharedTarget() const;
	grlib::Buffer2* GetUniformBlock();
	const mm::Mat44& GetViewProjMatrix() const;
	const mm::Mat44& GetShadowTextureMatrix() const;

protected:
	MM_INTRUSIVE_LIST_OBJ(ml::DrPixelShadowObj);
	ml::DrManager* DrawManager = nullptr;
	ml::DrPixelShadowType Type = ml::DrPixelShadowType_Directional;
	ml::DrPixelShadowObjFlags Flags;
	ml::DrLightObj* LightObj = nullptr;
	grlib::Buffer2 UniformBlock;
	ml::DrPixelShadowSharedTarget* SharedTarget = nullptr;
	mm::Mat44 LightViewMatrix = mm::Mat44::Identity;
	mm::Mat44 LightProjMatrix = mm::Mat44::Identity;
	mm::Mat44 LightViewProjMatrix = mm::Mat44::Identity;
	mm::Mat44 ShadowTextureMatrix = mm::Mat44::Identity;
};

MM_NAMESPACE_END()

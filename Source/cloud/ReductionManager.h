#pragma once

#include "cloud.h"

#include "grlib/Buffer1.h"
#include "grlib/Buffer2.h"
#include "grlib/ColorTarget.h"
#include "grlib/DepthStencilTarget.h"
#include "grlib/OcclusionQuery.h"

MM_NAMESPACE(cloud)

class ReductionManager : public mm::NoCopy
{
public:
	ReductionManager();
	~ReductionManager();
	void UpdateTargets();
	void UpdateUniforms();
	void Render();
	void RenderDepth();
	void RenderStencil();
	void RenderOcclusion(bool bInRenderPlane, bool bInRenderModel);
	void RenderUpscale(grlib::Texture* InTexture);
	grlib::DepthStencilTarget* GetDepthTarget();
	grlib::DepthStencilTarget* GetDownDepthTarget();
	grlib::ColorTarget* GetSkyTarget();
	grlib::ColorTarget* GetPlaneTarget();
	grlib::ColorTarget* GetPlaneDepthTarget();
	grlib::ColorTarget* GetPlaneBlurTarget();
	grlib::ColorTarget* GetPlaneMaskTarget();
	grlib::ColorTarget* GetModelTarget();
	grlib::ColorTarget* GetUpscaleTarget();
	grlib::ColorTarget* GetPlaneCopyTarget();
	grlib::ColorTarget* GetPlaneDepthCopyTarget();
	grlib::ColorTarget* GetPlaneMaskCopyTarget();
	grlib::ColorTarget* GetModelCopyTarget();
	grlib::OcclusionQuery* GetSkyOcclusionQuery();
	grlib::OcclusionQuery* GetPlaneOcclusionQuery();
	grlib::OcclusionQuery* GetPlaneSideOcclusionQuery();
	grlib::OcclusionQuery* GetModelOcclusionQuery();

private:
	grlib::DepthStencilTarget DepthTarget;
	grlib::DepthStencilTarget DownDepthTarget;
	grlib::ColorTarget SkyTarget;
	grlib::ColorTarget PlaneTarget;
	grlib::ColorTarget PlaneDepthTarget;
	grlib::ColorTarget PlaneBlurTarget;
	grlib::ColorTarget PlaneMaskTarget;
	grlib::ColorTarget ModelTarget;
	grlib::ColorTarget UpscaleTarget;
	grlib::ColorTarget PlaneCopyTarget;
	grlib::ColorTarget PlaneDepthCopyTarget;
	grlib::ColorTarget PlaneMaskCopyTarget;
	grlib::ColorTarget ModelCopyTarget;
	grlib::OcclusionQuery SkyOcclusionQuery;
	grlib::OcclusionQuery PlaneOcclusionQuery;
	grlib::OcclusionQuery PlaneSideOcclusionQuery;
	grlib::OcclusionQuery ModelOcclusionQuery;
	grlib::Buffer2 DownDepthUniformBlock;
	uint16 TargetWidth = NO_INDEX;
	uint16 TargetHeight = NO_INDEX;
};

MM_NAMESPACE_END()

#pragma once

#include "ml.h"

#include "DrPixelPostObj.h"

MM_NAMESPACE(ml)

enum DrPixelPostObjTSSAOFlag : uint8
{
	DrPixelPostObjTSSAOFlag_ClearHistory = 1,
	DrPixelPostObjTSSAOFlag_COUNT,
};

MM_ENUM_BITMAP(DrPixelPostObjTSSAOFlag, DrPixelPostObjTSSAOFlags);

class DrPixelPostObjTSSAO : public ml::DrPixelPostObj
{
public:
	explicit DrPixelPostObjTSSAO(ml::DrManager* InDrawManager, ml::DrPixelManager* InPixelManager, ml::DrPixelPostManager* InPixelPostManager);
	~DrPixelPostObjTSSAO();
	void InitializeTargets(ml::DrViewResizeState InState);
	void Update();
	void Render();
	void RenderQuarterNormals();
	void RenderSSAO();
	void RenderContinuityDilate();
	void RenderBlur(grlib::ColorTarget* InColorTarget, float InStrength);
	void RenderBlur(uint32 InAxis, float InStrength, grlib::ColorTarget* InInputTarget, grlib::ColorTarget* InOutputTarget, bool bInBranchless);
	void RenderTemporal();
	void RenderUpscale();
	void RenderDebug();
	grlib::Texture* GetAOTexture();

private:
	ml::DrPixelPostObjTSSAOFlags Flags;
	grlib::ColorTarget* NormalsQuarterTarget = nullptr;
	grlib::ColorTarget* AOTarget = nullptr;
	grlib::ColorTarget* BlurTarget = nullptr;
	grlib::ColorTarget* SimilarityTarget = nullptr;
	grlib::ColorTarget* ContinuityTarget = nullptr;
	grlib::ColorTarget* DilatedContinuityTarget = nullptr;
	grlib::ColorTarget* UpscaleTarget = nullptr;
	grlib::ColorTarget* AOTemporalTarget_Dbl[2] = {};
	grlib::ColorTarget* SimilarityTemporalTarget_Dbl[2] = {};
};

MM_NAMESPACE_END()

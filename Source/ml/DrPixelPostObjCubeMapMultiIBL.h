#pragma once

#include "ml.h"

#include "DrPixelPostObj.h"

#include "mm/InlineQueue.h"

MM_NAMESPACE(ml)

static constexpr uint32 MULTI_IBL_REQ_MAX = 3;

enum DrShdMultiIBLRequestState : uint8
{
	DrShdMultiIBLRequestState_None,
	DrShdMultiIBLRequestState_Queue,
	DrShdMultiIBLRequestState_Completed,
	DrShdMultiIBLRequestState_Canceled,
};

struct DrShdMultiIBLRequest
{
	ml::DrLightObjGlobalIBL* LightObj = nullptr;
	uint32 LayerIndex;
	mm::Mat44* SHMatrices = nullptr;
	ml::DrShdMultiIBLRequestState* StatePtr = nullptr;
};

class DrPixelPostObjCubeMapMultiIBL : public ml::DrPixelPostObj
{
public:
	explicit DrPixelPostObjCubeMapMultiIBL(ml::DrManager* InDrawManager, ml::DrPixelManager* InPixelManager, ml::DrPixelPostManager* InPixelPostManager);
	~DrPixelPostObjCubeMapMultiIBL();
	void Render();
	bool AddRequest(ml::DrLightObjGlobalIBL* InLightObj, uint32 InLayerIndex, mm::Mat44* InSHMatrices, ml::DrShdMultiIBLRequestState* InStatePtr);
	void CancelRequest(ml::DrLightObjGlobalIBL* InLightObj);
	void RelightCubeMap(const ml::DrShdMultiIBLRequest& InRequest);
	void GenerateSHMatrices(const ml::DrShdMultiIBLRequest& InRequest);
	mm::Mat44 GetCubeFaceMatrix(grlib::CubeFace InFace) const;
	grlib::Texture* GetCubeTexture() const;

private:
	grlib::ColorTarget* CubeTarget = nullptr;
	mm::InlineQueue<ml::DrShdMultiIBLRequest, 30> Requests;
};

MM_NAMESPACE_END()

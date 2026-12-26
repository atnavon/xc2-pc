#pragma once

#include "ml.h"

#include "mm/IntrusiveList.h"

MM_NAMESPACE(ml)

class DrOccQueryManager : public mm::NoCopy
{
public:
	explicit DrOccQueryManager(ml::DrManager* InDrawManager, ml::DrPixelManager* InPixelManager);
	~DrOccQueryManager();
	void Begin();
	void End();
	void Update();
	ml::DrOccQueryObj* CreateQuery();
	void RenderBox(ml::DrOccQueryObjGroup* InQueryGroup, const mm::Vec3& InCenter, const mm::Vec3& InSize);
	void RenderBoxesWithRef(ml::DrOccQueryObjGroup* InQueryGroup, uint32 InItemCount, const mm::Mat44* InWorldViewProjMatrices, const mm::Bitmap32& InEnableBitmap);

private:
	ml::DrManager* DrawManager = nullptr;
	ml::DrPixelManager* PixelManager = nullptr;
	ml::DrShdDataManager* ShaderDataManager = nullptr;
	mm::IntrusiveList<ml::DrOccQueryObj> FreeQueryList;
	mm::IntrusiveList<ml::DrOccQueryObj> ActiveQueryList;
	ml::DrShdDataShader* Shader = nullptr;
	uint32 TypeDeclarationIndex = NO_INDEX;
	uint32 ActiveRenderType = 0;
	uint32 UniformBlockLocation = NO_INDEX;
	ml::DrOccQueryObj* Queries = nullptr;
	uint32 QueryCount = 0;
	void* WorkBuffer = nullptr;
};

MM_NAMESPACE_END()

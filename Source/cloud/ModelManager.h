#pragma once

#include "cloud.h"

#include "grlib/Buffer2.h"

#include "mm/IntrusiveList.h"

MM_NAMESPACE(cloud)

class ModelManager : public mm::NoCopy
{
public:
	ModelManager();
	~ModelManager();
	void Update();
	void RenderFirst();
	void RenderLast();
	void UpdateModelUniform();
	void UpdateColorUniform();
	void AddModel(cloud::Model* InModel);
	void RemoveModel(cloud::Model* InModel);
	void RenderOcclusion();
	void RenderBuffer();
	void RenderUpscale();
	void RenderOutput();

private:
	mm::IntrusiveList<cloud::Model> Models;
	grlib::Buffer2 ModelUniformBlock;
	grlib::Buffer2 ColorUniformBlock;
};

MM_NAMESPACE_END()

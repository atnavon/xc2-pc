#pragma once

#include "cloud.h"

#include "grlib/Buffer2.h"

#include "mm/IntrusiveList.h"

MM_NAMESPACE(cloud)

class Model
{
public:
	Model();
	~Model();
	void Initialize(cloud::ModelData* InModelData, const void* InBinBase, const cloud::bin::Model* InBinPart);
	void Update(const mm::Vec3& InScrollVector);
	void UpdateUniform(const mm::Vec3& InScrollPos1, const mm::Vec3& InScrollPos2);
	void Render();
	bool IsDisp() const;
	uint8 GetNoiseMode() const;
	uint8 GetRenderMode() const;
	grlib::Buffer2* GetUniformBlock();

private:
	MM_INTRUSIVE_LIST_OBJ(cloud::Model);
	cloud::ModelData* ModelData = nullptr;
	const cloud::bin::Model* BinPart = nullptr;
	uint16 MeshIndex = NO_INDEX;
	mm::Vec3 ScrollPos1 = mm::Vec3::Zero;
	mm::Vec3 ScrollPos2 = mm::Vec3::Zero;
	grlib::Buffer2 UniformBlock;
	const char* Name = nullptr;
};

MM_NAMESPACE_END()

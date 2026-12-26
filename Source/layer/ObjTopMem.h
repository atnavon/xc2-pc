#pragma once

#include "layer.h"

#include "Obj.h"
#include "SortObj.h"

#include "grlib/Buffer1.h"
#include "grlib/Buffer2.h"
#include "grlib/ColorTarget.h"

MM_NAMESPACE(layer)

enum MemObjFlag : uint8
{
	MemObjFlag_NeedsInit,
	MemObjFlag_Render,
	MemObjFlag_COUNT,
};

MM_ENUM_BITMAP(MemObjFlag, MemObjFlags);

class ObjTopMem : public layer::Obj
{
public:
	explicit ObjTopMem(uint32 InMemWidth, uint32 InMemHeight);
	virtual ~ObjTopMem() override;
	virtual void InitResources() override;
	virtual void Render() override;
	virtual void UpdateParams(layer::View* InView, const layer::Matrix& InMatrix, const layer::Color& InColor) override;
	virtual void AddRenderList(layer::SortManager& InSortManager, bool bInAllow3D) override;
	void Initialize();
	void SetRender(bool bInEnable);
	uint32 GetMemWidth();
	uint32 GetMemHeight();
	void* GetMemBuffer();
	void FlushMemBuffer();
	grlib::Texture* GetTexture();

private:
	uint32 MemWidth = 0;
	uint32 MemHeight = 0;
	layer::MemObjFlags MemObjFlags;
	layer::SortObj SortObj;
	layer::View* View = nullptr;
	grlib::ColorTarget ColorTarget;
	grlib::Buffer1 MemParamsUniformBlock;
	grlib::Buffer2 ParamsUniformBlock;
	grlib::Buffer1 DataStorageBuffer_Dbl[2];
	grlib::Buffer1 SkipStorageBuffer_Dbl[2];
};

MM_NAMESPACE_END()

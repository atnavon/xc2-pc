#pragma once

#include "ui.h"

#include "BuildInfo.h"

#include "mm/FixedArray.h"

MM_NAMESPACE(ui)

class BuildInfoUIO : public ui::BuildInfo
{
public:
	explicit BuildInfoUIO(const char* InFileName);
	virtual ~BuildInfoUIO() override;
	virtual void Update() override;
	virtual bool IsReady() const override;
	virtual bool IsValid() const override;
	virtual uint32 GetObjCount() const override;
	virtual ui::BuildInfoObj GetObjBuildInfo(uint32 InIndex) const override;
	virtual const char* GetName() const override;
	void SetupObj(uint32 InIndex, ui::BuildData* InBuildData);

private:
	const char* FileName = nullptr;
	mm::Ref<fw::CommonResource> Resource;
	mm::FixedArray<ui::BuildInfoObj> ObjBuildInfos;
};

MM_NAMESPACE_END()

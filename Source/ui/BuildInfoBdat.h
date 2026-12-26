#pragma once

#include "ui.h"

#include "BuildInfo.h"

MM_NAMESPACE(ui)

class BuildInfoBdat : public ui::BuildInfo
{
public:
	explicit BuildInfoBdat(const char* InSheetName);
	virtual ~BuildInfoBdat() override;
	virtual uint32 GetObjCount() const override;
	virtual ui::BuildInfoObj GetObjBuildInfo(uint32 InIndex) const override;
	virtual const char* GetName() const override;

private:
	const char* SheetName = nullptr;
};

MM_NAMESPACE_END()

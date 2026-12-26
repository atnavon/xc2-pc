#pragma once

#include "gf.h"

#include "GfMenuAdapter.h"
#include "GfMenuFieldSkillList.h"

#include "mm/Function.h"
#include "mm/RTTI.h"

MM_NAMESPACE(gf)

enum GfMenuFieldSkillAdapterMode : uint32
{
	GfMenuFieldSkillAdapterMode_Text_Name,
	GfMenuFieldSkillAdapterMode_Num_Level,
};

class IGfMenuFieldSkillConverter
{
public:
	MM_RTTI(IGfMenuFieldSkillConverter);

	virtual ~IGfMenuFieldSkillConverter() = default;
	virtual void GetFieldSkillInfo(GfMenuFieldSkillInfo& OutFieldSkillInfo) = 0;
};

class GfMenuFieldSkillAdapter : public GfMenuAdapter
{
public:
	static GfMenuFieldSkillAdapter* Create(ui::ObjHandle InObjHandle, GfMenuFieldSkillAdapterMode InMode, const GfMenuFieldSkillInfo& InFieldSkillInfo);
	static GfMenuFieldSkillAdapter* CreateFromConverter(ui::ObjHandle InObjHandle, GfMenuFieldSkillAdapterMode InMode, IGfMenuFieldSkillConverter* InConverter);
	static GfMenuFieldSkillAdapter* CreateFromList(ui::ObjHandle InObjHandle, GfMenuFieldSkillAdapterMode InMode, GfMenuFieldSkillList* InList, uint32 InIndex);
	static GfMenuFieldSkillAdapter* CreateFromReference(ui::ObjHandle InObjHandle, GfMenuFieldSkillAdapterMode InMode, GfMenuReferenceFieldSkill* InFieldSkillRef);

	explicit GfMenuFieldSkillAdapter(ui::ObjPlugin* InPlugin);
	virtual ~GfMenuFieldSkillAdapter() override;
	virtual void Update(const fw::UpdateInfo& InUpdateInfo) override;
	bool Update_Text_Name();
	bool Update_Num_Level();

private:
	GfMenuFieldSkillInfo FieldSkillInfo;
	IGfMenuFieldSkillConverter* Converter = nullptr;
	mm::Delegate<bool()> Callback;
};

MM_NAMESPACE_END()

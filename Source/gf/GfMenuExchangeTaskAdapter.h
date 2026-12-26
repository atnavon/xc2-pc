#pragma once

#include "gf.h"

#include "GfMenuAdapter.h"

#include "mm/Function.h"
#include "mm/RTTI.h"

MM_NAMESPACE(gf)

enum GfMenuExchangeTaskAdapterMode : uint32
{
	GfMenuExchangeTaskAdapterMode_Text_Name,
};

class IGfMenuExchangeTaskConverter
{
public:
	MM_RTTI(IGfMenuExchangeTaskConverter);

	virtual ~IGfMenuExchangeTaskConverter() = default;
	virtual uint32 GetTaskId() = 0;
};

class GfMenuExchangeTaskAdapter : public GfMenuAdapter
{
public:
	static GfMenuExchangeTaskAdapter* Create(ui::ObjHandle InObjHandle, GfMenuExchangeTaskAdapterMode InMode, uint32 InTaskId, bool bInAutoUpdate);
	static GfMenuExchangeTaskAdapter* CreateFromConverter(ui::ObjHandle InObjHandle, GfMenuExchangeTaskAdapterMode InMode, IGfMenuExchangeTaskConverter* InConverter, bool bInAutoUpdate);
	static GfMenuExchangeTaskAdapter* CreateFromList(ui::ObjHandle InObjHandle, GfMenuExchangeTaskAdapterMode InMode, GfMenuIdList* InList, uint32 InIndex, bool bInAutoUpdate);

	explicit GfMenuExchangeTaskAdapter(ui::ObjPlugin* InPlugin, bool bInAutoUpdate);
	virtual ~GfMenuExchangeTaskAdapter() override;
	virtual void Update(const fw::UpdateInfo& InUpdateInfo) override;
	bool Update_Text_Name();

private:
	uint32 TaskId = 0;
	IGfMenuExchangeTaskConverter* Converter = nullptr;
	mm::Delegate<bool()> Callback;
};

MM_NAMESPACE_END()

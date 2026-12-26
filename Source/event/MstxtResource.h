#pragma once

#include "event.h"

#include "IResourceListener.h"

#include "mm/InlineString.h"

MM_NAMESPACE(event)

enum MstxtResourceFlag : uint8
{
	MstxtResourceFlag_Loading,
	MstxtResourceFlag_Loaded,
	MstxtResourceFlag_Registered,
	MstxtResourceFlag_COUNT,
};

MM_ENUM_BITMAP(MstxtResourceFlag, MstxtResourceFlags);

class MstxtResource : public IResourceListener
{
public:
	explicit MstxtResource(const char* InName);
	virtual ~MstxtResource() override;
	virtual void IResourceListener_OnNotify(const event::ResourceNotifyParams& InParams) override;
	void RegisterBdat();
	void UnregisterBdat();
	bool IsLoading() const;
	bool IsLoaded() const;
	const char* GetName() const;
	const bdat::Sheet* GetSheet() const;
	uint32 GetTextId(const char* InLabel) const;
	const char* GetText(const char* InLabel) const;

private:
	event::MstxtResourceFlags Flags;
	mm::Str32 Name;
	mm::Str32 SheetName;
};

MM_NAMESPACE_END()

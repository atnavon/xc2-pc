#pragma once

#include "wnd.h"

#include "CompoundWind.h"
#include "Object.h"

MM_NAMESPACE(wnd)

struct AreaWindParams : wnd::ObjectParams
{
	const wnd::ResCompoundWind* ResCompoundWind = nullptr;
	float BlendDuration = 0.5f;
};

class AreaWind : public wnd::Object, public wnd::CompoundWind
{
public:
	explicit AreaWind(mm::MemHandle InMemHandle, const wnd::AreaWindParams& InParams);
	virtual ~AreaWind() override;
	float GetBlendDuration() const;

private:
	MM_INTRUSIVE_LIST_OBJ_CHILD(wnd::AreaWind);
	float BlendDuration = 0.0f;
};

MM_NAMESPACE_END()

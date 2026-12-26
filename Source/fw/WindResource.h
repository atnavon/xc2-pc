#pragma once

#include "fw.h"

#include "mm/RefObj.h"

#include "wnd/ResWind.h"

MM_NAMESPACE(fw)

class WindResource : public mm::RefObj
{
public:
	explicit WindResource(mm::MemHandle InMemHandle);
	virtual ~WindResource() override;
	void SetAABB(const mm::Vec3& InMin, const mm::Vec3& InMax);
	const wnd::ResWind* GetResWind() const;

private:
	wnd::ResWind ResWind;
};

MM_NAMESPACE_END()

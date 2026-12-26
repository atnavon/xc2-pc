#pragma once

#include "gmk.h"

#include "ObjAntiBladeArea.h"

#include "mm/PtrSingleton.h"
#include "mm/Vector.h"

MM_NAMESPACE(gmk)

class AntiBladeAreaManager : public mm::PtrSingleton<gmk::AntiBladeAreaManager>
{
public:
	AntiBladeAreaManager();
	virtual ~AntiBladeAreaManager() override;
	void Dispose();
	void AddObj(gmk::ObjAntiBladeArea* InObj);
	void RemoveObj(gmk::ObjAntiBladeArea* InObj);
	gmk::ObjAntiBladeArea* GetActiveObj() const;

private:
	mm::Vector<gmk::ObjAntiBladeArea*> Objects;
};

MM_NAMESPACE_END()

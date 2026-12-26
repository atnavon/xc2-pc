#pragma once

#include "gmk.h"

#include "Se.h"

#include "mm/IntrusiveList.h"
#include "mm/PtrSingleton.h"

MM_NAMESPACE(gmk)

class SeManager : public mm::PtrSingleton<gmk::SeManager>
{
public:
	SeManager();
	virtual ~SeManager() override;
	void Update(float InDeltaTime);
	void AddActiveSe(gmk::Se* InSe);
	void RemoveActiveSe(gmk::Se* InSe);

private:
	mm::IntrusiveList<gmk::Se> ActiveSe;
};

MM_NAMESPACE_END()

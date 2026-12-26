#pragma once

#include "fw.h"

#include "mm/InlineVector.h"
#include "mm/PtrSingleton.h"

MM_NAMESPACE(fw)

class ManagerRegistry : public mm::PtrSingleton<fw::ManagerRegistry>
{
public:
	bool Initialize();
	bool Finalize();
	void Register(fw::Manager* InManager);
	void Unregister(fw::Manager* InManager);

private:
	mm::InlineVector<fw::Manager*, 256> Managers;
};

MM_NAMESPACE_END()

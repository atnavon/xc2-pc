#include "mm.h"

#include "CallStackManager.h"
#include "MemManager.h"
#include "Threading.h"

void mm::Initialize()
{
	mm::Time::Initialize();
	mm::Threading::Initialize();
	mm::CallStackManager::Initialize();
	mm::MemManager::Initialize();
}

#include "GfScriptPluginWait.h"

#include "ml/WorkCpu.h"

#include "vm/Script.h"

static void Frame(vm::Thread* InThread)
{
	float Duration = vm::ArgIntGet(InThread, 1);

	if (vm::WorkIndexGet(InThread) == 0)
	{
		vm::WorkValueSet(InThread, 0, mm::BitCast<uint32>(Duration));
		vm::WorkIndexSet(InThread, 1);
	}
	else
	{
		float Remaining = mm::BitCast<float>(vm::WorkValueGet(InThread, 0)) - ml::TimeToFrame(ml::WorkCpu::GetFrameElapsedTime());

		vm::WorkValueSet(InThread, 0, mm::BitCast<uint32>(Remaining));

		if (Remaining <= MM_SMALL_FLOAT)
		{
			return;
		}
	}

	vm::WaitModeSet(InThread);
}

static vm::PluginFunction Functions[] =
{
	{ "frame", Frame },
	{ nullptr, nullptr },
};

void gf::GfRegisterPluginWait()
{
	vm::PluginRegister("wait", Functions);
}

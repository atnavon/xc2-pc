#include "CallStackManager.h"

#include "PackedBufferBuilder.h"
#include "PlatformWindows.h"

#include <Dbghelp.h>

static constexpr uint32 BACKTRACE_SIZE_MAX = 35;

void mm::CallStackManager::Initialize()
{
#if MM_DEBUG
	ProcessHandle = ::GetCurrentProcess();

	::SymInitialize(ProcessHandle, nullptr, true);
	::SymSetOptions(SYMOPT_LOAD_LINES);
#endif
}

void mm::CallStackManager::Finalize()
{
#if MM_DEBUG
	::SymCleanup(ProcessHandle);
#endif
}

mm::CallStack* mm::CallStackManager::Alloc(uint32 InSkipFrameCount)
{
#if MM_DEBUG
	void* Backtrace[BACKTRACE_SIZE_MAX];
	::DWORD BacktraceHash = 0;

	uint32 FrameCount = ::RtlCaptureStackBackTrace(InSkipFrameCount + 2, BACKTRACE_SIZE_MAX, Backtrace, &BacktraceHash);

	if (not FrameCount)
	{
		return nullptr;
	}

	mm::PackedBufferBuilder Builder;

	Builder.Reserve<mm::CallStack>();
	Builder.Reserve<uint64>(FrameCount);

	void* WorkBuffer = ::malloc(Builder.GetSize());

	Builder.SetBuffer(WorkBuffer);

	mm::CallStack* CallStack = Builder.Add<mm::CallStack>();

	MM_ASSERT(CallStack == WorkBuffer);

	CallStack->Frames = Builder.AddMany<uint64>(FrameCount);
	CallStack->FrameCount = FrameCount;

	mm::Mem::Copy(CallStack->Frames, Backtrace, CallStack->FrameCount * sizeof(uint64));

	return CallStack;
#else
	return nullptr;
#endif
}

void mm::CallStackManager::Free(mm::CallStack* InCallStack)
{
#if MM_DEBUG
	if (not InCallStack)
	{
		return;
	}

	::free(InCallStack);
#endif
}

void mm::CallStackManager::Dump(mm::CallStack* InCallStack)
{
#if MM_DEBUG
	if (not InCallStack)
	{
		return;
	}

	uint8 SymbolBuffer[sizeof(::IMAGEHLP_SYMBOL64) + 128] = {};

	for (uint32 i = 0; i < InCallStack->FrameCount; ++i)
	{
		::IMAGEHLP_SYMBOL64& Symbol = *mm::PtrCast<::IMAGEHLP_SYMBOL64>(SymbolBuffer);
		Symbol.SizeOfStruct = sizeof(::IMAGEHLP_SYMBOL64);
		Symbol.MaxNameLength = 127;

		if (not ::SymGetSymFromAddr64(ProcessHandle, InCallStack->Frames[i], nullptr, &Symbol))
		{
			mm::String::Copy(Symbol.Name, Symbol.MaxNameLength, "???");
		}

		::DWORD Displacement;
		::IMAGEHLP_LINE64 Line = {};

		Line.SizeOfStruct = sizeof(::IMAGEHLP_LINE64);

		::SymGetLineFromAddr64(ProcessHandle, InCallStack->Frames[i], &Displacement, &Line);

		mm::Log::Info("CallStack", "%s (%s:%d)", Symbol.Name, Line.FileName, Line.LineNumber);
	}
#endif
}

void mm::CallStackManager::Dump()
{
	mm::CallStack* CallStack = Alloc(1);

	Dump(CallStack);
	Free(CallStack);
}

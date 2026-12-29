#include "ml/App.h"
#include "ml/DeviceFile.h"
#include "ml/WorkCpu.h"
#include "ml/WorkRootState.h"
#include "ml/WorkUtil.h"

#include "mm/CallStackManager.h"
#include "mm/MemManager.h"
#include "mm/PlatformWindows.h"

#include "tl/TitleApp.h"

#include <DbgHelp.h>
#include <shlobj_core.h>
#include <Shlwapi.h>
#include <Windows.h>

#pragma comment(lib, "dbghelp.lib")
#pragma comment(lib, "shlwapi.lib")

static const char* GetExceptionName(::DWORD InCode)
{
	switch (InCode)
	{
		case EXCEPTION_ACCESS_VIOLATION:
			return "Access violation";
		case EXCEPTION_BREAKPOINT:
			return "Breakpoint";
		case EXCEPTION_ILLEGAL_INSTRUCTION:
			return "Illegal instruction";
		case EXCEPTION_IN_PAGE_ERROR:
			return "In page error";
		case EXCEPTION_INT_DIVIDE_BY_ZERO:
			return "Integer division by zero";
		case EXCEPTION_PRIV_INSTRUCTION:
			return "Privileged instruction";
		case EXCEPTION_STACK_OVERFLOW:
			return "Stack overflow";
		case 0xE06D7363:
			return "C++ exception";
	}

	return "Exception";
}

static void AppendText(char* OutText, size_t InSize, const char* InFormat, ...)
{
	size_t Length = ::strlen(OutText);

	va_list Args;
	va_start(Args, InFormat);

	::_vsnprintf_s(OutText + Length, InSize - Length, _TRUNCATE, InFormat, Args);

	va_end(Args);
}

static ::LONG __stdcall ExceptionHandler(::_EXCEPTION_POINTERS* ExceptionInfo)
{
	::HANDLE Process = ::GetCurrentProcess();
	::HANDLE Thread = ::GetCurrentThread();
	::CONTEXT EhContext = *ExceptionInfo->ContextRecord;
	const ::EXCEPTION_RECORD& Record = *ExceptionInfo->ExceptionRecord;

	::SymSetOptions(SYMOPT_LOAD_LINES | SYMOPT_UNDNAME);
	::SymInitialize(Process, nullptr, TRUE);

	::STACKFRAME64 Frame = {};

	Frame.AddrPC.Offset = EhContext.Rip;
	Frame.AddrPC.Mode = AddrModeFlat;
	Frame.AddrFrame.Offset = EhContext.Rbp;
	Frame.AddrFrame.Mode = AddrModeFlat;
	Frame.AddrStack.Offset = EhContext.Rsp;
	Frame.AddrStack.Mode = AddrModeFlat;

	static char MessageText[16384];

	MessageText[0] = '\0';

	AppendText(MessageText, sizeof(MessageText), "%s (0x%08X) at 0x%016llX", GetExceptionName(Record.ExceptionCode), Record.ExceptionCode, (uint64)Record.ExceptionAddress);

	if (mm::OneOf(Record.ExceptionCode, EXCEPTION_ACCESS_VIOLATION, EXCEPTION_IN_PAGE_ERROR) and Record.NumberParameters >= 2)
	{
		const char* AccessName = "reading";

		if (Record.ExceptionInformation[0] == 1)
		{
			AccessName = "writing";
		}
		else if (Record.ExceptionInformation[0] == 8)
		{
			AccessName = "executing";
		}

		AppendText(MessageText, sizeof(MessageText), ", %s 0x%016llX", AccessName, (uint64)Record.ExceptionInformation[1]);
	}

	AppendText(MessageText, sizeof(MessageText), "\nThread %u\n\n", ::GetCurrentThreadId());

	bool bFirstFrame = true;

	while (::StackWalk64(IMAGE_FILE_MACHINE_AMD64, Process, Thread, &Frame, &EhContext, nullptr, ::SymFunctionTableAccess64, ::SymGetModuleBase64, nullptr))
	{
		uint64 Address = Frame.AddrPC.Offset;
		uint64 CallAddress = bFirstFrame ? Address : Address - 1;

		bFirstFrame = false;

		::IMAGEHLP_MODULE64 Module = { sizeof(::IMAGEHLP_MODULE64), };

		if (::SymGetModuleInfo64(Process, CallAddress, &Module))
		{
			AppendText(MessageText, sizeof(MessageText), "%s+0x%llX", ::PathFindFileNameA(Module.ImageName), Address - Module.BaseOfImage);
		}
		else
		{
			AppendText(MessageText, sizeof(MessageText), "0x%016llX", Address);
		}

		constexpr uint8 SymbolNameLength = 255;
		alignas(8) uint8 SymbolBuffer[sizeof(::IMAGEHLP_SYMBOL64) + SymbolNameLength + 1];
		::PIMAGEHLP_SYMBOL64 Symbol = mm::PtrCast<::IMAGEHLP_SYMBOL64>(SymbolBuffer);

		Symbol->SizeOfStruct = sizeof(::IMAGEHLP_SYMBOL64);
		Symbol->MaxNameLength = SymbolNameLength;

		if (::SymGetSymFromAddr64(Process, CallAddress, nullptr, Symbol))
		{
			AppendText(MessageText, sizeof(MessageText), " %s", Symbol->Name);
		}

		::DWORD Displacement = 0;
		::IMAGEHLP_LINE64 Line = { sizeof(::IMAGEHLP_LINE64), };

		if (::SymGetLineFromAddr64(Process, CallAddress, &Displacement, &Line))
		{
			AppendText(MessageText, sizeof(MessageText), " [%s:%u]", ::PathFindFileNameA(Line.FileName), Line.LineNumber);
		}

		AppendText(MessageText, sizeof(MessageText), "\n");
	}

	::MessageBoxA(nullptr, MessageText, "Crash", MB_ICONERROR);

	::SymCleanup(Process);

	return EXCEPTION_EXECUTE_HANDLER;
}

static void CreateAppCallback(ml::WorkObj* InParent)
{
	ml::WorkUtil::CreateWork<tl::TitleApp>("Title", InParent);
}

int32 main()
{
#ifdef SWITCH2_EDITION
	constexpr const char* AppName = "Xenoblade Chronicles 2 NS2";
#else
	constexpr const char* AppName = "Xenoblade Chronicles 2";
#endif

	::SetUnhandledExceptionFilter(ExceptionHandler);

	CHAR SavePath[MAX_PATH];
	CHAR ScreenshotPath[MAX_PATH];
	CHAR UserPath[MAX_PATH];
	WCHAR* SavePathW;
	WCHAR* ScreenshotPathW;
	WCHAR* UserPathW;

	SHGetKnownFolderPath(FOLDERID_SavedGames, 0, nullptr, &SavePathW);
	SHGetKnownFolderPath(FOLDERID_Screenshots, 0, nullptr, &ScreenshotPathW);
	SHGetKnownFolderPath(FOLDERID_LocalAppData, 0, nullptr, &UserPathW);
	WideCharToMultiByte(CP_UTF8, 0, SavePathW, -1, SavePath, MAX_PATH, nullptr, nullptr);
	WideCharToMultiByte(CP_UTF8, 0, ScreenshotPathW, -1, ScreenshotPath, MAX_PATH, nullptr, nullptr);
	WideCharToMultiByte(CP_UTF8, 0, UserPathW, -1, UserPath, MAX_PATH, nullptr, nullptr);
	CoTaskMemFree(SavePathW);
	CoTaskMemFree(ScreenshotPathW);
	CoTaskMemFree(UserPathW);
	PathAppendA(SavePath, AppName);
	PathAppendA(ScreenshotPath, AppName);
	PathAppendA(UserPath, AppName);

	mm::Initialize();

	ml::DeviceFileSetupParams SetupParams = {};

	SetupParams.RootPath = ".";
	SetupParams.SavePath = SavePath;
	SetupParams.ScreenshotPath = ScreenshotPath;
	SetupParams.UserPath = UserPath;
	SetupParams.ArchiveManifestFileName = "bf2.arh";
	SetupParams.ArchiveDataFileName = "bf2.ard";
	SetupParams.ThreadCount = 4;

	ml::DeviceFile::Setup(SetupParams);
	ml::WorkCpu::SetRenderOnSubCpu(true);
	ml::WorkRootState::SetThreadedRender(true);
	ml::App::SetCreateAppCallback(CreateAppCallback);

	ml::WorkRootParam Param;

	Param.ApplicationName = AppName;
#ifdef SWITCH2_EDITION
	Param.SystemMemorySize = 0xCBE48000;
#else
	Param.SystemMemorySize = 0xC0248000;
#endif
	Param.DebugMemorySize = 0xD800000;
	Param.GraphicsMemorySize = 0x2500000;
	Param.TempMemorySize = 0x2000000;

	ml::WorkRootState::Run(Param);

	mm::CallStackManager::Finalize();
	mm::MemManager::Finalize();

	return EXIT_SUCCESS;
}

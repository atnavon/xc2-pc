#include "Log.h"

#include "Lock.h"
#include "PlatformWindows.h"

static constexpr uint32 LOG_MSG_MAX = 8192;
static constexpr uint32 LOG_SEVERITY_DEBUG = 0;
static constexpr uint32 LOG_SEVERITY_INFO = 1;
static constexpr uint32 LOG_SEVERITY_WARNING = 2;
static constexpr uint32 LOG_SEVERITY_ERROR = 3;
static constexpr uint32 LOG_SEVERITY_FATAL = 4;

#define CP_SJIS 932

static ::HANDLE SetupVirtualConsole()
{
	static ::HANDLE ConsoleHandle = INVALID_HANDLE_VALUE;

#if MM_DEBUG
	if (ConsoleHandle == INVALID_HANDLE_VALUE)
	{
		ConsoleHandle = ::GetStdHandle(STD_OUTPUT_HANDLE);

		::DWORD Mode;

		::GetConsoleMode(ConsoleHandle, &Mode);

		if (not (Mode & ENABLE_VIRTUAL_TERMINAL_PROCESSING))
		{
			Mode |= ENABLE_VIRTUAL_TERMINAL_PROCESSING;

			::SetConsoleMode(ConsoleHandle, Mode);
		}

		::SetConsoleOutputCP(CP_SJIS);
	}
#endif

	return ConsoleHandle;
}

void mm::Log::Print(const char* InCategory, uint32 InSeverity, const char* InMessage)
{
	static mm::Lock LogLock;

	MM_SCOPED_LOCK(LogLock);

	SetupVirtualConsole();

	int32 ColorCode = 97;

	switch (InSeverity)
	{
		case LOG_SEVERITY_DEBUG:
		case LOG_SEVERITY_INFO:
			ColorCode = 97;
			break;
		case LOG_SEVERITY_WARNING:
			ColorCode = 93;
			break;
		case LOG_SEVERITY_ERROR:
		case LOG_SEVERITY_FATAL:
			ColorCode = 91;
			break;
	}

	::printf("\033[37m[%s]\033[%dm %s\033[0m\n", InCategory, ColorCode, InMessage);

#if MM_DEBUG
	if (InSeverity >= LOG_SEVERITY_ERROR)
	{
		::OutputDebugStringA("[");
		::OutputDebugStringA(InCategory);
		::OutputDebugStringA("] ");
		::OutputDebugStringA(InMessage);
		::OutputDebugStringA("\n");
	}
#endif

	if (InSeverity >= LOG_SEVERITY_FATAL)
	{
		::__debugbreak();
	}
}

void mm::Log::Clear()
{
	::HANDLE ConsoleHandle = SetupVirtualConsole();
	::PCWSTR ClearSequence = L"\x1b[2J";
	::DWORD Written = 0;

	::WriteConsoleW(ConsoleHandle, ClearSequence, ::DWORD(::wcslen(ClearSequence)), &Written, nullptr);
}

void mm::Log::Debug(const char* InCategory, const char* InFormat, ...)
{
#if MM_DEBUG
	char Buffer[LOG_MSG_MAX];
	va_list Va;

	va_start(Va, InFormat);

	::vsnprintf_s(Buffer, mm::CountOf(Buffer) - 1, InFormat, Va);

	va_end(Va);

	Print(InCategory, LOG_SEVERITY_DEBUG, Buffer);
#endif
}

void mm::Log::Info(const char* InCategory, const char* InFormat, ...)
{
	char Buffer[LOG_MSG_MAX];
	va_list Va;

	va_start(Va, InFormat);

	::vsnprintf_s(Buffer, mm::CountOf(Buffer) - 1, InFormat, Va);

	va_end(Va);

	Print(InCategory, LOG_SEVERITY_INFO, Buffer);
}

void mm::Log::Warning(const char* InCategory, const char* InFormat, ...)
{
	char Buffer[LOG_MSG_MAX];
	va_list Va;

	va_start(Va, InFormat);

	::vsnprintf_s(Buffer, mm::CountOf(Buffer) - 1, InFormat, Va);

	va_end(Va);

	Print(InCategory, LOG_SEVERITY_WARNING, Buffer);
}

void mm::Log::Error(const char* InCategory, const char* InFormat, ...)
{
	char Buffer[LOG_MSG_MAX];
	va_list Va;

	va_start(Va, InFormat);

	::vsnprintf_s(Buffer, mm::CountOf(Buffer) - 1, InFormat, Va);

	va_end(Va);

	Print(InCategory, LOG_SEVERITY_ERROR, Buffer);
}

void mm::Log::Fatal(const char* InCategory, const char* InFormat, ...)
{
	char Buffer[LOG_MSG_MAX];
	va_list Va;

	va_start(Va, InFormat);

	::vsnprintf_s(Buffer, mm::CountOf(Buffer) - 1, InFormat, Va);

	va_end(Va);

	Print(InCategory, LOG_SEVERITY_FATAL, Buffer);
}

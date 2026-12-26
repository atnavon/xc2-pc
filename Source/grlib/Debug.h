#pragma once

#include "grlib.h"

#include "mm/InlineString.h"

MM_NAMESPACE(grlib)

class Debug : public mm::NoInstance
{
public:
	static void Initialize();
	static void PushGroup(const char* InName);
	static void PopGroup();
	static void SetMarker(const char* InName);
	static bool IsNsightConnected();
	static void SetObjectName(uint32 InTypeVk, void* InObjectVk, const char* InName);
};

struct GPUScope
{
	explicit GPUScope(const char* InText);
	~GPUScope();

	bool bValid = false;
};

#if GRLIB_PROFILE
#define GRL_DRAW_SCOPE(name) grlib::GPUScope MM_CONCAT(__GPUScope, __LINE__)(name)
#define GRL_DRAW_SCOPE_V(...) grlib::GPUScope MM_CONCAT(__GPUScope, __LINE__)(mm::Str256::Format(__VA_ARGS__))
#define GRL_DRAW_MARKER(name) grlib::Debug::SetMarker(name);
#define GRL_DRAW_MARKER_V(...) grlib::Debug::SetMarker(mm::Str256::Format(__VA_ARGS__));
#else
#define GRL_DRAW_SCOPE(name)
#define GRL_DRAW_SCOPE_V(...)
#define GRL_DRAW_MARKER(name)
#define GRL_DRAW_MARKER_V(...)
#endif

MM_NAMESPACE_END()

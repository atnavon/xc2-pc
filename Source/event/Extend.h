#pragma once

#include "event.h"

#include "mm/InlineString.h"

MM_NAMESPACE(event)

class Extend : public mm::NoInstance
{
public:
	static const char* Mdo(const char* InPath);
	static const char* Arc(const char* InPath);
	static const char* Anm(const char* InPath);
	static const char* Evpa(const char* InPath);
	static const char* Eva(const char* InPath);
	static const char* EffEva(const char* InPath);
	static const char* PackEfb(const char* InPath);
	static const char* Wav(const char* InPath);
	static const char* Webm(const char* InPath);
	static const char* Lip(const char* InPath);
	static const char* Xxlip(const char* InPath);
	static const char* Lgt(const char* InPath);

private:
	static inline mm::Str256 TempBuffer;
};

MM_NAMESPACE_END()

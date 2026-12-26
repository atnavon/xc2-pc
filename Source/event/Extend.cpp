#include "Extend.h"

const char* event::Extend::Mdo(const char* InPath)
{
	TempBuffer = mm::Str256::Concat(InPath, ".wimdo");

	return TempBuffer;
}

const char* event::Extend::Arc(const char* InPath)
{
	TempBuffer = mm::Str256::Concat(InPath, ".arc");

	return TempBuffer;
}

const char* event::Extend::Anm(const char* InPath)
{
	TempBuffer = mm::Str256::Concat(InPath, ".anm");

	return TempBuffer;
}

const char* event::Extend::Evpa(const char* InPath)
{
	TempBuffer = mm::Str256::Concat(InPath, ".evpa");

	return TempBuffer;
}

const char* event::Extend::Eva(const char* InPath)
{
	TempBuffer = mm::Str256::Concat(InPath, ".eva");

	return TempBuffer;
}

const char* event::Extend::EffEva(const char* InPath)
{
	TempBuffer = mm::Str256::Concat(InPath, "_eff.eva");

	return TempBuffer;
}

const char* event::Extend::PackEfb(const char* InPath)
{
	TempBuffer = mm::Str256::Concat(InPath, "_pack.wiefb");

	return TempBuffer;
}

const char* event::Extend::Wav(const char* InPath)
{
	TempBuffer = mm::Str256::Concat(InPath, ".nop");

	return TempBuffer;
}

const char* event::Extend::Webm(const char* InPath)
{
	TempBuffer = mm::Str256::Concat(InPath, ".webm");

	return TempBuffer;
}

const char* event::Extend::Lip(const char* InPath)
{
	TempBuffer = mm::Str256::Concat(InPath, ".lip");

	return TempBuffer;
}

const char* event::Extend::Xxlip(const char* InPath)
{
	TempBuffer = mm::Str256::Concat(InPath, ".wilip");

	return TempBuffer;
}

const char* event::Extend::Lgt(const char* InPath)
{
	TempBuffer = mm::Str256::Concat(InPath, ".wilgt");

	return TempBuffer;
}

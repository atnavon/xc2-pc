#pragma once

#include "mm.h"

MM_NAMESPACE(mm)

class NoInstance
{
public:
	explicit NoInstance() = default;
	explicit NoInstance(const mm::NoInstance&) = delete;
	explicit NoInstance(const mm::NoInstance&&) = delete;
	void operator =(const mm::NoInstance&) = delete;
	void operator =(const mm::NoInstance&&) = delete;
};

class NoCopy
{
public:
	explicit NoCopy() = default;
	explicit NoCopy(const mm::NoCopy&) = delete;
	explicit NoCopy(const mm::NoCopy&&) = delete;
	void operator =(const mm::NoCopy&) = delete;
	void operator =(const mm::NoCopy&&) = delete;
};

MM_NAMESPACE_END()

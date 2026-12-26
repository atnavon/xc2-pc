#pragma once

#include "fw.h"

MM_NAMESPACE(fw)

class NaviUtil : public mm::NoInstance
{
public:
	static bool TestColi(mm::Vec3& OutPosition, const mm::Vec3& InPosition, float InUp, float InDown);
	static bool TestColiRange(mm::Vec3& OutPosition, const mm::Vec3& InPosition, float InRadius, float InUp, float InDown);
	static navi::PathResult TestPath(const mm::Vec3& InPos0, float InUp0, float InDown0, float InRadius0, float InSearchRadius0, const mm::Vec3& InPos1, float InUp1, float InDown1, float InRadius1, float InSearchRadius1);
	static navi::StraightLineResult TestStraightLine(mm::Vec3& OutPos, const mm::Vec3& InPos0, const mm::Vec3& InPos1, float InUp, float InDown);
	static navi::StraightLineResult TestStraightLine(const mm::Vec3& InPos0, const mm::Vec3& InPos1, float InUp, float InDown);
};

MM_NAMESPACE_END()

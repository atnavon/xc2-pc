#include "NaviUtil.h"

#include "navi/AccUtil.h"

bool fw::NaviUtil::TestColi(mm::Vec3& OutPosition, const mm::Vec3& InPosition, float InUp, float InDown)
{
	navi::AccUtil NaviAccUtil;

	return NaviAccUtil.QueryPoint(OutPosition, InPosition, InUp, InDown);
}

bool fw::NaviUtil::TestColiRange(mm::Vec3& OutPosition, const mm::Vec3& InPosition, float InRadius, float InUp, float InDown)
{
	navi::AccUtil NaviAccUtil;

	return NaviAccUtil.QueryRange(OutPosition, InPosition, InRadius, InUp, InDown);
}

navi::PathResult fw::NaviUtil::TestPath(const mm::Vec3& InPos0, float InUp0, float InDown0, float InRadius0, float InSearchRadius0, const mm::Vec3& InPos1, float InUp1, float InDown1, float InRadius1, float InSearchRadius1)
{
	navi::AccUtil NaviAccUtil;

	return NaviAccUtil.TestPath(InPos0, InUp0, InDown0, InRadius0, InSearchRadius0, InPos1, InUp1, InDown1, InRadius1, InSearchRadius1);
}

navi::StraightLineResult fw::NaviUtil::TestStraightLine(mm::Vec3& OutPos, const mm::Vec3& InPos0, const mm::Vec3& InPos1, float InUp, float InDown)
{
	navi::AccUtil NaviAccUtil;

	return NaviAccUtil.TestStraightLine(OutPos, InPos0, InPos1, InUp, InDown);
}

navi::StraightLineResult fw::NaviUtil::TestStraightLine(const mm::Vec3& InPos0, const mm::Vec3& InPos1, float InUp, float InDown)
{
	mm::Vec3 DummyPos;

	return TestStraightLine(DummyPos, InPos0, InPos1, InUp, InDown);
}

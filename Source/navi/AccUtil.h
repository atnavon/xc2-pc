#pragma once

#include "navi.h"

MM_NAMESPACE(navi)

enum PathResult : uint32
{
	PathResult_Valid,
	PathResult_InvalidStart,
	PathResult_InvalidEnd,
	PathResult_InvalidPath,
};

enum StraightLineResult : uint32
{
	StraightLineResult_Invalid,
	StraightLineResult_Partial,
	StraightLineResult_Valid,
};

class AccUtil : public mm::NoCopy
{
public:
	AccUtil();
	void SetIgnoreAvoidPolis(bool bInEnable);
	bool IsReadCheck(const mm::Vec3& InPos);
	bool IsReadRange(const mm::Vec3& InPos);
	bool QueryPoint(mm::Vec3& OutPos, const mm::Vec3& InPos, float InUp, float InDown, uint32 InLodIndex = 0);
	bool QueryRange(mm::Vec3& OutPos, const mm::Vec3& InPos, float InRadius, float InUp, float InDown, uint32 InLodIndex = 0);
	navi::PathResult TestPath(const mm::Vec3& InPos0, float InUp0, float InDown0, float InRadius0, float InSearchRadius0, const mm::Vec3& InPos1, float InUp1, float InDown1, float InRadius1, float InSearchRadius1, uint32 InLodIndex = 0);
	navi::StraightLineResult TestStraightLine(mm::Vec3& OutPos, const mm::Vec3& InPos0, const mm::Vec3& InPos1, float InUp, float InDown, uint32 InLodIndex = 0);

private:
	navi::Manager* Manager = nullptr;
	bool bIgnoreAvoidPolis = false;
};

MM_NAMESPACE_END()

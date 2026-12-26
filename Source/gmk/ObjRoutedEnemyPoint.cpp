#include "ObjRoutedEnemyPoint.h"

#include "Binary.h"

gmk::ObjRoutedEnemyPoint::ObjRoutedEnemyPoint()
{
}

gmk::ObjRoutedEnemyPoint::~ObjRoutedEnemyPoint()
{
}

bool gmk::ObjRoutedEnemyPoint::IsWaitIdle() const
{
	return GetBinData().Flags & gmk::bin::RoutedEnemyPointFlag_Idle;
}

bool gmk::ObjRoutedEnemyPoint::IsIdleTurn() const
{
	return GetBinData().Flags & gmk::bin::RoutedEnemyPointFlag_IdleTurn;
}

float gmk::ObjRoutedEnemyPoint::GetIdleTurnAngle() const
{
	return GetBinData().IdleTurnAngle;
}

uint8 gmk::ObjRoutedEnemyPoint::GetIdleType() const
{
	return GetBinData().IdleType;
}

float gmk::ObjRoutedEnemyPoint::GetIdleDuration() const
{
	return GetBinData().IdleDuration;
}

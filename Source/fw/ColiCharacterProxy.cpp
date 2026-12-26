#include "ColiCharacterProxy.h"

#include "ColiObj.h"

#include "idcoli/MoveQuery.h"

fw::ColiCharacterProxy::ColiCharacterProxy(fw::ColiObj* InColiObj)
{
	ColiObj = InColiObj;
}

fw::ColiCharacterProxy::~ColiCharacterProxy()
{
}

void fw::ColiCharacterProxy::SetFloor(float InFloor)
{
	Floor = InFloor;
}

bool fw::ColiCharacterProxy::Integrate(const mm::Vec3& InMoveVector, const mm::Vec3& InGravity, mm::Vec3& OutMoveVector)
{
	idcoli::MoveQuery MoveQuery;

	MoveQuery.SetFloor(Floor);
	MoveQuery.SetAccurate(true);

	bool bLanding = MoveQuery.Move(ColiObj->GetIDObjChar(), InMoveVector + InGravity);

	OutMoveVector = MoveQuery.GetMoveVector();

	return bLanding;
}

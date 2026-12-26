#include "ColiMoveObj.h"

#include "ColiManager.h"
#include "ReferenceFrame.h"

#include "idcoli/Manager.h"
#include "idcoli/MoveQuery.h"
#include "idcoli/ObjChar.h"

fw::ColiMoveObj* fw::ColiMoveObj::CreateCharacter(const fw::ColiCharacterParams& InParams, fw::ReferenceFrame* InFrame)
{
	idcoli::ObjChar* IDObjChar = idcoli::Manager::Get().CreateCharacter();

	fw::ColiMoveObj* ColiObj = mm::New<fw::ColiMoveObj>(MM_TAG_ALLOC(fw::Mem_Proc));

	ColiObj->IDObj = IDObjChar;
	ColiObj->SetHitMaterialFlags(~(fw::ColiMaterialFlag_Water | fw::ColiMaterialFlag_Kill));

	fw::ColiManager::Get().RegisterColiObj(ColiObj);

	ColiObj->SetupCharacter(InParams, InFrame);

	return ColiObj;
}

fw::ColiMoveObj::ColiMoveObj()
{
}

fw::ColiMoveObj::~ColiMoveObj()
{
}

void fw::ColiMoveObj::PostUpdate()
{
	fw::ColiObj::PostUpdate();

	if (Type == fw::ColiObjType_Movable)
	{
		if (idcoli::ObjChar* IDObjChar = GetIDObjChar())
		{
			idcoli::MoveQuery MoveQuery;

			if (bAccurateOnce)
			{
				MoveQuery.SetAccurate(true);

				bAccurateOnce = false;
			}

			MoveQuery.Move(IDObjChar, MoveVector);

			SetMatrix(mm::Mat44::Translate(GetMatrix(), MoveQuery.GetMoveVector()));

			if (Frame)
			{
				Frame->SetWorldPosition(Frame->GetWorldPosition() + MoveQuery.GetMoveVector());
			}
		}

		MoveVector = mm::Vec3::Zero;
	}
}

void fw::ColiMoveObj::SetMoveVector(const mm::Vec3& InVector)
{
	MoveVector = InVector;
}

const mm::Vec3& fw::ColiMoveObj::GetMoveVector() const
{
	return MoveVector;
}

void fw::ColiMoveObj::SetAccurateOnce()
{
	bAccurateOnce = true;
}

#pragma once

#include "fw.h"

#include "ColiObj.h"

MM_NAMESPACE(fw)

class ColiMoveObj : public fw::ColiObj
{
public:
	MM_RTTI_CHILD(fw::ColiMoveObj, fw::ColiObj);

	static fw::ColiMoveObj* CreateCharacter(const fw::ColiCharacterParams& InParams, fw::ReferenceFrame* InFrame);

	ColiMoveObj();
	virtual ~ColiMoveObj() override;
	virtual void PostUpdate() override;
	void SetMoveVector(const mm::Vec3& InVector);
	const mm::Vec3& GetMoveVector() const;
	void SetAccurateOnce();

private:
	mm::Vec3 MoveVector = mm::Vec3::Zero;
	bool bAccurateOnce = false;
};

MM_NAMESPACE_END()

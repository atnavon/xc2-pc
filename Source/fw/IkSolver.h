#pragma once

#include "fw.h"

#include "ReferenceFrame.h"

#include "mm/RefObj.h"
#include "mm/RTTI.h"

MM_NAMESPACE(fw)

class IkSolver : public mm::RefObj
{
public:
	MM_RTTI(fw::IkSolver);

	IkSolver();
	virtual ~IkSolver() override;
	virtual void Solve(const fw::UpdateInfo& InUpdateInfo) = 0;
	void Bind(fw::ReferenceFrame* InFrame, anm::Pose* InPose);
	void Unbind();

protected:
	mm::Ref<fw::ReferenceFrame> Frame;
	anm::Pose* Pose = nullptr;
};

MM_NAMESPACE_END()

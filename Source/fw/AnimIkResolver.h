#pragma once

#include "fw.h"

#include "mm/IntrusiveList.h"
#include "mm/Vector.h"

MM_NAMESPACE(fw)

class AnimIkResolver : public mm::NoCopy
{
public:
	AnimIkResolver();
	~AnimIkResolver();
	void Initialize(mm::MemHandle InMemHandle, uint32 InSolverCount);
	void Finalize();
	void SetSolver(uint32 InIndex, fw::IkSolver* InSolver);
	fw::IkSolver* GetSolver(uint32 InIndex) const;
	void Resolve(const fw::UpdateInfo& InUpdateInfo);

protected:
	MM_INTRUSIVE_LIST_OBJ(AnimIkResolver);
	mm::Vector<mm::Ref<fw::IkSolver>> Solvers;
};

MM_NAMESPACE_END()

#pragma once

#include "gf.h"

#include "mm/InlineString.h"

MM_NAMESPACE(gf)

struct GfFieldExecCmdParams
{
	GfObjHandle ObjHandle;
	float Duration = 5.0f;
	mm::Str32 Command;
};

template <typename TComponentType>
class GfFieldExecCmd : public mm::NoCopy
{
public:
	GfFieldExecCmd();
	~GfFieldExecCmd();
	void Setup(const GfFieldExecCmdParams& InParams);
	void Cleanup();
	bool ExecCommand(TComponentType* InAnimationComponent, const char* InCommand);
	void Update(float InDeltaTime);
	bool IsValid() const;
	bool IsEnd() const;
	bool IsEndNow() const;

private:
	GfFieldExecCmdParams Params;
	float Elapsed = 0.0f;
	bool bEnd = false;
	bool bEndNow = false;
};

extern template class GfFieldExecCmd<GfComAsm>;
extern template class GfFieldExecCmd<GfComEventAnim>;

MM_NAMESPACE_END()

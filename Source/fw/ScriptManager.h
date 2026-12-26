#pragma once

#include "fw.h"

#include "Manager.h"
#include "Script.h"

#include "mm/FixedArray.h"
#include "mm/InlineString.h"
#include "mm/InlineVector.h"
#include "mm/PtrSingleton.h"

MM_NAMESPACE(fw)

class ScriptManager : public fw::Manager, public mm::PtrSingleton<fw::ScriptManager>
{
public:
	explicit ScriptManager(uint32 InCapacity);
	virtual ~ScriptManager() override;
	virtual bool Initialize() override;
	virtual bool Finalize() override;
	void AddEvent(fw::IScriptEvent* InEvent);
	void RemoveEvent(fw::IScriptEvent* InEvent);
	void NotifyEvent(uint32 InIndex, fw::ScriptState InState);
	void Update(const fw::UpdateInfo& InUpdateInfo);
	void SetScriptMemHandle(mm::MemHandle InMemHandle);
	void CreateScript(uint32 InIndex, uint32 InSize);
	void DestroyScript(uint32 InIndex, bool bInFree);
	void LoadScript(uint32 InIndex, const char* InName, uint32 InPriority = 7);
	mm::Str256 MakeFullPath(const char* InName);
	fw::Script& GetScript(uint32 InIndex);

private:
	static inline mm::Str256 RootPath = "/script/jp/";

	mm::FixedArray<fw::Script> Scripts;
	mm::MemHandle MemHandle;
	mm::InlineVector<fw::IScriptEvent*, 32> Events;
};

MM_NAMESPACE_END()

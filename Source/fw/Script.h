#pragma once

#include "fw.h"

#include "ml/IDeviceFileEvent.h"

#include "mm/InlineString.h"

MM_NAMESPACE(fw)

enum ScriptFlag : uint8
{
	ScriptFlag_Loading,
	ScriptFlag_Loaded,
	ScriptFlag_Starting,
	ScriptFlag_Linked,
	ScriptFlag_LoadError,
	ScriptFlag_Active,
	ScriptFlag_COUNT,
};

MM_ENUM_BITMAP(ScriptFlag, ScriptFlags);

enum ScriptState : uint32
{
	ScriptState_Empty,
	ScriptState_Starting,
	ScriptState_Started,
	ScriptState_Finished,
};

class Script : public mm::NoCopy, public ml::IDeviceFileEvent
{
public:
	virtual void IDeviceFileEvent_OnFileEvent(const ml::DeviceFileEventInfo& InInfo) override;
	void Initialize(fw::ScriptManager* InManager, uint32 InIndex, void* InBuffer, uint32 InBufferSize);
	void Finalize();
	void Update();
	void Clear();
	void Load(const char* InPath, uint32 InPriority);
	void ClearBuffer();
	void WaitLoad();
	void Relink();
	void Unlink();
	void Start();
	void Execute();
	void* GetBuffer() const;
	bool IsLoading() const;
	bool IsLoaded() const;
	bool IsLoadError() const;
	bool IsActive() const;
	bool IsFinish() const;
	bool IsEmpty() const;

private:
	fw::ScriptFlags Flags;
	fw::ScriptState State = fw::ScriptState_Empty;
	uint32 Index = NO_INDEX;
	ml::DeviceFileHandle* FileHandle = nullptr;
	void* Buffer = nullptr;
	uint32 BufferSize = 0;
	fw::ScriptManager* Manager = nullptr;
	mm::Str256 Path;
	mm::Str256 FileName;
};

MM_NAMESPACE_END()

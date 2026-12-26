#pragma once

#include "layer.h"

#include "ObjDef.h"

MM_NAMESPACE(layer)

enum ObjActFlag : uint8
{
	ObjActFlag_FirstUpdate,
	ObjActFlag_COUNT,
};

MM_ENUM_BITMAP(ObjActFlag, ObjActFlags);

class ObjActDef : public layer::ObjDef
{
public:
	static void ReserveActWork(mm::PackedBufferBuilder& InBuilder, const layer::bin::ActionData* BinData);

	ObjActDef();
	virtual ~ObjActDef() override;
	void CreateActWork(mm::PackedBufferBuilder& InBuilder, const layer::bin::ActionData* InBinData);
	void UpdateAction();
	void UpdateActionStart();
	void UpdateActionEnd(bool bInMoreCommands);
	void StartAction(uint32 InActionIndex);
	void EndAction();
	void SetActionElapsedTime(float InTime);
	bool ActionEnd_Never(const layer::bin::Action* InBinAction, bool bInMoreCommands);
	bool ActionEnd_Command(const layer::bin::Action* InBinAction, bool bInMoreCommands);
	bool ActionEnd_Always(const layer::bin::Action* InBinAction, bool bInMoreCommands);
	bool ActionCommand_None(const void*& InOutBinCommandStream);
	bool ActionCommand_Icon(const void*& InOutBinCommandStream);
	bool ActionCommand_IconAnim(const void*& InOutBinCommandStream);
	bool ActionCommand_Position(const void*& InOutBinCommandStream);
	bool ActionCommand_Rotation(const void*& InOutBinCommandStream);
	bool ActionCommand_Scale(const void*& InOutBinCommandStream);
	bool ActionCommand_RotationAdd(const void*& InOutBinCommandStream);
	bool ActionCommand_ColorMul(const void*& InOutBinCommandStream);
	bool ActionCommand_ColorAdd(const void*& InOutBinCommandStream);
	bool ActionCommand_Priority(const void*& InOutBinCommandStream);
	bool ActionCommand_Wait(const void*& InOutBinCommandStream);
	bool ActionCommand_TimerSet(const void*& InOutBinCommandStream);
	bool ActionCommand_TimerReset(const void*& InOutBinCommandStream);
	bool ActionCommand_ControlSpeed(const void*& InOutBinCommandStream);
	uint32 GetActionCount() const;
	uint32 GetActionID(uint32 InIndex);
	const char* GetActionName(uint32 InIndex) const;
	float GetActionDuration(uint32 InIndex) const;
	uint32 GetActionIndex() const;
	float GetActionElapsedTime() const;
	bool IsActionData() const;
	bool IsRunning() const;

protected:
	layer::ObjActWork* ActWork = nullptr;
};

struct ObjActWork
{
	const layer::bin::ActionData* BinData = nullptr;
	const layer::bin::Action* BinActions = nullptr;
	uint32 ActionCount = 0;
	float ElapsedTime = 0.0f;
	float DeltaTime = 0.0f;
	float FramesPerSecond = 0.0f;
	uint32 ActionIndex = 0;
	layer::ObjActFlags Flags;
};

MM_NAMESPACE_END()

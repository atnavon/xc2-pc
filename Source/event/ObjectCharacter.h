#pragma once

#include "event.h"

#include "Object.h"
#include "PosAxis.h"
#include "RotAxis.h"
#include "TarAxis.h"

MM_NAMESPACE(event)

class ObjectCharacter : public event::Object
{
public:
	explicit ObjectCharacter(const char* InName);
	virtual ~ObjectCharacter() override;
	virtual void Clear() override;
	virtual void Start() override;
	virtual void End() override;
	virtual void Update() override;
	virtual void Tail() override;
	virtual bool IsLoading() const override;
	void CreateGhost();
	void CreateGameObj(GfObjHandle InGameObjHandle);
	void CreateGameObj(event::CharaGameObjType InGameObjType, uint32 InGameObjId, uint32 InViewIndex, uint32 InBladeId);
	void CreateModel(const char* InPath, uint32 InExtraPartsId, uint32 InViewIndex);
	void SetPosition(const event::PosAxis& InPosAxis);
	void SetRotation(const event::RotAxis& InRotAxis);
	void LinearPosition(const event::PosAxis& InPosAxis, bool bInAlignToGround, float InDuration, event::Curve InCurve);
	void LinearRotation(const event::RotAxis& InRotAxis, float InDuration, event::Curve InCurve);
	void WalkPosition(const event::PosAxis& InPosAxis, event::CharaWalkType InType, bool bInAlignToGround);
	void TurnRotation(const event::RotAxis& InRotAxis, event::CharaTurnType InType, float InSpeed);
	void SetTarget(const event::TarAxis& InTarAxis, float InDuration, event::CharaTargetType InType, event::CharaAimType InAimType, float InBlendInDuration, float InBlendOutDuration);
	void ResetTarget();
	event::Chara* GetCharacter();
	GfObjHandle GetGameObjHandle() const;
	float GetEyeOffset() const;
	mm::Vec3 GetEyePosition() const;
	mm::Vec3 GetTarget() const;
	bool IsTarget() const;

private:
	event::Chara* Character = nullptr;
	event::PosAxis PosAxis;
	event::RotAxis RotAxis;
	event::TarAxis TarAxis;
};

MM_NAMESPACE_END()

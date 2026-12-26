#include "DrMdoPosPartAnim.h"

#include "DrMdoPosBinary.h"
#include "DrMdoPosInstanceAnim.h"

ml::DrMdoPosPartAnim::DrMdoPosPartAnim(const void* InBinBase, const ml::bin::DrMdoPosPart* InBinPart)
	: ml::DrMdoPosPart(InBinBase, InBinPart)
{
	if (InBinPart->AnimationSpeed)
	{
		AnimationSpeed = (InBinPart->AnimationSpeed / 255.0f) * 2.0f;
		AnimationSpeedRcp = 1.0f / AnimationSpeed;
	}
}

ml::DrMdoPosPartAnim::~DrMdoPosPartAnim()
{
}

void ml::DrMdoPosPartAnim::SetInstanceAnimTime(float InTime)
{
	InstanceAnimTime = InTime;
}

void ml::DrMdoPosPartAnim::SetNodeAnimTime(float InTime)
{
	Flags.Set(ml::DrMdoPosPartFlag_PendingNodeAnimTimeEven + ml::DrDblNext);
	PendingNodeAnimTime_Dbl[ml::DrDblNext] = InTime;
}

void ml::DrMdoPosPartAnim::SetMatrix(const mm::Mat44& InMatrix)
{
	if (BinPart->Flags & ml::bin::DrMdoPosPartFlag_InstanceAnim)
	{
		InstanceAnim->SetMatrix(InMatrix);
	}
}

void ml::DrMdoPosPartAnim::SetActiveSwitchId(uint8 InId)
{
	if (BinPart->Flags & ml::bin::DrMdoPosPartFlag_Switch)
	{
		if (mm::Mem::Update(ActiveSwitchId, InId))
		{
			UpdateSwitch();
		}
	}
}

void ml::DrMdoPosPartAnim::GetMatrix(mm::Mat44& OutMatrix) const
{
	if (BinPart->Flags & ml::bin::DrMdoPosPartFlag_InstanceAnim)
	{
		OutMatrix = InstanceAnim->GetMatrix();
	}
	else
	{
		ml::DrMdoPosPart::GetMatrix(OutMatrix);
	}
}

void ml::DrMdoPosPartAnim::GetPrevMatrix(mm::Mat44& OutMatrix) const
{
	if (BinPart->Flags & ml::bin::DrMdoPosPartFlag_InstanceAnim)
	{
		OutMatrix = InstanceAnim->GetPrevMatrix();
	}
	else
	{
		ml::DrMdoPosPart::GetPrevMatrix(OutMatrix);
	}
}

void ml::DrMdoPosPartAnim::GetAnimMatrix(mm::Mat44& OutMatrix) const
{
	if (BinPart->Flags & ml::bin::DrMdoPosPartFlag_InstanceAnim)
	{
		OutMatrix = InstanceAnim->EvalMatrix(InstanceAnimTime * AnimationSpeedRcp);
	}
	else
	{
		ml::DrMdoPosPart::GetAnimMatrix(OutMatrix);
	}
}

float ml::DrMdoPosPartAnim::GetInstanceAnimTime() const
{
	return InstanceAnimTime;
}

float ml::DrMdoPosPartAnim::GetInstanceAnimStartTime() const
{
	if (InstanceAnim)
	{
		if (BinPart->AnimationStart)
		{
			return InstanceAnim->GetDuration() * (BinPart->AnimationStart / 255.0f);
		}
	}

	return 0.0f;
}

float ml::DrMdoPosPartAnim::GetInstanceAnimDuration() const
{
	if (InstanceAnim)
	{
		return InstanceAnim->GetDuration() * AnimationSpeedRcp;
	}

	return 0.0f;
}

float ml::DrMdoPosPartAnim::GetNodeAnimTime() const
{
	if (Flags.Test(ml::DrMdoPosPartFlag_PendingNodeAnimTimeEven + ml::DrDblNext))
	{
		return PendingNodeAnimTime_Dbl[ml::DrDblNext];
	}
	else if (Flags.Test(ml::DrMdoPosPartFlag_PendingNodeAnimTimeEven + ml::DrDblPauseNow))
	{
		return PendingNodeAnimTime_Dbl[ml::DrDblPauseNow];
	}
	else
	{
		return NodeAnimTime;
	}
}

float ml::DrMdoPosPartAnim::GetNodeAnimStartTime() const
{
	if (NodeAnimDuration)
	{
		if (BinPart->AnimationStart)
		{
			return NodeAnimDuration * (BinPart->AnimationStart / 255.0f);
		}
	}

	return 0.0f;
}

float ml::DrMdoPosPartAnim::GetNodeAnimDuration() const
{
	return NodeAnimDuration * AnimationSpeedRcp;
}

uint32 ml::DrMdoPosPartAnim::GetSwitchCount() const
{
	return SwitchCount;
}

uint8 ml::DrMdoPosPartAnim::GetSwitchId(uint32 InIndex) const
{
	if (InIndex < SwitchCount)
	{
		return BinSwitches[InIndex].Id;
	}
	else
	{
		return 0;
	}
}

uint8 ml::DrMdoPosPartAnim::GetActiveSwitchId() const
{
	return ActiveSwitchId;
}

void ml::DrMdoPosPartAnim::Update()
{
	if (BinPart->Flags & ml::bin::DrMdoPosPartFlag_InstanceAnim)
	{
		InstanceAnim->Update();
	}

	if (BinPart->Flags & ml::bin::DrMdoPosPartFlag_NodeAnim)
	{
		PrevNodeAnimTime = NodeAnimTime;

		if (Flags.Test(ml::DrMdoPosPartFlag_PendingNodeAnimTimeEven + ml::DrDblPauseNow))
		{
			Flags.Clear(ml::DrMdoPosPartFlag_PendingNodeAnimTimeEven + ml::DrDblPauseNow);
			NodeAnimTime = PendingNodeAnimTime_Dbl[ml::DrDblPauseNow];

			if (BinCollisionOffParamAnim)
			{
				float Value = EvalParamAnim(BinCollisionOffParamAnim, GetNodeAnimEvalTime());

				if (Value > 0.001f)
				{
					Flags.Set(ml::DrMdoPosPartFlag_CollisionOff);
				}
				else
				{
					Flags.Clear(ml::DrMdoPosPartFlag_CollisionOff);
				}
			}
		}
	}
}

void ml::DrMdoPosPartAnim::SetupNodeAnim(const ml::bin::DrMdoPosPartNodeAnim* InBinAnimation)
{
	NodeAnimDuration = InBinAnimation->TimeMax;

	if (BinPart->AnimationStart)
	{
		NodeAnimTime = NodeAnimDuration * (BinPart->AnimationStart / 255.0f);
		PrevNodeAnimTime = NodeAnimTime;
	}

	if (InBinAnimation->CollisionOffParamAnimOffset)
	{
		BinCollisionOffParamAnim = mm::Mem::Offset<ml::bin::DrMdoPosPartParamAnim>(BinBase, InBinAnimation->CollisionOffParamAnimOffset);
		Flags.Set(ml::DrMdoPosPartFlag_CollisionOffParamAnim);
	}
}

void ml::DrMdoPosPartAnim::SetupInstanceAnim(ml::DrMdoPosInstanceAnim* InAnimation, ml::DrMdoPosInstance* InInstance)
{
	AnimatedInstance = InInstance;
	InstanceAnim = InAnimation;

	if (BinPart->AnimationStart)
	{
		InstanceAnimTime = InstanceAnim->GetDuration() * (BinPart->AnimationStart / 255.0f);
	}

	InstanceAnim->Initialize(InstanceAnimTime);
}

void ml::DrMdoPosPartAnim::SetupSwitch(const ml::bin::DrMdoPosSwitch* InBinSwitches, uint32 InSwitchCount)
{
	BinSwitches = InBinSwitches;
	SwitchCount = InSwitchCount;
	ActiveSwitchId = BinSwitches[0].Id;
	UpdateSwitch();
}

ml::DrMdoPosInstance* ml::DrMdoPosPartAnim::GetAnimatedInstance() const
{
	return AnimatedInstance;
}

ml::DrMdoPosInstanceAnim* ml::DrMdoPosPartAnim::GetInstanceAnim() const
{
	return InstanceAnim;
}

float ml::DrMdoPosPartAnim::GetNodeAnimEvalTime() const
{
	return NodeAnimStartTime + (NodeAnimTime * AnimationSpeedRcp);
}

float ml::DrMdoPosPartAnim::GetPrevNodeAnimEvalTime() const
{
	return NodeAnimStartTime + (PrevNodeAnimTime * AnimationSpeedRcp);
}

float ml::DrMdoPosPartAnim::EvalParamAnim(const ml::bin::DrMdoPosPartParamAnim* BinParamAnim, float InTime) const
{
	const ml::bin::DrMdoPosPartParamAnimKeyFrame* BinKeyFrames = mm::Mem::Offset<ml::bin::DrMdoPosPartParamAnimKeyFrame>(BinBase, BinParamAnim->KeyFramesOffset);

	if (InTime <= BinParamAnim->TimeMin)
	{
		return BinKeyFrames[0].Value;
	}

	if (InTime >= BinParamAnim->TimeMax)
	{
		return BinKeyFrames[BinParamAnim->KeyFrameCount - 1].Value;
	}

	for (uint32 i = 1; i < BinParamAnim->KeyFrameCount; ++i)
	{
		if (InTime < BinKeyFrames[i].Time)
		{
			return BinKeyFrames[i - 1].Value;
		}
	}

	return 0.0f;
}

void ml::DrMdoPosPartAnim::UpdateSwitch()
{
	uint32 SwitchIndex = 0;

	for (uint32 i = 0; i < SwitchCount; ++i)
	{
		if (BinSwitches[i].Id == ActiveSwitchId)
		{
			SwitchIndex = i;

			break;
		}
	}

	const ml::bin::DrMdoPosSwitch* BinSwitch = &BinSwitches[SwitchIndex];

	if (BinSwitch->Flags & ml::bin::DrMdoPosSwitchFlag_Loop)
	{
		Flags.Set(ml::DrMdoPosPartFlag_Loop);
	}
	else
	{
		Flags.Clear(ml::DrMdoPosPartFlag_Loop);
	}

	if (BinSwitch->Flags & ml::bin::DrMdoPosSwitchFlag_Anim)
	{
		if (BinPart->Flags & ml::bin::DrMdoPosPartFlag_NodeAnim)
		{
			NodeAnimStartTime = BinSwitch->AnimTimeMin;
			NodeAnimDuration = BinSwitch->AnimTimeMax - BinSwitch->AnimTimeMin;

			if (Flags.Test(ml::DrMdoPosPartFlag_PendingNodeAnimTimeEven + ml::DrDblNext))
			{
				PendingNodeAnimTime_Dbl[ml::DrDblNext] = mm::Math::Clamp(PendingNodeAnimTime_Dbl[ml::DrDblNext], 0.0f, GetNodeAnimDuration());
			}
			else
			{
				NodeAnimTime = mm::Math::Clamp(NodeAnimTime, 0.0f, GetNodeAnimDuration());
			}

			PrevNodeAnimTime = NodeAnimTime;
		}
		else if (BinPart->Flags & ml::bin::DrMdoPosPartFlag_InstanceAnim)
		{
			InstanceAnim->SetRange(BinSwitch->AnimTimeMin, BinSwitch->AnimTimeMax - BinSwitch->AnimTimeMin);
		}
	}
}

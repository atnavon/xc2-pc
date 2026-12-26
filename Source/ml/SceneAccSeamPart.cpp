#include "SceneAccSeamPart.h"

#include "DrMdoPosPart.h"

ml::SceneAccSeamPart::SceneAccSeamPart(ml::DrMdoPosPart* InPart)
{
	InstPart = InPart;
}

void ml::SceneAccSeamPart::SetAlpha(float InAlpha)
{
	if (not InstPart)
	{
		return;
	}

	InstPart->SetAlpha(InAlpha);
}

void ml::SceneAccSeamPart::SetMatrix(const mm::Mat44& InMatrix)
{
	if (not InstPart)
	{
		return;
	}

	InstPart->SetMatrix(InMatrix);
}

void ml::SceneAccSeamPart::SetNodeAnimTime(float InTime)
{
	if (not InstPart)
	{
		return;
	}

	return InstPart->SetNodeAnimTime(InTime);
}

void ml::SceneAccSeamPart::SetInstanceAnimTime(float InTime)
{
	if (not InstPart)
	{
		return;
	}

	return InstPart->SetInstanceAnimTime(InTime);
}

void ml::SceneAccSeamPart::SetActiveSwitchId(uint8 InId)
{
	if (not InstPart)
	{
		return;
	}

	return InstPart->SetActiveSwitchId(InId);
}

bool ml::SceneAccSeamPart::IsMatrix() const
{
	if (not InstPart)
	{
		return false;
	}

	return InstPart->IsMatrix();
}

bool ml::SceneAccSeamPart::IsNodeAnim() const
{
	if (not InstPart)
	{
		return false;
	}

	return InstPart->IsNodeAnim();
}

bool ml::SceneAccSeamPart::IsInstanceAnim() const
{
	if (not InstPart)
	{
		return false;
	}

	return InstPart->IsInstanceAnim();
}

bool ml::SceneAccSeamPart::IsLoop() const
{
	if (not InstPart)
	{
		return false;
	}

	return InstPart->IsLoop();
}

bool ml::SceneAccSeamPart::IsRandomStart() const
{
	if (not InstPart)
	{
		return false;
	}

	return InstPart->IsRandomStart();
}

bool ml::SceneAccSeamPart::IsSwitch() const
{
	if (not InstPart)
	{
		return false;
	}

	return InstPart->IsSwitch();
}

bool ml::SceneAccSeamPart::IsCollisionOff() const
{
	if (not InstPart)
	{
		return false;
	}

	return InstPart->IsCollisionOff();
}

bool ml::SceneAccSeamPart::IsCollisionAnim() const
{
	if (not InstPart)
	{
		return false;
	}

	return InstPart->IsCollisionAnim();
}

uint16 ml::SceneAccSeamPart::GetId() const
{
	if (not InstPart)
	{
		return 0;
	}

	return InstPart->GetPartId();
}

const char* ml::SceneAccSeamPart::GetName() const
{
	if (not InstPart)
	{
		return "";
	}

	return InstPart->GetName();
}

void ml::SceneAccSeamPart::GetMatrix(mm::Mat44& OutMatrix)
{
	if (not InstPart)
	{
		return;
	}

	InstPart->GetMatrix(OutMatrix);
}

void ml::SceneAccSeamPart::GetInstanceAnimMatrix(mm::Mat44& OutMatrix)
{
	if (not InstPart)
	{
		return;
	}

	InstPart->GetAnimMatrix(OutMatrix);
}

float ml::SceneAccSeamPart::GetNodeAnimStartTime() const
{
	if (not InstPart)
	{
		return 0.0f;
	}

	return InstPart->GetNodeAnimStartTime();
}

float ml::SceneAccSeamPart::GetNodeAnimDuration() const
{
	if (not InstPart)
	{
		return 0.0f;
	}

	return InstPart->GetNodeAnimDuration();
}

float ml::SceneAccSeamPart::GetNodeAnimTime() const
{
	if (not InstPart)
	{
		return 0.0f;
	}

	return InstPart->GetNodeAnimTime();
}

float ml::SceneAccSeamPart::GetInstanceAnimStartTime() const
{
	if (not InstPart)
	{
		return 0.0f;
	}

	return InstPart->GetInstanceAnimStartTime();
}

float ml::SceneAccSeamPart::GetInstanceAnimDuration() const
{
	if (not InstPart)
	{
		return 0.0f;
	}

	return InstPart->GetInstanceAnimDuration();
}

float ml::SceneAccSeamPart::GetInstanceAnimTime() const
{
	if (not InstPart)
	{
		return 0.0f;
	}

	return InstPart->GetInstanceAnimTime();
}

uint32 ml::SceneAccSeamPart::GetSwitchCount() const
{
	if (not InstPart)
	{
		return 0;
	}

	return InstPart->GetSwitchCount();
}

uint8 ml::SceneAccSeamPart::GetSwitchId(uint32 InIndex) const
{
	if (not InstPart)
	{
		return 0;
	}

	return InstPart->GetSwitchId(InIndex);
}

uint8 ml::SceneAccSeamPart::GetActiveSwitchId() const
{
	if (not InstPart)
	{
		return 0;
	}

	return InstPart->GetActiveSwitchId();
}

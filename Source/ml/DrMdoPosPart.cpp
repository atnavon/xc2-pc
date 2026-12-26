#include "DrMdoPosPart.h"

#include "DrManager.h"
#include "DrMdoPosBinary.h"

ml::DrMdoPosPart::DrMdoPosPart(const void* InBinBase, const ml::bin::DrMdoPosPart* InBinPart)
{
	BinBase = InBinBase;
	BinPart = InBinPart;

	if (InBinPart->Flags & ml::bin::DrMdoPosPartFlag_StartHide)
	{
		if (InBinPart->PartId)
		{
			ml::DrManager::Get().SetHidePartId(InBinPart->PartId, true);
		}
	}
}

ml::DrMdoPosPart::~DrMdoPosPart()
{
}

void ml::DrMdoPosPart::SetInstanceAnimTime(float InTime)
{
}

void ml::DrMdoPosPart::SetNodeAnimTime(float InTime)
{
}

void ml::DrMdoPosPart::SetMatrix(const mm::Mat44& InMatrix)
{
}

void ml::DrMdoPosPart::SetActiveSwitchId(uint8 InId)
{
}

void ml::DrMdoPosPart::GetMatrix(mm::Mat44& OutMatrix) const
{
	if (BinPart->Flags & ml::bin::DrMdoPosPartFlag_Matrix)
	{
		OutMatrix = *BinMatrix;
	}
}

void ml::DrMdoPosPart::GetPrevMatrix(mm::Mat44& OutMatrix) const
{
	if (BinPart->Flags & ml::bin::DrMdoPosPartFlag_Matrix)
	{
		OutMatrix = *BinMatrix;
	}
}

void ml::DrMdoPosPart::GetAnimMatrix(mm::Mat44& OutMatrix) const
{
	if (BinPart->Flags & ml::bin::DrMdoPosPartFlag_Matrix)
	{
		OutMatrix = *BinMatrix;
	}
}

float ml::DrMdoPosPart::GetInstanceAnimTime() const
{
	return 0.0f;
}

float ml::DrMdoPosPart::GetInstanceAnimStartTime() const
{
	return 0.0f;
}

float ml::DrMdoPosPart::GetInstanceAnimDuration() const
{
	return 0.0f;
}

float ml::DrMdoPosPart::GetNodeAnimTime() const
{
	return 0.0f;
}

float ml::DrMdoPosPart::GetNodeAnimStartTime() const
{
	return 0.0f;
}

float ml::DrMdoPosPart::GetNodeAnimDuration() const
{
	return 0.0f;
}

uint32 ml::DrMdoPosPart::GetSwitchCount() const
{
	return 0;
}

uint8 ml::DrMdoPosPart::GetSwitchId(uint32 InIndex) const
{
	return 1;
}

uint8 ml::DrMdoPosPart::GetActiveSwitchId() const
{
	return 0;
}

void ml::DrMdoPosPart::SetupMatrix(const DirectX::XMFLOAT4X4* InBinMatrix)
{
	BinMatrix = InBinMatrix;
}

void ml::DrMdoPosPart::SetAlpha(float InAlpha)
{
	Alpha = InAlpha;
}

bool ml::DrMdoPosPart::IsMatrix() const
{
	return BinPart->Flags & (ml::bin::DrMdoPosPartFlag_InstanceAnim | ml::bin::DrMdoPosPartFlag_Matrix);
}

bool ml::DrMdoPosPart::IsNodeAnim() const
{
	return BinPart->Flags & ml::bin::DrMdoPosPartFlag_NodeAnim;
}

bool ml::DrMdoPosPart::IsInstanceAnim() const
{
	return BinPart->Flags & ml::bin::DrMdoPosPartFlag_InstanceAnim;
}

bool ml::DrMdoPosPart::IsLoop() const
{
	return BinPart->Flags & ml::bin::DrMdoPosPartFlag_Loop;
}

bool ml::DrMdoPosPart::IsRandomStart() const
{
	return BinPart->Flags & ml::bin::DrMdoPosPartFlag_RandomStart;
}

bool ml::DrMdoPosPart::IsSwitch() const
{
	return BinPart->Flags & ml::bin::DrMdoPosPartFlag_Switch;
}

bool ml::DrMdoPosPart::IsCollisionOff() const
{
	return Flags.Test(ml::DrMdoPosPartFlag_CollisionOff);
}

bool ml::DrMdoPosPart::IsCollisionAnim() const
{
	return Flags.Test(ml::DrMdoPosPartFlag_CollisionOffParamAnim);
}

const ml::bin::DrMdoPosPart* ml::DrMdoPosPart::GetBinPart() const
{
	return BinPart;
}

const char* ml::DrMdoPosPart::GetName() const
{
	return mm::Mem::Offset<char>(BinBase, BinPart->NameOffset);
}

uint16 ml::DrMdoPosPart::GetPartId() const
{
	return BinPart->PartId;
}

uint32 ml::DrMdoPosPart::GetInstanceIndex() const
{
	return BinPart->InstanceIndex;
}

float ml::DrMdoPosPart::GetAlpha() const
{
	return Alpha;
}

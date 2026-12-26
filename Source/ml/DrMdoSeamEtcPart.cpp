#include "DrMdoSeamEtcPart.h"

#include "DrManager.h"
#include "DrMdoCtlSeamBinary.h"

ml::DrMdoSeamEtcPart::DrMdoSeamEtcPart(const ml::bin::DrMdoSeamEtcPart* InBinPart)
{
	BinPart = InBinPart;
}

ml::DrMdoSeamEtcPart::~DrMdoSeamEtcPart()
{
}

uint32 ml::DrMdoSeamEtcPart::GetInstanceCount() const
{
	return BinPart->InstanceCount;
}

const char* ml::DrMdoSeamEtcPart::GetName() const
{
	return mm::Mem::Offset<char>(BinPart, BinPart->NameOffset);
}

const char* ml::DrMdoSeamEtcPart::GetEffectName() const
{
	return mm::Mem::Offset<char>(BinPart, BinPart->EffectNameOffset);
}

float ml::DrMdoSeamEtcPart::GetRange() const
{
	return BinPart->Range;
}

float ml::DrMdoSeamEtcPart::GetFadeInStart() const
{
	return BinPart->FadeInStart;
}

float ml::DrMdoSeamEtcPart::GetFadeInEnd() const
{
	return BinPart->FadeInEnd;
}

float ml::DrMdoSeamEtcPart::GetFadeOutStart() const
{
	return BinPart->FadeOutStart;
}

float ml::DrMdoSeamEtcPart::GetFadeOutEnd() const
{
	return BinPart->FadeOutEnd;
}

mm::Mat44 ml::DrMdoSeamEtcPart::GetMatrix(uint32 InInstanceIndex) const
{
	return *mm::Mem::Offset<DirectX::XMFLOAT4X4>(BinPart, BinPart->MatricesOffset, InInstanceIndex);
}

bool ml::DrMdoSeamEtcPart::IsDisp(uint32 InInstanceIndex) const
{
	return not ml::DrManager::Get().IsPartIdHide(*mm::Mem::Offset<uint16>(BinPart, BinPart->PartIdsOffset, InInstanceIndex));
}

#include "GfFieldObjCollectEffect.h"

#include "GfObjAcc.h"

#include "fw/EffectManager.h"
#include "fw/Transform.h"

GfFieldObjCollectEffect::GfFieldObjCollectEffect()
{
}

GfFieldObjCollectEffect::~GfFieldObjCollectEffect()
{
}

void GfFieldObjCollectEffect::Create(const GfFieldObjCollectEffectParams& InParams)
{
	Params = InParams;
	EffectBinDatas[0] = fw::EffectManager::Get().SearchBinData("cmn_200_030", nullptr);
	EffectBinDatas[1] = fw::EffectManager::Get().SearchBinData("cmn_200_031", nullptr);
	EffectBinDatas[2] = fw::EffectManager::Get().SearchBinData("cmn_200_032", nullptr);

	EffectInfos.Initialize(GfMem_Program, InParams.EffectMax);
}

void GfFieldObjCollectEffect::Dispose()
{
	EffectInfos.Finalize();

	Params = GfFieldObjCollectEffectParams();
}

void GfFieldObjCollectEffect::Update(float InDeltaTime)
{
	if (not Params.EffectMax)
	{
		return;
	}

	for (auto Iter = EffectInfos.Iter(); Iter; ++Iter)
	{
		GfFieldObjCollectEffectInfo& EffectInfo = *Iter;

		EffectInfo.Elapsed += InDeltaTime;

		mm::Vec3 TargetPos;

		if (EffectInfo.Elapsed > 0.8f or not GetTargetPos(TargetPos, EffectInfo.TargetObjHandle))
		{
			fw::EffectManager::Get().Dead(EffectInfo.EffectHandle);

			Iter.RemoveCurrent();
		}
		else
		{
			float Alpha = EffectInfo.Elapsed * 1.25f;
			mm::Vec3 TargetMoveVec = TargetPos - EffectInfo.CurvePos3;

			EffectInfo.CurvePos2 += TargetMoveVec;
			EffectInfo.CurvePos3 += TargetMoveVec;

			mm::Vec3 CurvePos;

			CurvePos.X = mm::Math::Bezier(EffectInfo.CurvePos0.X, EffectInfo.CurvePos1.X, EffectInfo.CurvePos2.X, EffectInfo.CurvePos3.X, Alpha);
			CurvePos.Y = mm::Math::Bezier(EffectInfo.CurvePos0.Y, EffectInfo.CurvePos1.Y, EffectInfo.CurvePos2.Y, EffectInfo.CurvePos3.Y, Alpha);
			CurvePos.Z = mm::Math::Bezier(EffectInfo.CurvePos0.Z, EffectInfo.CurvePos1.Z, EffectInfo.CurvePos2.Z, EffectInfo.CurvePos3.Z, Alpha);

			fw::EffectManager::Get().SetPosition(EffectInfo.EffectHandle, CurvePos);
		}
	}
}

void GfFieldObjCollectEffect::CreateEffect(const GfFieldObjCollectEffectCreateParams& InParams)
{
	if (EffectInfos.GetSize() == EffectInfos.GetCapacity())
	{
		return;
	}

	void* EffectBinData = EffectBinDatas[InParams.Rarity];

	if (not EffectBinData)
	{
		return;
	}

	mm::Vec3 TargetPos;

	if (not GetTargetPos(TargetPos, InParams.TargetObjHandle))
	{
		return;
	}

	fw::EffectParams EffectParams;

	mm::Mat44::SetTranslationInline(EffectParams.Matrix, InParams.Position);

	EffectParams.Category = fw::EffectCategory_Field;

	mm::Vec3 Dir = mm::Vec3::Normalize(TargetPos - InParams.Position);
	GfFieldObjCollectEffectInfo& EffectInfo = EffectInfos.Add();

	EffectInfo.CurvePos0 = InParams.Position;
	EffectInfo.CurvePos1 = InParams.Position + (mm::Vec3::UnitY - Dir) * 3.0f;
	EffectInfo.CurvePos2 = TargetPos + (mm::Vec3::UnitY + Dir) * 3.0f;
	EffectInfo.CurvePos3 = TargetPos;
	EffectInfo.TargetObjHandle = InParams.TargetObjHandle;
	EffectInfo.EffectHandle = fw::EffectManager::Get().CreateEfb(EffectBinData, EffectParams);
}

bool GfFieldObjCollectEffect::GetTargetPos(mm::Vec3& OutPos, GfObjHandle InObjHandle) const
{
	GfObjAcc TargetObjAcc(InObjHandle);

	if (TargetObjAcc.IsValidTransform())
	{
		OutPos = TargetObjAcc.GetWorldTransform().Position;
		OutPos.Y += 1.0f;

		return true;
	}

	return false;
}

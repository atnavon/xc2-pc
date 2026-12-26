#include "ParticleManager.h"

#include "ParticleBinary.h"
#include "ParticleEmitter.h"

ui::ParticleManager::ParticleManager()
{
}

ui::ParticleManager::~ParticleManager()
{
	Emitters.DeleteAll(ui::Mem_Proc);
}

void ui::ParticleManager::Update(float InDeltaTime)
{
	for (ui::ParticleEmitter* Emitter : Emitters)
	{
		Emitter->Update(InDeltaTime);
	}
}

ui::ParticleEmitter* ui::ParticleManager::CreateEmitter(const void* InBinData)
{
	ui::ParticleEmitterParams Params;
	const ui::bin::ParticleData* BinData = mm::Cast<ui::bin::ParticleData>(InBinData);

	MM_ASSERT(BinData->Magic == ui::bin::UIP_MAGIC);
	MM_ASSERT(BinData->Version == 0x10000);

	const ui::bin::ParticleParamData* BinParamData = mm::Mem::Offset<ui::bin::ParticleParamData>(BinData, BinData->ParamDataOffset);
	const ui::bin::ParticleParam* BinParams = mm::Mem::Offset<ui::bin::ParticleParam>(BinParamData, sizeof(ui::bin::ParticleParamData));

	for (uint32 i = 0; i < BinParamData->ParamCount; ++i)
	{
		const ui::bin::ParticleParam* BinParam = &BinParams[i];

		switch (BinParam->Type)
		{
			case ui::bin::ParticleParamType_StartScale:
				Params.StartScale[0] = BinParam->Value1;
				Params.StartScale[1] = BinParam->Value2;
				break;
			case ui::bin::ParticleParamType_EndScale:
				Params.EndScale[0] = BinParam->Value1;
				Params.EndScale[1] = BinParam->Value2;
				break;
			case ui::bin::ParticleParamType_StartRotation:
				Params.StartRotation[0] = BinParam->Value1;
				Params.StartRotation[1] = BinParam->Value2;
				break;
			case ui::bin::ParticleParamType_EndRotation:
				Params.EndRotation[0] = BinParam->Value1;
				Params.EndRotation[1] = BinParam->Value2;
				break;
			case ui::bin::ParticleParamType_StartRed:
				Params.StartRed[0] = BinParam->Value1;
				Params.StartRed[1] = BinParam->Value2;
				break;
			case ui::bin::ParticleParamType_StartGreen:
				Params.StartGreen[0] = BinParam->Value1;
				Params.StartGreen[1] = BinParam->Value2;
				break;
			case ui::bin::ParticleParamType_StartBlue:
				Params.StartBlue[0] = BinParam->Value1;
				Params.StartBlue[1] = BinParam->Value2;
				break;
			case ui::bin::ParticleParamType_StartAlpha:
				Params.StartAlpha[0] = BinParam->Value1;
				Params.StartAlpha[1] = BinParam->Value2;
				break;
			case ui::bin::ParticleParamType_EndRed:
				Params.EndRed[0] = BinParam->Value1;
				Params.EndRed[1] = BinParam->Value2;
				break;
			case ui::bin::ParticleParamType_EndGreen:
				Params.EndGreen[0] = BinParam->Value1;
				Params.EndGreen[1] = BinParam->Value2;
				break;
			case ui::bin::ParticleParamType_EndBlue:
				Params.EndBlue[0] = BinParam->Value1;
				Params.EndBlue[1] = BinParam->Value2;
				break;
			case ui::bin::ParticleParamType_EndAlpha:
				Params.EndAlpha[0] = BinParam->Value1;
				Params.EndAlpha[1] = BinParam->Value2;
				break;
			case ui::bin::ParticleParamType_Duration:
				Params.Duration = BinParam->Value1;
				break;
			case ui::bin::ParticleParamType_Life:
				Params.Life[0] = BinParam->Value1;
				Params.Life[1] = BinParam->Value2;
				break;
			case ui::bin::ParticleParamType_EmitCount:
				Params.EmitCount = BinParam->Value1;
				break;
			case ui::bin::ParticleParamType_EmitAngle:
				Params.EmitAngle[0] = BinParam->Value1;
				Params.EmitAngle[1] = BinParam->Value2;
				break;
			case ui::bin::ParticleParamType_EmitSpeed:
				Params.EmitSpeed[0] = BinParam->Value1;
				Params.EmitSpeed[1] = BinParam->Value2;
				break;
			case ui::bin::ParticleParamType_EmitSpreadX:
				Params.EmitSpreadX = BinParam->Value1;
				break;
			case ui::bin::ParticleParamType_EmitSpreadY:
				Params.EmitSpreadY = BinParam->Value1;
				break;
			case ui::bin::ParticleParamType_AccelerationX:
				Params.AccelerationX = BinParam->Value1;
				break;
			case ui::bin::ParticleParamType_AccelerationY:
				Params.AccelerationY = BinParam->Value1;
				break;
			case ui::bin::ParticleParamType_LinearImpulse:
				Params.LinearImpulse[0] = BinParam->Value1;
				Params.LinearImpulse[1] = BinParam->Value2;
				break;
			case ui::bin::ParticleParamType_AngularImpulse:
				Params.AngularImpulse[0] = BinParam->Value1;
				Params.AngularImpulse[1] = BinParam->Value2;
				break;
		}
	}

	ui::ParticleEmitter* Emitter = mm::New<ui::ParticleEmitter>(MM_TAG_ALLOC(ui::Mem_Proc), Params);

	Emitters.Add(Emitter);

	return Emitter;
}

void ui::ParticleManager::RemoveEmitter(ui::ParticleEmitter* InEmitter)
{
	Emitters.Delete(ui::Mem_Proc, InEmitter);
}

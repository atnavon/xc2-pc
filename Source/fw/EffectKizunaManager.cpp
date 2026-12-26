#include "EffectKizunaManager.h"

#include "BdatManager.h"
#include "EffectManager.h"
#include "RenderResource.h"

#include "bdat/Sheet.h"

#include "grlib/Texture.h"

#include "ml/DrMdoCtlObj.h"

#include "ptlib/EmitterManager.h"

fw::EffectKizunaManager::EffectKizunaManager()
{
}

fw::EffectKizunaManager::~EffectKizunaManager()
{
	DestroyResources();
}

void fw::EffectKizunaManager::Update(const fw::UpdateInfo& InUpdateInfo)
{
	float DeltaFrame = ml::TimeToFrame(InUpdateInfo.ElapsedRealTime);
	uint32 StepCount = mm::Math::Ceil(DeltaFrame);

	for (uint32 i = 0; i < KIZUNA_LINK_MAX; ++i)
	{
		fw::EffectKizunaLink& Link = Links[i];

		if (Link.bActive and Link.Params)
		{
			if (not bPause)
			{
				for (uint32 j = 0; j < StepCount; ++j)
				{
					UpdateLink(Link, DeltaFrame / StepCount);
				}

				ptlib::KizunaLinkParams Params;

				Params.ScrollU = Link.Scroll.X;
				Params.ScrollV = Link.Scroll.Y;
				Params.TilingU = Link.Params->TilingU;
				Params.TilingV = Link.Params->TilingV;
				Params.Bloom = Link.Params->Bloom;
				Params.Color1 = Link.Params->Color1;
				Params.Color2 = Link.Params->Color2;
				Params.FadeIndex = KIZUNA_POINT_MAX - mm::Math::Ceil(Link.FadeElapsed);
				Params.Texture = Link.Params->Texture;
				Params.bDisp = Link.bDisp;

				for (uint32 j = 0; j < KIZUNA_POINT_MAX; ++j)
				{
					Params.Points[j] = Link.Points[j];

					if (Link.FadeElapsed >= KIZUNA_POINT_MAX)
					{
						float Angle = mm::Math::Sin((j * MM_PI) / (KIZUNA_POINT_MAX - 2));
						float Distance = mm::Vec3::Distance(Link.Points[0], Params.Points[j]);

						float Speed = Link.Params->WaveSpeed * Link.Elapsed * 0.25f;
						float Cos1 = cosf((Speed * 0.3f) + (Distance * Link.Params->WaveInterval * 1.5f));
						float Cos2 = cosf((Speed * 0.5f) + (Distance * Link.Params->WaveInterval * 2.1f));
						float Cos3 = cosf((Speed * 0.8f) + (Distance * Link.Params->WaveInterval * 3.1f));

						Params.Points[j].Y += Link.Params->WavePower * Angle * Cos1 * Cos2 * Cos3 * 0.1f;
					}
				}

				ptlib::EmitterManager::Get().SetKizunaLinkParams(i, Params);
			}
		}
		else
		{
			ptlib::EmitterManager::Get().SetKizunaLinkParams(i, ptlib::KizunaLinkParams());
		}
	}
}

void fw::EffectKizunaManager::UpdateResourceLoad()
{
	static constexpr const char* CommonPath = "effect/common/";
	static constexpr const char* KizunaLinkSheetName = "EFF_KizunaLink";

	bool bContinue = true;

	switch (LoadState)
	{
		case fw::EffectKizunaLoadState_None:
		{
			const bdat::Sheet* KizunaLinkSheet = fw::BdatManager::GetSheet(KizunaLinkSheetName);

			if (not KizunaLinkSheet)
			{
				bContinue = false;

				break;
			}

			for (uint32 IterKizunaLinkId : KizunaLinkSheet)
			{
				const char* Name = KizunaLinkSheet->GetStringCheck("Texture", IterKizunaLinkId);

				fw::EffectKizunaLinkParams& Params = ParamTable.Add();

				Params.WaveSpeed = KizunaLinkSheet->GetInt16Check("WaveSpeed", IterKizunaLinkId) / 100.0f;
				Params.WavePower = KizunaLinkSheet->GetInt16Check("WavePower", IterKizunaLinkId) / 100.0f;
				Params.WaveInterval = KizunaLinkSheet->GetInt16Check("WaveInterval", IterKizunaLinkId) / 100.0f;
				Params.TilingU = KizunaLinkSheet->GetInt16Check("UTiling", IterKizunaLinkId) / 100.0f;
				Params.TilingV = KizunaLinkSheet->GetInt16Check("VTiling", IterKizunaLinkId) / 100.0f;
				Params.ScrollU = KizunaLinkSheet->GetInt16Check("UScroll", IterKizunaLinkId) / 100.0f;
				Params.ScrollV = KizunaLinkSheet->GetInt16Check("VScroll", IterKizunaLinkId) / 100.0f;
				Params.Bloom = KizunaLinkSheet->GetInt16Check("Bloom", IterKizunaLinkId) / 100.0f;
				Params.Color1.R = KizunaLinkSheet->GetUInt8Check("Red1", IterKizunaLinkId);
				Params.Color1.G = KizunaLinkSheet->GetUInt8Check("Green1", IterKizunaLinkId);
				Params.Color1.B = KizunaLinkSheet->GetUInt8Check("Blue1", IterKizunaLinkId);
				Params.Color1.A = KizunaLinkSheet->GetUInt8Check("Alpha1", IterKizunaLinkId);
				Params.Color2.R = KizunaLinkSheet->GetUInt8Check("Red2", IterKizunaLinkId);
				Params.Color2.G = KizunaLinkSheet->GetUInt8Check("Green2", IterKizunaLinkId);
				Params.Color2.B = KizunaLinkSheet->GetUInt8Check("Blue2", IterKizunaLinkId);
				Params.Color2.A = KizunaLinkSheet->GetUInt8Check("Alpha2", IterKizunaLinkId);
				Params.Resource = fw::RenderResource::Request(fw::EffectManager::Get().GetResMem(), mm::Str256::Format("%skizuna/%s.witex", CommonPath, Name));
			}

			break;
		}
		case fw::EffectKizunaLoadState_WaitLoad:
		{
			for (const fw::EffectKizunaLinkParams& Params : ParamTable)
			{
				bContinue &= Params.Resource->IsLoaded();
			}

			break;
		}
		default:
		{
			bContinue = false;

			break;
		}
	}

	if (bContinue)
	{
		LoadState++;
	}
}

void fw::EffectKizunaManager::UpdateDraw()
{
	if (LoadState == fw::EffectKizunaLoadState_Setup)
	{
		for (fw::EffectKizunaLinkParams& Params : ParamTable)
		{
			if (Params.Resource and Params.Resource->GetAssetSize())
			{
				grlib::TextureSwizzle Swizzle[4] =
				{
					grlib::TextureSwizzle_One,
					grlib::TextureSwizzle_One,
					grlib::TextureSwizzle_One,
					grlib::TextureSwizzle_Red,
				};

				Params.Texture = mm::New<grlib::Texture>(MM_TAG_ALLOC(fw::Mem_Proc));
				Params.Texture->Initialize(Params.Resource->GetAssetData(), Params.Resource->GetAssetSize(), grlib::TextureUsageFlag_Texture, Swizzle);
			}
		}

		LoadState = fw::EffectKizunaLoadState_Done;
	}
}

void fw::EffectKizunaManager::DestroyResources()
{
	for (fw::EffectKizunaLinkParams& Params : ParamTable)
	{
		mm::Delete(fw::Mem_Proc, Params.Texture);
		mm::Release(Params.Resource);
	}

	ParamTable.Clear();
}

void fw::EffectKizunaManager::SetPause(bool bInEnable)
{
	bPause = bInEnable;
}

fw::EffectHandle fw::EffectKizunaManager::Create()
{
	for (uint32 i = 0; i < KIZUNA_LINK_MAX; ++i)
	{
		fw::EffectKizunaLink& Link = Links[i];

		if (not Link.bActive)
		{
			new (&Link) fw::EffectKizunaLink();

			for (uint32 j = 0; j < KIZUNA_POINT_MAX; ++j)
			{
				Link.Points[j] = mm::Vec3(0.0f, 0.0f, mm::Math::FDiv(j, KIZUNA_POINT_MAX));
				Link.PrevPoints[j] = Link.Points[j];
				Link.Velocity[j] = mm::Vec3::Zero;
			}

			Link.bDisp = true;
			Link.bReset = true;
			Link.FadeElapsed = 0.0f;
			Link.Elapsed = mm::ThreadRand::Float(MM_PI);
			Link.bActive = true;

			fw::EffectHandle Handle;

			Handle.KizunaLink = 1;
			Handle.Key = i;

			return Handle;
		}
	}

	return fw::EffectHandle();
}

void fw::EffectKizunaManager::Destroy(fw::EffectHandle InHandle)
{
	if (not InHandle.KizunaLink)
	{
		return;
	}

	fw::EffectKizunaLink& Link = Links[InHandle.Key];

	Link.bActive = false;
	Link.StartPoint = mm::Vec3::Zero;
	Link.EndPoint = mm::Vec3::Zero;
}

void fw::EffectKizunaManager::Update(fw::EffectHandle InHandle, const mm::Vec3& InStartPos, const mm::Vec3& InEndPos, uint32 InStage)
{
	if (not InHandle.KizunaLink)
	{
		return;
	}

	fw::EffectKizunaLink& Link = Links[InHandle.Key];

	Link.StartPoint = InStartPos;
	Link.EndPoint = InEndPos;
	Link.Params = &ParamTable[mm::Math::Max(InStage, 1) - 1];
}

void fw::EffectKizunaManager::UpdateLink(fw::EffectKizunaLink& InLink, float InDeltaFrame)
{
	float MoveRate = mm::Math::RateAlpha(0.4f, InDeltaFrame) * 0.5f;
	float Damping = mm::Math::Pow(0.85f, InDeltaFrame);
	float VelocityRate = (1.0f - Damping) * 0.85f / 0.15f;

	if (InLink.bReset)
	{
		for (uint32 i = 0; i < KIZUNA_POINT_MAX; ++i)
		{
			InLink.Points[i] = mm::Vec3::Lerp(InLink.StartPoint, InLink.EndPoint, mm::Math::FDiv(i, KIZUNA_POINT_MAX));
		}

		for (uint32 i = 0; i < KIZUNA_POINT_MAX; ++i)
		{
			InLink.PrevPoints[i] = InLink.Points[i];
		}

		InLink.bReset = false;
	}
	else
	{
		InLink.Points[0] = InLink.StartPoint;
		InLink.Points[KIZUNA_POINT_MAX - 1] = InLink.EndPoint;
	}

	for (uint32 i = 0; i < KIZUNA_POINT_MAX; ++i)
	{
		InLink.Points[i].Y = InLink.Points[i].Y - (InLink.GravityScale * 0.98f * InDeltaFrame);
	}

	for (uint32 i = 0; i < KIZUNA_POINT_MAX; ++i)
	{
		InLink.Points[i] += InLink.Velocity[i] * InDeltaFrame;
	}

	for (uint32 i = 0; i < 10; ++i)
	{
		InLink.Points[0] = InLink.StartPoint;
		InLink.Points[KIZUNA_POINT_MAX - 1] = InLink.EndPoint;
		InLink.PrevPoints[0] = InLink.StartPoint;
		InLink.PrevPoints[KIZUNA_POINT_MAX - 1] = InLink.EndPoint;

		for (uint32 j = 0; j < KIZUNA_POINT_MAX - 1; ++j)
		{
			float Length;
			mm::Vec3 Dir = mm::Vec3::Normalize(InLink.Points[j + 1] - InLink.Points[j], Length);

			if (Length > 0.0f)
			{
				mm::Vec3 Move = Dir * (mm::Math::Rcp(KIZUNA_POINT_MAX) - Length) * MoveRate;

				InLink.Points[j] -= Move;
				InLink.Points[j + 1] += Move;
			}
		}
	}

	for (uint32 i = 0; i < KIZUNA_POINT_MAX; ++i)
	{
		mm::Vec3 Velocity = (InLink.Points[i] - InLink.PrevPoints[i]) / InDeltaFrame;

		InLink.Velocity[i] = InLink.Velocity[i] * Damping + (Velocity - InLink.Velocity[i]) * VelocityRate;
	}

	InLink.Points[0] = InLink.StartPoint;
	InLink.Points[KIZUNA_POINT_MAX - 1] = InLink.EndPoint;

	for (uint32 i = 0; i < KIZUNA_POINT_MAX; ++i)
	{
		InLink.PrevPoints[i] = InLink.Points[i];
	}

	InLink.Elapsed += InDeltaFrame;
	InLink.FadeElapsed = mm::Math::Min(InLink.FadeElapsed + InDeltaFrame, (float)KIZUNA_POINT_MAX);
	InLink.Scroll = mm::Vec2::Wrap(InLink.Scroll + mm::Vec2(InLink.Params->ScrollU, InLink.Params->ScrollV) * InDeltaFrame, mm::Vec2(-100.0f), mm::Vec2(100.0f));
}

bool fw::EffectKizunaManager::IsResourceLoaded() const
{
	return LoadState == fw::EffectKizunaLoadState_Done;
}

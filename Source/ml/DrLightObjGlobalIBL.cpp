#include "DrLightObjGlobalIBL.h"

#include "DrCalcManager.h"
#include "DrCalcViewManager.h"
#include "DrGlobalIBLPack.h"
#include "DrGlobalIBLPackBinary.h"
#include "DrManager.h"
#include "DrPostParams.h"
#include "DrSHUtil.h"

#include "grlib/BufferWriter.h"
#include "grlib/ColorTarget.h"

ml::DrLightObjGlobalIBL::DrLightObjGlobalIBL()
{
}

ml::DrLightObjGlobalIBL::~DrLightObjGlobalIBL()
{
	mm::DeleteN(ml::DrManager::Get().GetClassMem(), Meshes, MeshCount);
}

void ml::DrLightObjGlobalIBL::Initialize(const void* InBinBase, const ml::bin::DrMdoGlobalIBLPackLight* InBinData, uint32 InIndex, ml::DrGlobalIBLPack* InPack)
{
	const ml::DrPostParams& PostParams = ml::DrManager::Get().GetPostParams();

	Name = mm::Mem::Offset<char>(InBinBase, InBinData->NameOffset);
	Pack = InPack;
	Priority = InBinData->Priority;
	Index = InIndex;
	TextureCount = InBinData->TextureCount;
	MeshCount = InBinData->MeshCount;

	Meshes = mm::NewN<ml::DrLightObjGlobalIBLMesh>(MM_TAG_ALLOC(ml::DrManager::Get().GetClassMem()), InBinData->MeshCount);

	for (uint32 i = 0; i < InBinData->MeshCount; ++i)
	{
		const ml::bin::DrMdoGlobalIBLPackMesh* BinMesh = mm::Mem::Offset<ml::bin::DrMdoGlobalIBLPackMesh>(InBinBase, InBinData->MeshesOffset, i);
		ml::DrLightObjGlobalIBLMesh& Mesh = Meshes[i];

		Mesh.VertexBuffer.Initialize(Pack->GetMeshDataBuffer(), BinMesh->VertexDataOffset, BinMesh->VertexDataCount, BinMesh->VertexDataStride);

		grlib::IndexType IndexType;

		if (BinMesh->IndexDataStride == sizeof(uint16))
		{
			IndexType = grlib::IndexType_Int16;
		}
		else
		{
			IndexType = grlib::IndexType_Int32;
		}

		Mesh.IndexBuffer.Initialize(Pack->GetMeshDataBuffer(), BinMesh->IndexDataOffset, BinMesh->IndexDataCount, grlib::PrimitiveType_TriangleList, IndexType);

		grlib::OcclusionQueryFlags OcclusionQueryFlags = grlib::OcclusionQueryFlag_None;

		switch (PostParams.IBLPrepassMode)
		{
			case 1:
				OcclusionQueryFlags = grlib::OcclusionQueryFlag_GpuRead;
				break;
			case 2:
				OcclusionQueryFlags = grlib::OcclusionQueryFlag_ConditionalRendering;
				break;
		}

		Mesh.PrepassOcclusionQuery.Initialize(OcclusionQueryFlags);

		Mesh.WorldMatrix = BinMesh->WorldMatrix;
		Mesh.InvWorldMatrix = mm::Mat44::Invert(Mesh.WorldMatrix);
		Mesh.BoundsRadius = BinMesh->BoundsRadius;
		Mesh.BoundsMin = BinMesh->BoundsMin;
		Mesh.BoundsMax = BinMesh->BoundsMax;
		Mesh.BoundsCenter = (Mesh.BoundsMin + Mesh.BoundsMax) * 0.5f;
		Mesh.FadeShape = BinMesh->FadeShape;

		Mesh.FadeDir = BinMesh->FadeDir;

		if (Mesh.FadeDir)
		{
			mm::Vec4 FadeOuter = mm::Vec4::One;
			mm::Vec4 FadeInner = mm::Vec4::One;

			if (Mesh.FadeShape == 2)
			{
				FadeInner.X = FadeOuter.X * 0.95f;
				FadeInner.Y = FadeOuter.Y * 0.95f;
				FadeInner.Z = FadeOuter.Z * 0.95f;
			}
			else if (Mesh.FadeShape == 3)
			{
				FadeInner.X = FadeOuter.X * 0.95f;
				FadeInner.Z = FadeOuter.Z * 0.95f;
			}

			const ml::bin::DrMdoGlobalIBLPackMeshFadeParams* BinFadeParams = mm::Mem::Offset<ml::bin::DrMdoGlobalIBLPackMeshFadeParams>(InBinBase, BinMesh->FadeParamsOffset);

			Mesh.FadePos = BinFadeParams->Pos;
			Mesh.bFadeInvert = BinFadeParams->Flags & ml::bin::DrMdoGlobalIBLPackMeshFadeParamsFlag_Invert;
			Mesh.FadeMul = mm::Vec4::Zero;
			Mesh.FadeCenter = mm::Vec4::Zero;

			mm::Vec4 FadeCenter = mm::Vec4(BinFadeParams->Center, 1.0f);
			mm::Vec4 FadeMul = FadeOuter / FadeInner;
			mm::Vec4 FadeScale = FadeOuter / ((FadeOuter - FadeCenter) + (FadeOuter * 0.00001f));
			mm::Vec4 FadePosMul = mm::Vec4::One;
			mm::Vec4 FadePosCenter = mm::Vec4::Zero;

			if (Mesh.FadePos == 1)
			{
				FadePosCenter.Y = 0.5f;
				FadePosMul.Y = 0.5f;

				if (Mesh.FadeDir == 1)
				{
					FadePosCenter.X = 0.5f;
					FadePosCenter.Z = 0.5f;
					FadePosMul.X = 0.5f;
					FadePosMul.Z = 0.5f;
				}
			}

			Mesh.FadeMul = FadePosMul * FadeMul * FadeScale;
			Mesh.FadeCenter = (FadePosCenter - FadeCenter) * FadeScale;
		}
	}

	BoundsRadius = InBinData->BoundsRadius;
	BoundsMin = InBinData->BoundsMin;
	BoundsMax = InBinData->BoundsMax;

	for (uint32 i = 0; i < InBinData->TextureCount; ++i)
	{
		const ml::bin::DrMdoGlobalIBLPackTexture* BinTexture = mm::Mem::Offset<ml::bin::DrMdoGlobalIBLPackTexture>(InBinBase, InBinData->TexturesOffset, i);

		Textures[i].Initialize(mm::Mem::Offset(InBinBase, BinTexture->DataOffset), BinTexture->DataSize, grlib::TextureUsageFlag_Texture);
	}

	Position = InBinData->Position;
	AmbientColor = mm::Col3(InBinData->AmbientColor) * mm::Col3(InBinData->AmbientIntensity);
	SkyIntensity = InBinData->SkyIntensity;
	SunIntensity = InBinData->SunIntensity;

	for (uint32 i = 0; i < InBinData->SHChannelCount; ++i)
	{
		const float* BinSHChannel = mm::Mem::Offset<float>(InBinBase, InBinData->SHChannelsOffset, i * SH_COEFFICIENT_COUNT * 4);
		float SHChannel[3][SH_COEFFICIENT_COUNT];

		mm::Mem::CopyN(SHChannel[0], BinSHChannel, 3 * SH_COEFFICIENT_COUNT);

		for (uint32 j = 0; j < 3; ++j)
		{
			mm::Mat44& SHMatrix = SHMatrices[i][j];
			float* SHCoefficients = SHChannel[j];

			SHMatrix.S.X = SHCoefficients[8] * 0.42904f;
			SHMatrix.S.Y = SHCoefficients[4] * 0.42904f;
			SHMatrix.S.Z = SHCoefficients[7] * 0.42904f;
			SHMatrix.S.W = SHCoefficients[3] * 0.51166f;
			SHMatrix.U.X = SHCoefficients[4] * 0.42904f;
			SHMatrix.U.Y = SHCoefficients[8] * -0.42904f;
			SHMatrix.U.Z = SHCoefficients[5] * 0.42904f;
			SHMatrix.U.W = SHCoefficients[1] * 0.51166f;
			SHMatrix.F.X = SHCoefficients[7] * 0.42904f;
			SHMatrix.F.Y = SHCoefficients[5] * 0.42904f;
			SHMatrix.F.Z = SHCoefficients[6] * 0.74313f;
			SHMatrix.F.W = SHCoefficients[2] * 0.51166f;
			SHMatrix.O.X = SHCoefficients[3] * 0.51166f;
			SHMatrix.O.Y = SHCoefficients[1] * 0.51166f;
			SHMatrix.O.Z = SHCoefficients[2] * 0.51166f;
			SHMatrix.O.W = (SHCoefficients[0] * 0.88623f) + (SHCoefficients[6] * -0.24771f);
		}
	}

	static float I1 = mm::Math::Rcp(mm::Math::Sqrt(6.0f));
	static float I2 = mm::Math::Rcp(mm::Math::Sqrt(3.0f));
	static float I3 = mm::Math::Rcp(mm::Math::Sqrt(2.0f));
	static float I4 = mm::Math::Rcp(mm::Math::Sqrt(1.5f));

	mm::Vec4 IrradianceCoefficients[] =
	{
		mm::Vec4(-I1, I2, -I3, 1.0f),
		mm::Vec4(-I1, I2, I3, 1.0f),
		mm::Vec4(I4, I2, 0.0f, 1.0f),
		mm::Vec4(0.0f, -1.0f, 0.0f, 1.0f),
	};

	for (uint32 i = 0; i < 4; ++i)
	{
		IrradianceValues[i * 4 + 0] = ml::DrSHUtil::CalcIrradiance(SHMatrices[ml::DrGlobalIBLSHChannel_Sun][0], IrradianceCoefficients[i]);
		IrradianceValues[i * 4 + 1] = ml::DrSHUtil::CalcIrradiance(SHMatrices[ml::DrGlobalIBLSHChannel_Sun][1], IrradianceCoefficients[i]);
		IrradianceValues[i * 4 + 2] = ml::DrSHUtil::CalcIrradiance(SHMatrices[ml::DrGlobalIBLSHChannel_Sun][2], IrradianceCoefficients[i]);
		IrradianceValues[i * 4 + 3] = ml::DrSHUtil::CalcIrradiance(SHMatrices[ml::DrGlobalIBLSHChannel_FogSky][2], IrradianceCoefficients[i]);
	}

	InvWorldMatrix = mm::Mat44::Invert(InBinData->WorldMatrix);
}

void ml::DrLightObjGlobalIBL::Update()
{
	OcclusionQuerySamplesPassed = 0;

	for (uint32 i = 0; i < MeshCount; ++i)
	{
		ml::DrLightObjGlobalIBLMesh& Mesh = Meshes[i];

		Mesh.OcclusionQuery.Update();

		OcclusionQuerySamplesPassed += Mesh.OcclusionQuery.GetSamplesPassed();
	}

	const ml::DrCalcViewManager& ViewManager = ml::DrManager::Get().GetCalcManager().GetViewManager();
	mm::Vec3 BoundsCenter = (BoundsMin + BoundsMax) * 0.5f;

	bDisp = false;

	if (ViewManager.GetFrustumClipper().ClipTestSphere(BoundsCenter, BoundsRadius))
	{
		for (uint32 i = 0; i < MeshCount; ++i)
		{
			ml::DrLightObjGlobalIBLMesh& Mesh = Meshes[i];

			if (ViewManager.GetFrustumClipper().ClipTestSphere(Mesh.BoundsCenter, Mesh.BoundsRadius))
			{
				bDisp = true;
				Mesh.bDisp = true;

				float CameraDistance = mm::Vec3::Distance(ViewManager.GetCameraPos(), Mesh.BoundsCenter);
				float CameraTanHalfFov = mm::Math::Tan(ViewManager.GetFov() * 0.5f);
				float CameraAngleRadius = ViewManager.GetNear() * mm::Math::Sqrt(mm::Math::Sqr(CameraTanHalfFov) + mm::Math::Sqr(CameraTanHalfFov * ViewManager.GetAspect()) + 1.0f);

				Mesh.bInside = CameraDistance <= Mesh.BoundsRadius + CameraAngleRadius + 0.01f;
			}
			else
			{
				Mesh.bDisp = false;
				Mesh.bInside = false;
			};
		}
	}

	for (uint32 i = 0; i < MeshCount; ++i)
	{
		ml::DrLightObjGlobalIBLMesh& Mesh = Meshes[i];

		Mesh.FadeCenter.W = Mesh.BoundsRadius + mm::Vec3::Dot(Mesh.BoundsCenter - ViewManager.GetCameraPos(), ViewManager.GetCameraDir()) + 0.01f;
	}
}

bool ml::DrLightObjGlobalIBL::IsInRange(const mm::Vec3& InCameraPos) const
{
	if (not mm::Vec3::IsWithin(InCameraPos, BoundsMin, BoundsMax))
	{
		return false;
	}

	for (uint32 i = 0; i < MeshCount; ++i)
	{
		ml::DrLightObjGlobalIBLMesh& Mesh = Meshes[i];

		if (not mm::Vec3::IsWithin(InCameraPos, Mesh.BoundsMin, Mesh.BoundsMax))
		{
			continue;
		}

		mm::Vec3 LocalCameraPos = mm::Mat44::TransformPos(Mesh.InvWorldMatrix, InCameraPos);

		switch (Mesh.FadeShape)
		{
			case 0:
			{
				return true;
			}
			case 1:
			{
				if (mm::Vec3::IsWithin(LocalCameraPos, mm::Vec3(-1.0f), mm::Vec3::One))
				{
					return true;
				}

				break;
			}
			case 2:
			{
				if (mm::Vec3::LengthSqr(LocalCameraPos) <= 1.0f)
				{
					return true;
				}

				break;
			}
			case 3:
			{
				if (mm::Math::IsWithin(LocalCameraPos.Y, -1.0f, 1.0f) and mm::Vec3::LengthSqrXZ(LocalCameraPos) <= 1.0f)
				{
					return true;
				}

				break;
			}
		}
	}

	return false;
}

float ml::DrLightObjGlobalIBL::CalcSimilarity(ml::DrLightObjGlobalIBL* InOtherLightObj) const
{
	float Similarity = 0.0f;

	for (uint32 i = 0; i < 16; ++i)
	{
		Similarity += mm::Math::Abs(IrradianceValues[i] - InOtherLightObj->IrradianceValues[i]);
	}

	return Similarity;
}

void ml::DrLightObjGlobalIBL::SetMultiIBLRequestFrame(uint64 InFrame)
{
	MultiIBLRequestFrame = InFrame;
}

bool ml::DrLightObjGlobalIBL::IsDisp() const
{
	return bDisp;
}

const char* ml::DrLightObjGlobalIBL::GetName() const
{
	return Name;
}

uint32 ml::DrLightObjGlobalIBL::GetPriority() const
{
	return Priority;
}

uint32 ml::DrLightObjGlobalIBL::GetOcclusionQuerySamplesPassed() const
{
	return OcclusionQuerySamplesPassed;
}

uint64 ml::DrLightObjGlobalIBL::GetMultiIBLRequestFrame() const
{
	return MultiIBLRequestFrame;
}

uint32 ml::DrLightObjGlobalIBL::GetMeshCount() const
{
	return MeshCount;
}

uint32 ml::DrLightObjGlobalIBL::GetTextureCount() const
{
	return TextureCount;
}

ml::DrLightObjGlobalIBLMesh& ml::DrLightObjGlobalIBL::GetMesh(uint32 InIndex)
{
	MM_ASSERT(InIndex < MeshCount);

	return Meshes[InIndex];
}

const grlib::Texture* ml::DrLightObjGlobalIBL::GetTexture(uint32 InIndex) const
{
	MM_ASSERT(InIndex < TextureCount);

	return &Textures[InIndex];
}

mm::Col3 ml::DrLightObjGlobalIBL::GetAmbientColor() const
{
	return AmbientColor;
}

float ml::DrLightObjGlobalIBL::GetSunIntensity() const
{
	return SunIntensity;
}

float ml::DrLightObjGlobalIBL::GetSkyIntensity() const
{
	return SkyIntensity;
}

const mm::Mat44& ml::DrLightObjGlobalIBL::GetSHMatrix(ml::DrGlobalIBLSHChannel InChannel, uint32 InColorIndex) const
{
	return SHMatrices[InChannel][InColorIndex];
}

mm::Vec3 ml::DrLightObjGlobalIBL::GetPosition() const
{
	return Position;
}

const mm::Mat44& ml::DrLightObjGlobalIBL::GetInvWorldMatrix() const
{
	return InvWorldMatrix;
}

#include "Model.h"

#include "Manager.h"
#include "ModelData.h"
#include "ModelDataBinary.h"
#include "ObjManager.h"

#include "grlib/BufferWriter.h"

#include "ml/DrManager.h"

cloud::Model::Model()
{
	UniformBlock.Initialize(0xF0, grlib::BufferUsageFlag_Uniform, grlib::BufferAccessFlag_Write);
	UniformBlock.SetDebugName("Cloud model");
}

cloud::Model::~Model()
{
}

void cloud::Model::Initialize(cloud::ModelData* InModelData, const void* InBinBase, const cloud::bin::Model* InBinPart)
{
	ModelData = InModelData;
	MeshIndex = InBinPart->MeshIndex;
	BinPart = InBinPart;
	Name = mm::Mem::Offset<char>(InBinBase, InBinPart->NameOffset);
}

void cloud::Model::Update(const mm::Vec3& InScrollVector)
{
	mm::Vec3 ScrollSpeed(BinPart->SideScrollSpeed, BinPart->UpScrollSpeed, BinPart->SideScrollSpeed);
	float Scale = BinPart->Roughness * 0.05f;

	ScrollPos1 += InScrollVector * ScrollSpeed * Scale;
	ScrollPos2 += InScrollVector * ScrollSpeed * Scale * 10.0f;

	if (BinPart->NoiseEnable == 1)
	{
		cloud::ClampNoise2(ScrollPos1);
	}
	else
	{
		cloud::ClampNoise1(ScrollPos1);
	}

	cloud::ClampNoise2(ScrollPos2);

	UpdateUniform(ScrollPos1, ScrollPos2);
}

void cloud::Model::UpdateUniform(const mm::Vec3& InScrollPos1, const mm::Vec3& InScrollPos2)
{
	cloud::Manager& CloudManager = cloud::Manager::Get();
	const cloud::ObjParams& Params = CloudManager.GetObjManager().GetParams();

	float MaxX = BinPart->Max.x;
	float MaxY = BinPart->Max.y;
	float MinX = BinPart->Min.x;
	float MinY = BinPart->Min.y;
	float Scale = BinPart->Roughness * 0.05f;

	grlib::BufferWriter Writer(UniformBlock.GetBuffer());

	Writer.Vec4(BinPart->Depth, 1.0f / BinPart->Depth, 0.0f, 0.0f);
	Writer.Vec4(Params.Far - Params.Near, Params.Far * Params.Near, Params.Far, 0.0f);
	Writer.Vec4(BinPart->Brightness , BinPart->NoiseBorder1, BinPart->NoiseBorder2, BinPart->NoiseFrequency * 6.0f);
	Writer.Vec4(BinPart->Density * 20.0f , Scale, BinPart->Thickness * 8.0f, -BinPart->Expansion);
	Writer.Vec4((1.0f / BinPart->NoiseSideFactor) * 0.05f, (1.0f / BinPart->NoiseUpFactor) * 0.05f, BinPart->NoiseThreshold, 0.0f);
	Writer.Vec4(InScrollPos1.X, InScrollPos1.Y, InScrollPos1.Z, Params.PlaneHeight);
	Writer.Vec4(InScrollPos2.X, InScrollPos2.Y, InScrollPos2.Z, 0.0f);

	mm::Vec3 Position(BinPart->BoundsCenter);
	mm::Mat44 InvWorldMatrix(BinPart->InvWorldMatrix);
	mm::Vec3 LocalViewDir = mm::Mat44::TransformDir(InvWorldMatrix, Params.CameraPos - Position);
	mm::Vec3 LocalSunDir = mm::Mat44::TransformDir(InvWorldMatrix, Params.SunDirection);

	Writer.Mat34Transpose(BinPart->InvWorldMatrix);
	Writer.Vec4(Position.X, Position.Y, Position.Z, BinPart->Distance);
	Writer.Vec4(LocalViewDir.X, LocalViewDir.Y, LocalViewDir.Z, 0.0f);
	Writer.Vec4(LocalSunDir.X, LocalSunDir.Y, LocalSunDir.Z, 0.0f);
	Writer.Vec4(MaxX * Scale, MaxY * Scale, MinX * Scale, MinY * Scale);
	Writer.Vec4(MaxX, MinX, MaxY, MinY);

	UniformBlock.Flush();
}

void cloud::Model::Render()
{
	GRL_DRAW_SCOPE(Name);

	ModelData->Render(MeshIndex);
}

bool cloud::Model::IsDisp() const
{
	if (not ModelData->IsDisp())
	{
		return false;
	}

	return not ml::DrManager::Get().IsPartIdHide(BinPart->PartId);
}

uint8 cloud::Model::GetNoiseMode() const
{
	return BinPart->NoiseEnable + 1;
}

uint8 cloud::Model::GetRenderMode() const
{
	return BinPart->RenderMode;
}

grlib::Buffer2* cloud::Model::GetUniformBlock()
{
	return &UniformBlock;
}

#include "ObjTopDef.h"

#include "GeometryData.h"
#include "GeometryManager.h"
#include "Manager.h"
#include "ObjBinary.h"
#include "ObjManager.h"
#include "ObjTopMask.h"
#include "ObjUtil.h"
#include "RenderManager.h"
#include "SecondTextureParams.h"
#include "SortManager.h"
#include "TextureData.h"
#include "TextureManager.h"

#include "grlib/BufferArray.h"
#include "grlib/Debug.h"
#include "grlib/InstanceBuffer1.h"

layer::ObjTopDef::ObjTopDef(const void* InBinData)
	: SortObj(this)
{
#if MM_DEBUG
	DebugName = mm::Str32::Format("Def %p", this);
#endif
	Type = layer::Type_Def;
	ObjFlags.Set(layer::ObjFlag_Disp);
	BinDefData = mm::Cast<layer::bin::Def>(InBinData);

	CreateDefWork();
}

layer::ObjTopDef::~ObjTopDef()
{
	if (DefWorkBuffer)
	{
		mm::DestructN(Textures, TextureCount);

		if (DefWork->NumberData)
		{
			mm::Destruct(DefWork->NumberData->InstanceBuffer);
		}

		mm::Destruct(DefWork->PartUniformBlockArray);
	}

	TextureList.Clear();

	mm::Release(GeometryData);
	mm::Release(TextureData);
	mm::Free(Mem_Graphics, DefWorkBuffer);
}

void layer::ObjTopDef::InitResources()
{
	if (not ObjFlags.Test(layer::ObjFlag_InitResources))
	{
		return;
	}

	if (BinDefData->GeometryDataOffset)
	{
		GeometryData = layer::Manager::Get().GetRenderManager().GetGeometryManager().CreateGeometryData(mm::Mem::Offset<layer::bin::GeometryData>(BinDefData, BinDefData->GeometryDataOffset));
	}

	if (TextureData)
	{
		TextureData->InitResources();
	}

	ObjFlags.Clear(layer::ObjFlag_InitResources);
}

void layer::ObjTopDef::Update(layer::SortManager& InSortManager, layer::View* InView)
{
	UpdateFirst();

	if (not BinDefData or ObjFlags.Test(layer::ObjFlag_SkipRender))
	{
		ObjFlags.Set(layer::ObjFlag_SkipRender);

		return;
	}

	UpdatePlace();
	UpdateSpace(Space, WorldMatrices_Dbl[WorldMatrixDblNow]);

	layer::Matrix FinalMatrix;

	if (Space == layer::Space_World3D)
	{
		FinalMatrix = layer::ObjUtil::CalcSpace3DTransRotScaleMatrix(Transform, RenderParams);
	}
	else
	{
		if (bSwf)
		{
			FinalMatrix = layer::ObjUtil::CalcSwfTransRotScaleMatrix(Transform, RenderParams);
		}
		else
		{
			FinalMatrix = layer::ObjUtil::CalcTransRotScaleMatrix(Transform, RenderParams);
		}
	}

	BlendMode = PendingBlendMode;

	UpdateParams(InView, FinalMatrix, Color);

	MaskObj = PendingMaskObj;

	AddRenderList(InSortManager, true);
}

void layer::ObjTopDef::UpdateBegin(layer::UpdateInfo& InUpdateInfo, layer::View* InView)
{
	UpdateFirst();

	if (not BinDefData or not InUpdateInfo.bRender or ObjFlags.Test(layer::ObjFlag_SkipRender))
	{
		ObjFlags.Set(layer::ObjFlag_SkipRender);

		return;
	}

	UpdatePlace();

	if (InUpdateInfo.Space != layer::Space_Screen2D)
	{
		UpdateSpace(InUpdateInfo.Space, mm::Mat44::Mul(WorldMatrices_Dbl[WorldMatrixDblNow], InUpdateInfo.WorldMatrix));
	}
	else
	{
		UpdateSpace(Space, WorldMatrices_Dbl[WorldMatrixDblNow]);
	}

	if (PendingBlendMode != layer::BlendMode_Swf)
	{
		BlendMode = PendingBlendMode;
	}
	else
	{
		BlendMode = InUpdateInfo.BlendMode;
	}

	if (Space == layer::Space_World3D)
	{
		Matrix = layer::ObjUtil::CalcSpace3DTransRotScaleMatrix(Transform, RenderParams);
	}
	else
	{
		if (bSwf)
		{
			Matrix = layer::ObjUtil::CalcSwfTransRotScaleMatrix(Transform, RenderParams);
		}
		else
		{
			Matrix = layer::ObjUtil::CalcTransRotScaleMatrix(Transform, RenderParams);
		}
	}

	if (bSwf)
	{
		layer::ObjUtil::CalcSwfClip(InUpdateInfo.ClipRect, Matrix, RenderParams);
	}
	else
	{
		layer::ObjUtil::CalcClip(InUpdateInfo.ClipRect, Matrix, RenderParams);
	}
}

void layer::ObjTopDef::UpdateEnd(layer::UpdateInfo& InUpdateInfo, layer::View* InView)
{
	if (ObjFlags.Test(layer::ObjFlag_SkipRender))
	{
		return;
	}

	layer::Matrix FinalMatrix = layer::ObjUtil::CombineMatrix(Matrix, *InUpdateInfo.Matrix);
	layer::Color FinalColor = layer::ObjUtil::CombineColor(Color, *InUpdateInfo.Color);

	UpdateParams(InView, FinalMatrix, FinalColor);

	if (PendingMaskObj)
	{
		MaskObj = PendingMaskObj;
	}
	else
	{
		MaskObj = InUpdateInfo.MaskObj;
	}
}

void layer::ObjTopDef::UpdateParams(layer::View* InView, const layer::Matrix& InMatrix, const layer::Color& InColor)
{
	DefWork->View = InView;

	layer::ObjUtil::ResetClip(ClipRect);

	if (bSwf)
	{
		layer::ObjUtil::CalcSwfClip(ClipRect, InMatrix, RenderParams);
	}
	else
	{
		layer::ObjUtil::CalcClip(ClipRect, InMatrix, RenderParams);
	}

	if (not IsRender())
	{
		return;
	}

	layer::MeshUniformUpdateParams MeshUpdateParams;

	MeshUpdateParams.Matrix = &InMatrix;
	MeshUpdateParams.Color = &InColor;

	for (uint32 i = 0; i < DefWork->PartCount; ++i)
	{
		const layer::bin::DefPart* BinPart = &DefWork->BinParts[i];

		MeshUpdateParams.bPartDispPtr = &DefWork->bPartDisp[i];
		MeshUpdateParams.BinMesh = &DefWork->BinMeshes[BinPart->MeshIndex];
		MeshUpdateParams.Node = &DefWork->Nodes[BinPart->NodeIndex];

		UpdateMeshUniformBlock(DefWork->PartUniformBlockArray->Get(i), MeshUpdateParams);
	}

	if (SecondTextureParams)
	{
		SecondTextureParams->Update();
	}
}

void layer::ObjTopDef::Render()
{
#if MM_DEBUG
	GRL_DRAW_SCOPE(DebugName);
#endif

	layer::RenderManager& RenderManager = layer::Manager::Get().GetRenderManager();

	if (GeometryData)
	{
		GeometryData->Begin();
	}

	if (MaskObj and MaskObj->IsRender())
	{
		if (MaskObj->IsClip())
		{
			return;
		}

		RenderManager.SetMaskObj(MaskObj);
	}
	else
	{
		if (DefWork->View)
		{
			RenderManager.SetMaskView(DefWork->View);
		}
		else
		{
			RenderManager.SetMaskOff();
		}
	}

	if (bSwf)
	{
		RenderManager.SetParamType(2);
	}
	else
	{
		RenderManager.SetParamType(1);
		RenderManager.SetBlendType(layer::ObjUtil::GetBlendType(BlendMode, false));
	}

	RenderManager.SetGaugeEnabled(GaugeMode != layer::GaugeMode_None);
	RenderManager.SetSecondTexture(SecondTextureParams);

	if (ObjFlags.Test(layer::ObjFlag_Space3D))
	{
		if (ObjFlags.Test(layer::ObjFlag_WorldSpace))
		{
			RenderManager.SetSpaceWorld3D(WorldSpaceUniformBlock);
		}
		else
		{
			RenderManager.SetSpaceScreen3D();
		}
	}
	else
	{
		RenderManager.SetSpaceScreen2D();
	}

	if (bSwf)
	{
		for (uint32 i = 0; i < DefWork->PartCount; ++i)
		{
			if (not DefWork->bPartDisp[i])
			{
				continue;
			}

			const layer::bin::DefPart* BinPart = &DefWork->BinParts[i];
			const layer::bin::DefMesh* BinMesh = &DefWork->BinMeshes[BinPart->MeshIndex];

			const layer::Node& Node = DefWork->Nodes[BinPart->NodeIndex];

			if (Node.Flags.Test(layer::NodeFlag_Blend))
			{
				RenderManager.SetBlendType(layer::ObjUtil::GetBlendType(Node.BlendMode, true));
			}
			else
			{
				RenderManager.SetBlendType(layer::ObjUtil::GetBlendType(BlendMode, true));
			}

			RenderMesh(DefWork->PartUniformBlockArray->Get(i), BinMesh);
		}
	}
	else
	{
		for (uint32 i = 0; i < DefWork->PartCount; ++i)
		{
			if (not DefWork->bPartDisp[i])
			{
				continue;
			}

			const layer::bin::DefPart* BinPart = &DefWork->BinParts[i];
			const layer::bin::DefMesh* BinMesh = &DefWork->BinMeshes[BinPart->MeshIndex];

			RenderMesh(DefWork->PartUniformBlockArray->Get(i), BinMesh);
		}
	}
}

void layer::ObjTopDef::AddRenderList(layer::SortManager& InSortManager, bool bInAllow3D)
{
	if (not IsRender())
	{
		return;
	}

	if (bInAllow3D and ObjFlags.Test(layer::ObjFlag_Space3D))
	{
		layer::Manager::Get().GetObjManager().GetSortManager().AddObj3D(&SortObj, ViewDistance);
	}
	else if (not IsClip())
	{
		InSortManager.AddObj2D(&SortObj, Priority);
	}
}

void layer::ObjTopDef::UpdateFirst()
{
	UpdateTextures();
	UpdateControlSpeed();
	UpdateAction();
	UpdateTransform();
	UpdateAnimation();
}

void layer::ObjTopDef::CreateDefWork()
{
	const layer::bin::DefInfoData* BinInfoData = mm::Mem::Offset<layer::bin::DefInfoData>(BinDefData, BinDefData->InfoDataOffset);

	const layer::bin::DefDrawData* BinDrawData = mm::Mem::Offset<layer::bin::DefDrawData>(BinDefData, BinDefData->DrawDataOffset);
	const layer::bin::DefMesh* BinMeshes = mm::Mem::Offset<layer::bin::DefMesh>(BinDrawData, BinDrawData->MeshesOffset);
	const layer::bin::DefTexture* BinTextures = mm::Mem::Offset<layer::bin::DefTexture>(BinDrawData, BinDrawData->TexturesOffset);
	const layer::bin::DefDraw* BinDraws = mm::Mem::Offset<layer::bin::DefDraw>(BinDrawData, BinDrawData->DrawsOffset);

	const layer::bin::DefPlaceData* BinPlaceData = mm::Mem::Offset<layer::bin::DefPlaceData>(BinDefData, BinDefData->PlaceDataOffset);
	const layer::bin::DefPlace* BinPlaces = mm::Mem::Offset<layer::bin::DefPlace>(BinPlaceData, BinPlaceData->PlacesOffset);

	const layer::bin::DefNodeData* BinNodeData = mm::Mem::Offset<layer::bin::DefNodeData>(BinDefData, BinDefData->NodeDataOffset);
	const layer::bin::DefNode* BinNodes = mm::Mem::Offset<layer::bin::DefNode>(BinNodeData, BinNodeData->NodesOffset);

	const layer::bin::DefPartData* BinPartData = mm::Mem::Offset<layer::bin::DefPartData>(BinDefData, BinDefData->PartDataOffset);
	const layer::bin::DefPart* BinParts = mm::Mem::Offset<layer::bin::DefPart>(BinPartData, BinPartData->PartsOffset);

	mm::PackedBufferBuilder Builder;

	Builder.Reserve<layer::ObjDefWork>();

	if (BinDefData->TextureDataOffset)
	{
		const layer::bin::TextureData* BinTextureData = mm::Mem::Offset<layer::bin::TextureData>(BinDefData, BinDefData->TextureDataOffset);

		TextureData = layer::Manager::Get().GetRenderManager().GetTextureManager().CreateTextureData(BinTextureData);
		TextureCount = BinTextureData->TextureCount;
	}

	if (BinDefData->Flags & layer::bin::DefFlag_Tint)
	{
		mm::Col4b Tint(BinDefData->Tint);
		mm::Col4 TintColor(Tint.R / 255.0f, Tint.G / 255.0f, Tint.B / 255.0f, Tint.A / 255.0f);

		Color.Mul = TintColor;
		PendingColor_Dbl[0].Mul = TintColor;
		PendingColor_Dbl[1].Mul = TintColor;
	}

	Builder.Reserve<layer::Timer>(BinDefData->TimerCount);
	Builder.Reserve<bool>(BinPartData->PartCount);
	Builder.Reserve<layer::Node>(BinNodeData->NodeCount);

	if (TextureCount != 0)
	{
		Builder.Reserve<grlib::Texture*>(TextureCount);
	}

	if (BinDefData->Flags & layer::bin::DefFlag_Action)
	{
		const layer::bin::ActionData* BinActionData = mm::Mem::Offset<layer::bin::ActionData>(BinDefData, BinDefData->ActionDataOffset);

		ReserveActWork(Builder, BinActionData);
	}

	if (BinDefData->Flags & layer::bin::DefFlag_Number)
	{
		ObjFlags.Set(layer::ObjFlag_Number);

		Builder.Reserve<layer::NumberData>();
		Builder.Reserve<grlib::InstanceBuffer1>();
	}

	Builder.Reserve<grlib::BufferArray2>();

	DefWorkBuffer = Builder.Allocate(MM_TAG_ALLOC(Mem_Graphics));

	DefWork = Builder.Add<layer::ObjDefWork>();
	Timers = Builder.AddMany<layer::Timer>(BinDefData->TimerCount);
	bSwf = BinDefData->Type == 5;

	DefWork->BinInfoData = BinInfoData;
	DefWork->BinMeshes = BinMeshes;
	DefWork->BinTextures = BinTextures;
	DefWork->BinDrawData = BinDrawData;
	DefWork->BinDraws = BinDraws;
	DefWork->BinNodeData = BinNodeData;
	DefWork->BinNodes = BinNodes;
	DefWork->NodeCount = BinNodeData->NodeCount;
	DefWork->BinPlaceData = BinPlaceData;
	DefWork->BinPlaces = BinPlaces;
	DefWork->BinPartData = BinPartData;
	DefWork->BinParts = BinParts;
	DefWork->PartCount = BinPartData->PartCount;
	DefWork->bPartDisp = Builder.AddMany<bool>(BinPartData->PartCount);

	if (BinDefData->Flags & layer::bin::DefFlag_Icon)
	{
		const layer::bin::DefIconData* BinIconData = mm::Mem::Offset<layer::bin::DefIconData>(BinDefData, BinDefData->IconDataOffset);

		IconCount = BinIconData->IconCount;
	}
	else
	{
		IconCount = 0;
	}

	DefWork->Nodes = Builder.AddMany<layer::Node>(BinNodeData->NodeCount);

	for (uint32 i = 0; i < DefWork->NodeCount; ++i)
	{
		layer::Node& Node = DefWork->Nodes[i];

		Node.Matrix.O = mm::Vec2::Zero;
		Node.Matrix.S = mm::Vec2::UnitX;
		Node.Matrix.U = mm::Vec2::UnitY;
	}

	if (TextureCount != 0)
	{
		Textures = Builder.AddMany<grlib::Texture*>(TextureCount);

		for (uint32 i = 0; i < TextureCount; ++i)
		{
			Textures[i] = TextureData->GetTexture(i);
		}
	}

	if (BinDefData->Flags & layer::bin::DefFlag_Action)
	{
		const layer::bin::ActionData* BinActionData = mm::Mem::Offset<layer::bin::ActionData>(BinDefData, BinDefData->ActionDataOffset);

		CreateActWork(Builder, BinActionData);
	}

	if (BinDefData->Flags & layer::bin::DefFlag_Number)
	{
		DefWork->NumberData = Builder.Add<layer::NumberData>();
		DefWork->NumberData->InstanceBuffer = Builder.Add<grlib::InstanceBuffer1>();
		DefWork->NumberData->InstanceBuffer->Initialize(32 * sizeof(layer::NumberInstance), grlib::BufferAccessFlag_Write | grlib::BufferAccessFlag_Read);
	}

	DefWork->View = nullptr;
	DefWork->PartUniformBlockArray = Builder.Add<grlib::BufferArray2>();

	for (uint32 i = 0; i < BinPartData->PartCount; ++i)
	{
		const layer::bin::DefPart* BinPart = &BinParts[i];
		const layer::bin::DefMesh* BinMesh = &BinMeshes[BinPart->MeshIndex];

		DefWork->PartUniformBlockArray->ReserveBuffer(layer::ObjUtil::GetUniformBlockSize(BinMesh->UniformBlockType), grlib::BufferUsageFlag_Uniform);
	}

	DefWork->PartUniformBlockArray->BeginInitialize(BinPartData->PartCount, grlib::BufferUsageFlag_Uniform, grlib::BufferAccessFlag_Write);

	for (uint32 i = 0; i < BinPartData->PartCount; ++i)
	{
		const layer::bin::DefPart* BinPart = &BinParts[i];
		const layer::bin::DefMesh* BinMesh = &BinMeshes[BinPart->MeshIndex];

		DefWork->PartUniformBlockArray->AddBuffer(layer::ObjUtil::GetUniformBlockSize(BinMesh->UniformBlockType), grlib::BufferUsageFlag_Uniform, grlib::BufferAccessFlag_Write);
	}

	DefWork->PartUniformBlockArray->EndInitialize();

	ObjFlags.Set(layer::ObjFlag_InitResources);

	DefWork->ActionStartTime = 0.0f;
	DefWork->ActionEndTime = BinInfoData->FrameCount;

	PrevActionTime = 0.0f;

	RenderParams.PixelPos.X = 0;
	RenderParams.PixelPos.Y = 0;
	RenderParams.PixelSize.X = BinInfoData->PixelWidth;
	RenderParams.PixelSize.Y = BinInfoData->PixelHeight;
}

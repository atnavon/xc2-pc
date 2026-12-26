#include "DrOccQueryManager.h"

#include "DrCalcManager.h"
#include "DrCalcViewManager.h"
#include "DrManager.h"
#include "DrOccQueryObj.h"
#include "DrOccQueryObjGroup.h"
#include "DrShdDataManager.h"
#include "DrShdDataShader.h"
#include "DrShdManager.h"

#include "grlib/ShaderProgram.h"
#include "grlib/State.h"
#include "grlib/UniformUtility.h"

ml::DrOccQueryManager::DrOccQueryManager(ml::DrManager* InDrawManager, ml::DrPixelManager* InPixelManager)
{
	DrawManager = InDrawManager;
	PixelManager = InPixelManager;
	ShaderDataManager = &DrawManager->GetShaderManager().GetDataManager();

	Shader = &ShaderDataManager->GetSelectShader(ml::DrShdDataSelectType_pixelOcc);
	TypeDeclarationIndex = Shader->GetDeclarationIndex("OCC_TYPE");

	QueryCount = 2048;

	mm::PackedBufferBuilder Builder;

	Builder.Reserve<ml::DrOccQueryObj>(QueryCount);

	WorkBuffer = Builder.Allocate(MM_TAG_ALLOC(DrawManager->GetWorkMem()));

	Queries = Builder.AddMany<ml::DrOccQueryObj>(QueryCount);

	for (uint32 i = 0; i < QueryCount; ++i)
	{
		FreeQueryList.Add(&Queries[i]);
	}
}

ml::DrOccQueryManager::~DrOccQueryManager()
{
	FreeQueryList.Clear();
	ActiveQueryList.Clear();

	mm::DestructN(Queries, QueryCount);
	mm::Free(DrawManager->GetWorkMem(), WorkBuffer);
}

void ml::DrOccQueryManager::Begin()
{
	grlib::State::SetCullModeOff();
	grlib::State::SetColorWrite(false);
	grlib::State::SetDepthState(true, false, grlib::ComparisonFunc_LessEqual);
	grlib::State::SetStencilStateOff();

	ShaderDataManager->BindBox();

	ActiveRenderType = 0;
	Shader->BindShader(0);
	UniformBlockLocation = Shader->GetActiveProgram()->GetUniformBlockLocation("U_POST");
}

void ml::DrOccQueryManager::End()
{
	grlib::State::SetColorWrite(true);
}

void ml::DrOccQueryManager::Update()
{
	for (auto Iter = ActiveQueryList.Iter(); Iter; ++Iter)
	{
		ml::DrOccQueryObj* Query = *Iter;

		if (Query->Update())
		{
			Iter.RemoveCurrent();

			Query->Finalize();

			FreeQueryList.Add(Query);
		}
	}
}

ml::DrOccQueryObj* ml::DrOccQueryManager::CreateQuery()
{
	ml::DrOccQueryObj* Query = FreeQueryList.PopFront();

	if (Query)
	{
		ActiveQueryList.Add(Query);

		Query->Initialize();
	}

	return Query;
}

void ml::DrOccQueryManager::RenderBox(ml::DrOccQueryObjGroup* InQueryGroup, const mm::Vec3& InCenter, const mm::Vec3& InSize)
{
	ml::DrOccQueryObj* Query = InQueryGroup->GetFirstQuery();

	if (not Query)
	{
		Query = CreateQuery();

		if (not Query)
		{
			return;
		}

		Query->SetGroup(InQueryGroup);
		InQueryGroup->SetFirstQuery(Query);
	}

	Query->SetIsActive();

	if (mm::Mem::Update(ActiveRenderType, 1))
	{
		Shader->SetDeclaration(TypeDeclarationIndex, 1);
		Shader->BindShader(0);
	}

	grlib::UniformUtility UniformUtility(Shader->GetActiveProgram(), UniformBlockLocation);

	if (grlib::BufferWriter Writer = UniformUtility.BeginUniformBlock())
	{
		Writer.Mat44(DrawManager->GetCalcManager().GetViewManager().GetViewProjMatrix());
		Writer.Vec3(InSize);
		Writer.Float(0.0f);
		Writer.Vec3(InCenter);
		Writer.Float(0.0f);

		UniformUtility.EndUniformBlock();
	}

	Query->Begin();

	ShaderDataManager->DrawBox();

	Query->End();
}

void ml::DrOccQueryManager::RenderBoxesWithRef(ml::DrOccQueryObjGroup* InQueryGroup, uint32 InItemCount, const mm::Mat44* InWorldViewProjMatrices, const mm::Bitmap32& InEnableBitmap)
{
	if (mm::Mem::Update(ActiveRenderType, 2))
	{
		Shader->SetDeclaration(TypeDeclarationIndex, 2);
		Shader->BindShader(0);
	}

	ml::DrOccQueryObj* LastQuery = nullptr;

	for (uint32 i = 0; i < InItemCount; ++i)
	{
		if (not InEnableBitmap.Test(i))
		{
			continue;
		}

		ml::DrOccQueryObj* ReferenceQuery = nullptr;

		if (LastQuery)
		{
			ReferenceQuery = LastQuery->GetNextGroupQuery();
		}
		else
		{
			ReferenceQuery = InQueryGroup->GetFirstQuery();
		}

		if (not ReferenceQuery)
		{
			ReferenceQuery = CreateQuery();

			if (not ReferenceQuery)
			{
				return;
			}

			if (LastQuery)
			{
				LastQuery->SetNextGroupQuery(ReferenceQuery);
			}
			else
			{
				ReferenceQuery->SetGroup(InQueryGroup);
				InQueryGroup->SetFirstQuery(ReferenceQuery);
			}
		}

		ReferenceQuery->SetIsActive();

		grlib::UniformUtility UniformUtility(Shader->GetActiveProgram(), UniformBlockLocation);

		if (grlib::BufferWriter Writer = UniformUtility.BeginUniformBlock())
		{
			Writer.Mat44(InWorldViewProjMatrices[i]);

			UniformUtility.EndUniformBlock();
		}

		grlib::State::SetDepthStateOff();
		grlib::State::SetStencilStateOff();

		ReferenceQuery->Begin();

		ShaderDataManager->DrawBox();

		ReferenceQuery->End();

		ml::DrOccQueryObj* OcclusionQuery = ReferenceQuery->GetNextGroupQuery();

		if (not OcclusionQuery)
		{
			OcclusionQuery = CreateQuery();

			if (not OcclusionQuery)
			{
				return;
			}

			ReferenceQuery->SetNextGroupQuery(OcclusionQuery);
		}

		OcclusionQuery->SetIsActive();

		grlib::State::SetDepthState(true, false, grlib::ComparisonFunc_LessEqual);
		grlib::State::SetStencilStateOff();

		OcclusionQuery->Begin();

		ShaderDataManager->DrawBox();

		OcclusionQuery->End();

		LastQuery = OcclusionQuery;
	}
}

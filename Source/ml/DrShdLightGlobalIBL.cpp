#include "DrShdLightGlobalIBL.h"

#include "DrAPCache.h"
#include "DrCalcManager.h"
#include "DrCalcViewManager.h"
#include "DrLightObjGlobalIBL.h"
#include "DrManager.h"
#include "DrPixelManager.h"
#include "DrPixelPostManager.h"
#include "DrPixelPostObjSSR.h"
#include "DrPostParams.h"
#include "DrShdDataManager.h"
#include "DrShdDataShader.h"
#include "DrShdLightManager.h"
#include "DrShdLightShader.h"
#include "DrShdManager.h"
#include "WorkCpu.h"

#include "grlib/ColorTarget.h"
#include "grlib/ShaderProgram.h"
#include "grlib/State.h"
#include "grlib/UniformUtility.h"

#include "mm/InlineList.h"

ml::DrShdLightGlobalIBL::DrShdLightGlobalIBL(ml::DrManager* InDrawManager)
{
	DrawManager = InDrawManager;

	for (uint32 i = 0; i < ml::RENDER_VIEW_MAX; ++i)
	{
		ml::DrShdLightGlobalIBLView& View = Views[i];

		View.LightObjs.Initialize(InDrawManager->GetClassMem());
		View.UniformBlock = mm::New<grlib::Buffer2>(MM_TAG_ALLOC(InDrawManager->GetClassMem()));
		View.UniformBlock->Initialize(ml::GIBL_SLOT_COUNT * (4 * sizeof(DirectX::XMFLOAT4X4) + sizeof(DirectX::XMFLOAT4)), grlib::BufferUsageFlag_Uniform, grlib::BufferAccessFlag_Write);
		View.UniformBlock->SetDebugName("Global IBL");
	}

	VertexFetch.InitializeLight();
}

ml::DrShdLightGlobalIBL::~DrShdLightGlobalIBL()
{
	for (uint32 i = 0; i < ml::RENDER_VIEW_MAX; ++i)
	{
		ml::DrShdLightGlobalIBLView& View = Views[i];

		mm::Delete(DrawManager->GetClassMem(), View.UniformBlock);
	}
}

void ml::DrShdLightGlobalIBL::Update()
{
	if (ActiveViewIndex == 0 or DrawManager->GetView().Flags.Test(ml::DrRenderViewFlag_Active))
	{
		UpdateView();
	}
}

void ml::DrShdLightGlobalIBL::UpdateView()
{
	ml::DrShdLightGlobalIBLView& View = Views[ActiveViewIndex];
	ml::DrPixelPostObjCubeMapMultiIBL& CubeMapMultiIBL = DrawManager->GetPixelManager().GetPostManager().GetCubeMapMultiIBL();
	const ml::DrCalcViewManager& ViewManager = DrawManager->GetCalcManager().GetViewManager();

	for (uint32 i = 0; i < ml::GIBL_SLOT_COUNT; ++i)
	{
		ml::DrShdLightGlobalIBLSlot& Slot = View.Slots[i];

		if (IsSlotCancel(Slot))
		{
			ClearSlot(Slot);
		}
	}

	for (uint32 i = 0; i < ml::GIBL_SLOT_COUNT; ++i)
	{
		ml::DrShdLightGlobalIBLSlot& Slot = View.Slots[i];

		if (Slot.LightObj)
		{
			if (not View.LightObjs.Contains(Slot.LightObj))
			{
				ClearSlot(Slot);
			}
		}
	}

	struct SlotCandidate
	{
		ml::DrLightObjGlobalIBL* LightObj;
		uint32 OcclusionQuerySamplesPassed;
	};

	mm::InlineList<SlotCandidate, 32> SlotCandidates;

	for (ml::DrLightObjGlobalIBL* LightObj : View.LightObjs)
	{
		uint32 OcclusionQuerySamplesPassed = LightObj->GetOcclusionQuerySamplesPassed();

		if (SlotCandidates.IsFull())
		{
			if (OcclusionQuerySamplesPassed > (*SlotCandidates.Back()).OcclusionQuerySamplesPassed)
			{
				SlotCandidates.Remove(SlotCandidates.Back());
			}
			else
			{
				continue;
			}
		}

		SlotCandidate& Candidate = SlotCandidates.InsertWhere([OcclusionQuerySamplesPassed](const SlotCandidate& IterCandidate)
		{
			return OcclusionQuerySamplesPassed > IterCandidate.OcclusionQuerySamplesPassed;
		});

		Candidate.OcclusionQuerySamplesPassed = OcclusionQuerySamplesPassed;
		Candidate.LightObj = LightObj;
	}

	for (uint32 i = 0; i < ml::GIBL_SLOT_COUNT; ++i)
	{
		ml::DrShdLightGlobalIBLSlot& Slot = View.Slots[i];

		if (Slot.LightObj and not IsSlotCancel(Slot))
		{
			bool bFound = SlotCandidates.RemoveWhere([LightObj = Slot.LightObj](const SlotCandidate& IterCandidate)
			{
				return IterCandidate.LightObj == LightObj;
			});

			if (not bFound)
			{
				CubeMapMultiIBL.CancelRequest(Slot.LightObj);
			}
		}
	}

	auto IterCandidate = SlotCandidates.Iter();

	if (IterCandidate)
	{
		for (uint32 i = 0; i < ml::GIBL_SLOT_COUNT; ++i)
		{
			ml::DrShdLightGlobalIBLSlot& Slot = View.Slots[i];

			if (not Slot.LightObj)
			{
				ClearSlot(Slot);
				Slot.LightObj = (*IterCandidate).LightObj;

				IterCandidate.RemoveCurrent();
				++IterCandidate;

				if (not IterCandidate)
				{
					break;
				}
			}
		}
	}

	if (ViewManager.IsSceneAutoReset() or ViewManager.IsCameraPosResetLarge())
	{
		for (uint32 i = 0; i < ml::GIBL_SLOT_COUNT; ++i)
		{
			ml::DrShdLightGlobalIBLSlot& Slot = View.Slots[i];

			if (Slot.LightObj and Slot.LightObj->IsDisp())
			{
				if (CubeMapMultiIBL.AddRequest(Slot.LightObj, i, View.SlotSHMatrices[i], &Slot.RequestStates[Slot.CurRequestIndex]))
				{
					Slot.CurRequestIndex = (Slot.CurRequestIndex + 1) % ml::MULTI_IBL_REQ_MAX;
					Slot.LightObj->SetMultiIBLRequestFrame(ml::WorkCpu::GetFrameCount());
				}
			}
		}
	}
	else
	{
		uint64 LowestMultiIBLFrame = UINT64_MAX;
		uint32 BestSlotIndex = NO_INDEX;

		for (uint32 i = 0; i < ml::GIBL_SLOT_COUNT; ++i)
		{
			ml::DrShdLightGlobalIBLSlot& Slot = View.Slots[i];

			if (Slot.LightObj and not IsSlotCancel(Slot))
			{
				uint64 MultiIBLFrame = Slot.LightObj->GetMultiIBLRequestFrame();

				if (MultiIBLFrame >= LowestMultiIBLFrame)
				{
					continue;
				}

				uint32 CompletedCount = 0;

				for (uint32 j = 0; j < ml::MULTI_IBL_REQ_MAX; ++j)
				{
					if (Slot.RequestStates[j] == ml::DrShdMultiIBLRequestState_Completed)
					{
						CompletedCount++;
					}
				}

				if (Slot.RequestStates[Slot.CurRequestIndex] == ml::DrShdMultiIBLRequestState_None or CompletedCount >= 2)
				{
					LowestMultiIBLFrame = MultiIBLFrame;
					BestSlotIndex = i;
				}
			}
		}

		if (BestSlotIndex != NO_INDEX)
		{
			ml::DrShdLightGlobalIBLSlot& Slot = View.Slots[BestSlotIndex];

			if (CubeMapMultiIBL.AddRequest(Slot.LightObj, BestSlotIndex, View.SlotSHMatrices[BestSlotIndex], &Slot.RequestStates[Slot.CurRequestIndex]))
			{
				Slot.CurRequestIndex = (Slot.CurRequestIndex + 1) % ml::MULTI_IBL_REQ_MAX;
				Slot.LightObj->SetMultiIBLRequestFrame(ml::WorkCpu::GetFrameCount());
			}
		}
	}

	View.SortedLightObjs.Clear();

	for (ml::DrLightObjGlobalIBL* LightObj : View.LightObjs)
	{
		if (LightObj->IsDisp())
		{
			View.SortedLightObjs.Add(LightObj);

			if (View.SortedLightObjs.IsFull())
			{
				break;
			}
		}
	}

	View.SortedLightObjs.Sort([](const ml::DrLightObjGlobalIBL* SortLightObj1, const ml::DrLightObjGlobalIBL* SortLightObj2)
	{
		return SortLightObj1->GetPriority() > SortLightObj2->GetPriority();
	});

	ml::DrDrawWorkInfo& WorkInfo = DrawManager->GetWorkInfo();

	if (View.Slots[0].LightObj
		and not IsSlotCancel(View.Slots[0])
		and IsSlotAnyCompleted(View.Slots[0])
		and View.SortedLightObjs.Contains(View.Slots[0].LightObj))
	{
		mm::Mem::Copy(WorkInfo.AmbientSHMatrices, View.SlotSHMatrices[0]);
	}
	else
	{
		mm::Mem::Zero(WorkInfo.AmbientSHMatrices);
	}
}

void ml::DrShdLightGlobalIBL::SetActiveView(uint8 InViewIndex)
{
	ActiveViewIndex = InViewIndex;
}

void ml::DrShdLightGlobalIBL::Render()
{
	GRL_DRAW_SCOPE("Global IBL");

	ml::DrShdLightGlobalIBLView& View = Views[ActiveViewIndex];

	PrepareIndices();
	RenderLinkedList();

	for (const ml::DrShdLightGlobalIBLSlot& Slot : View.Slots)
	{
		if (Slot.LightObj and not IsSlotCancel(Slot) and IsSlotAnyCompleted(Slot))
		{
			RenderByLinkedList();

			break;
		}
	}
}

void ml::DrShdLightGlobalIBL::PrepareIndices()
{
	ml::DrShdLightGlobalIBLView& View = Views[ActiveViewIndex];

	for (uint32 i = 0; i < View.SortedLightObjs.GetSize(); ++i)
	{
		View.SortedLightToSlotIndexMap[i] = NO_INDEX;
	}

	for (uint32 i = 0; i < ml::GIBL_SLOT_COUNT; ++i)
	{
		ml::DrShdLightGlobalIBLSlot& Slot = View.Slots[i];

		if (Slot.LightObj and not IsSlotCancel(Slot) and IsSlotAnyCompleted(Slot))
		{
			uint32 Index = View.SortedLightObjs.IndexOf(Slot.LightObj);

			if (Index != NO_INDEX)
			{
				View.SortedLightToSlotIndexMap[Index] = i;
			}
		}
	}

	for (uint32 i = 0; i < View.SortedLightObjs.GetSize(); ++i)
	{
		ml::DrLightObjGlobalIBL* LightObj = View.SortedLightObjs[i];

		if (View.SortedLightToSlotIndexMap[i] == NO_INDEX)
		{
			float BestSimilarity = 1000.0f;
			uint32 BestSlotIndex = NO_INDEX;

			for (uint32 j = 0; j < ml::GIBL_SLOT_COUNT; ++j)
			{
				ml::DrShdLightGlobalIBLSlot& Slot = View.Slots[j];

				if (Slot.LightObj and not IsSlotCancel(Slot) and IsSlotAnyCompleted(Slot))
				{
					float Similarity = LightObj->CalcSimilarity(Slot.LightObj);

					if (Similarity < BestSimilarity)
					{
						BestSimilarity = Similarity;
						BestSlotIndex = j;
					}
				}
			}

			if (BestSlotIndex == NO_INDEX)
			{
				View.SortedLightToSlotIndexMap[i] = 0;
			}
			else
			{
				View.SortedLightToSlotIndexMap[i] = BestSlotIndex;
			}
		}
	}
}

void ml::DrShdLightGlobalIBL::RenderLinkedList()
{
	GRL_DRAW_SCOPE("Linked list");

	ml::DrAPCache& APCache = DrawManager->GetAPCache();
	const ml::DrPostParams& PostParams = DrawManager->GetPostParams();
	const ml::DrCalcViewManager& ViewManager = DrawManager->GetCalcManager().GetViewManager();
	ml::DrPixelManager& PixelManager = DrawManager->GetPixelManager();
	ml::DrShdLightManager& ShaderLightManager = DrawManager->GetShaderManager().GetLightManager();
	ml::DrShdLightGlobalIBLView& View = Views[ActiveViewIndex];

	grlib::ColorTarget* FadeTarget = PixelManager.GetGlobalIBLFadeTarget();
	grlib::ColorTarget* IndexTarget = PixelManager.GetGlobalIBLIndexTarget();
	grlib::DepthStencilTarget* DepthTarget = PostParams.bIBLShadowHalfRes ? PixelManager.GetDownDepthTarget() : PixelManager.GetDepthStencilTarget();

	uint32 ClearColor[] = { 0, 0, 0, 0 };

	FadeTarget->ClearColorInt(ClearColor);
	IndexTarget->ClearColorInt(ClearColor);

	grlib::State::SetTargets(FadeTarget, DepthTarget, true);

	uint32 LightCount = View.SortedLightObjs.GetSize();
	uint32 LastLightIndex = LightCount - 1;

	if (PostParams.IBLPrepassMode)
	{
		GRL_DRAW_SCOPE("Counter");

		grlib::State::SetColorWrite(false);

		for (uint32 i = 0; i < LightCount; ++i)
		{
			ml::DrLightObjGlobalIBL* LightObj = View.SortedLightObjs[i];

			if (not LightObj->IsDisp())
			{
				continue;
			}

			for (uint32 j = 0; j < LightObj->GetMeshCount(); ++j)
			{
				ml::DrLightObjGlobalIBLMesh& Mesh = LightObj->GetMesh(j);

				if (not Mesh.bDisp)
				{
					continue;
				}

				if (Mesh.bInside)
				{
					continue;
				}

				GRL_DRAW_SCOPE(LightObj->GetName());

				Mesh.VertexBuffer.BindVertexBuffer(0, 0);

				grlib::State::SetCullMode(grlib::CullMode_Back);
				grlib::State::SetDepthState(true, false, grlib::ComparisonFunc_LessEqual);
				grlib::State::SetStencilStateOff();

				ml::DrShdLightShader& Shader = ShaderLightManager.GetGlobalIBLShader(ml::DrShdLightGlobalIBLType_giblListBack);

				Shader.SetDeclarationByName("USE_PIXL_COUNTER", 2);

				VertexFetch.Bind();

				Shader.BindProgram();

				grlib::ShaderProgram* Program = Shader.GetActiveProgram();

				grlib::UniformUtility VertexUniformUtil(Program, "UB_VS");

				if (VertexUniformUtil.BeginUniformBlock())
				{
					mm::Mat44 WorldViewProjMatrix = mm::Mat44::Mul(Mesh.WorldMatrix, ViewManager.GetViewProjMatrix());

					VertexUniformUtil.SetValueMat44("gWVP", WorldViewProjMatrix);

					VertexUniformUtil.EndUniformBlock();
				}

				Mesh.PrepassOcclusionQuery.Begin();
				Mesh.IndexBuffer.Draw();
				Mesh.PrepassOcclusionQuery.End();
			}
		}
	}

	for (uint32 i = 0; i < LightCount; ++i)
	{
		ml::DrLightObjGlobalIBL* LightObj = View.SortedLightObjs[i];

		if (not LightObj->IsDisp())
		{
			continue;
		}

		for (uint32 j = 0; j < LightObj->GetMeshCount(); ++j)
		{
			ml::DrLightObjGlobalIBLMesh& Mesh = LightObj->GetMesh(j);

			if (not Mesh.bDisp)
			{
				continue;
			}

			GRL_DRAW_SCOPE(LightObj->GetName());

			Mesh.VertexBuffer.BindVertexBuffer(0, 0);

			bool bCounter = PostParams.IBLPrepassMode == 1 and not Mesh.bInside;
			bool bConditional = PostParams.IBLPrepassMode == 2 and not Mesh.bInside;

			if (bConditional)
			{
				Mesh.PrepassOcclusionQuery.BeginConditionalRendering();
			}

			if (i != LastLightIndex)
			{
				grlib::State::SetColorWrite(false);
				grlib::State::SetCullMode(grlib::CullMode_Front);
				grlib::State::SetDepthState(true, false, grlib::ComparisonFunc_GreaterEqual);
				grlib::State::SetStencilState(true, grlib::ComparisonFunc_Always, ml::DrStencilFlag_Emissive, ml::DrStencilFlag_Emissive, ml::DrStencilFlag_Emissive, grlib::StencilOp_Replace, grlib::StencilOp_Keep, grlib::StencilOp_Keep);

				ml::DrShdLightShader& Shader = ShaderLightManager.GetGlobalIBLShader(ml::DrShdLightGlobalIBLType_giblListBack);

				Shader.SetDeclarationByName("USE_PIXL_COUNTER", bCounter ? 1 : 2);

				VertexFetch.Bind();

				Shader.BindProgram();

				grlib::ShaderProgram* Program = Shader.GetActiveProgram();

				grlib::UniformUtility VertexUniformUtil(Program, "UB_VS");

				if (VertexUniformUtil.BeginUniformBlock())
				{
					mm::Mat44 WorldViewProjMatrix = mm::Mat44::Mul(Mesh.WorldMatrix, ViewManager.GetViewProjMatrix());

					VertexUniformUtil.SetValueMat44("gWVP", WorldViewProjMatrix);

					VertexUniformUtil.EndUniformBlock();
				}

				uint32 CounterUniformBlockLocation = Program->GetUniformBlockLocation("UB_Counter");

				if (bCounter)
				{
					Mesh.PrepassOcclusionQuery.BindUniformBlock(CounterUniformBlockLocation);
				}

				Mesh.IndexBuffer.Draw();

				grlib::State::BarrierOrderFragments();
			}

			Mesh.OcclusionQuery.Begin();

			grlib::State::SetColorWrite(true);
			grlib::State::SetBlendState(grlib::LogicOp_Or);
			grlib::State::SetCullMode(grlib::CullMode_Back);

			if (i == LastLightIndex)
			{
				grlib::State::SetDepthStateOff();
				grlib::State::SetStencilState(true, grlib::ComparisonFunc_Always, ml::DrStencilFlag_Emissive, ml::DrStencilFlag_Emissive, ml::DrStencilFlag_Emissive, grlib::StencilOp_Zero, grlib::StencilOp_Zero, grlib::StencilOp_Zero);
			}
			else
			{
				grlib::State::SetDepthState(true, false, grlib::ComparisonFunc_LessEqual);
				grlib::State::SetStencilState(true, grlib::ComparisonFunc_Equal, ml::DrStencilFlag_Emissive, ml::DrStencilFlag_Emissive, ml::DrStencilFlag_Emissive, grlib::StencilOp_Zero, grlib::StencilOp_Zero, grlib::StencilOp_Zero);
			}

			ml::DrShdLightShader& Shader = ShaderLightManager.GetGlobalIBLShader(ml::DrShdLightGlobalIBLType_giblListFront);

			Shader.SetDeclarationByName("USE_PIXL_COUNTER", bCounter ? 1 : 2);
			Shader.SetDeclarationByName("FULL_SCREEN", i == LastLightIndex ? 1 : 2);
			Shader.SetDeclarationByName("FADE_SHAPE", Mesh.FadeShape);
			Shader.SetDeclarationByName("FADE_DIR", i == LastLightIndex ? 1 : (Mesh.FadeDir + 1));
			Shader.SetDeclarationByName("FADE_INVERT", Mesh.bFadeInvert ? 1 : 2);
			Shader.SetDeclarationByName("FADE_POS", Mesh.FadePos + 1);

			VertexFetch.Bind();

			Shader.BindProgram();

			grlib::ShaderProgram* Program = Shader.GetActiveProgram();

			grlib::UniformUtility VertexUniformUtil(Program, "UB_VS");

			if (VertexUniformUtil.BeginUniformBlock())
			{
				mm::Mat44 WorldViewProjMatrix = mm::Mat44::Mul(Mesh.WorldMatrix, ViewManager.GetViewProjMatrix());

				VertexUniformUtil.SetValueMat44("gWVP", WorldViewProjMatrix);

				VertexUniformUtil.EndUniformBlock();
			}

			grlib::UniformUtility PixelUniformUtil(Program, "UB_PS");

			if (PixelUniformUtil.BeginUniformBlock())
			{
				grlib::Texture* DiffuseIBLTexture = PixelManager.GetColorTarget(ml::DrPixelColorTargetType_DiffuseIBL);
				mm::Mat44 WorldViewProjMatrix = mm::Mat44::Mul(Mesh.WorldMatrix, ViewManager.GetViewProjMatrix());
				mm::Mat44 ViewToLocalMatrix = mm::Mat44::Mul(ViewManager.GetInvViewMatrix(), Mesh.InvWorldMatrix);
				uint32 IndexValue[4] = { View.SortedLightToSlotIndexMap[i], 0, 0, 0 };
				uint32 TargetWidth = DiffuseIBLTexture->GetWidth();
				uint32 TargetHeight = DiffuseIBLTexture->GetHeight();
				float TanHalfFov = mm::Math::Tan(ViewManager.GetFov() * 0.5f);

				PixelUniformUtil.SetValueMat44("gWVP", WorldViewProjMatrix);
				PixelUniformUtil.SetValueUInt32Array("gIndex", IndexValue);
				PixelUniformUtil.SetValueVec4("gFragToUV", 1.0f / TargetWidth, 1.0f / TargetHeight, 0.0f, 0.0f);
				PixelUniformUtil.SetValueVec4("gFragToScreen", 2.0f / TargetWidth, -2.0f / TargetHeight, -1.0f, 1.0f);
				PixelUniformUtil.SetValueVec4("gScreenToViewPos", TanHalfFov * ViewManager.GetAspect(), TanHalfFov, 0.0f, 0.0f);
				PixelUniformUtil.SetValueMat44("gToLocal", ViewToLocalMatrix);
				PixelUniformUtil.SetValueVec4("gFadeParamMul", Mesh.FadeMul);
				PixelUniformUtil.SetValueVec4("gFadeParamCenter", Mesh.FadeCenter);

				PixelUniformUtil.EndUniformBlock();
			}

			uint32 CounterUniformBlockLocation = Program->GetUniformBlockLocation("UB_Counter");

			if (bCounter)
			{
				Mesh.PrepassOcclusionQuery.BindUniformBlock(CounterUniformBlockLocation);
			}

			uint32 DepthTextureLocation = Program->GetTextureLocation("gTDep");

			APCache.BeginTextureSampling(ml::DrAPTextureAddress_Clamp, ml::DrAPTextureFilter_Point);
			APCache.SetTexture(PixelManager.GetColorTarget(ml::DrPixelColorTargetType_PackedDepth), DepthTextureLocation);

			IndexTarget->BindImage(0);

			Mesh.IndexBuffer.Draw();

			grlib::State::BarrierOrderFragments();

			if (i != LastLightIndex and Mesh.bInside)
			{
				grlib::State::SetCullMode(grlib::CullMode_Front);
				grlib::State::SetDepthStateOff();
				grlib::State::SetStencilState(true, grlib::ComparisonFunc_Equal, ml::DrStencilFlag_Emissive, ml::DrStencilFlag_Emissive, ml::DrStencilFlag_Emissive, grlib::StencilOp_Zero, grlib::StencilOp_Zero, grlib::StencilOp_Zero);

				Mesh.IndexBuffer.Draw();

				grlib::State::BarrierOrderFragments();
			}

			Mesh.OcclusionQuery.End();

			if (bConditional)
			{
				Mesh.PrepassOcclusionQuery.EndConditionalRendering();
			}
		}
	}

	grlib::State::SetColorWrite(true);
	grlib::State::SetCullMode(grlib::CullMode_Back);
	grlib::State::BarrierOrderFragments();
}

void ml::DrShdLightGlobalIBL::RenderByLinkedList()
{
	ml::DrShdLightGlobalIBLView& View = Views[ActiveViewIndex];

	if (View.SortedLightObjs.IsEmpty())
	{
		return;
	}

	GRL_DRAW_SCOPE("Buffers");

	ml::DrAPCache& APCache = DrawManager->GetAPCache();
	const ml::DrPostParams& PostParams = DrawManager->GetPostParams();
	const ml::DrCalcViewManager& ViewManager = DrawManager->GetCalcManager().GetViewManager();
	ml::DrPixelManager& PixelManager = DrawManager->GetPixelManager();
	ml::DrShdDataManager& ShaderDataManager = DrawManager->GetShaderManager().GetDataManager();
	ml::DrShdLightManager& ShaderLightManager = DrawManager->GetShaderManager().GetLightManager();
	ml::DrPixelPostObjCubeMapMultiIBL& CubeMapMultiIBL = PixelManager.GetPostManager().GetCubeMapMultiIBL();

	grlib::State::BarrierColorRead(PixelManager.GetGlobalIBLFadeTarget());

	grlib::ColorTarget* DiffuseIBLTarget = PixelManager.GetColorTarget(ml::DrPixelColorTargetType_DiffuseIBL);
	grlib::ColorTarget* SpecularIBLTarget = PixelManager.GetColorTarget(ml::DrPixelColorTargetType_SpecularIBL);
	grlib::ColorTarget* ColorTargets[] =
	{
		DiffuseIBLTarget,
		SpecularIBLTarget,
	};

	grlib::State::SetTargets(ColorTargets, mm::CountOf(ColorTargets), nullptr, true);
	grlib::State::SetBlendStateOff();

	ml::DrShdLightShader& LightShader = ShaderLightManager.GetGlobalIBLShader(ml::DrShdLightGlobalIBLType_giblRenderByList);

	bool bWetness = PostParams.WetnessOutdoorStrength > 0.0f or PostParams.WetnessPuddlesStrength > 0.0f;
	bool bSSR = PixelManager.GetPostManager().IsRenderSSR();

	LightShader.SetDeclarationByName("WET_SURFACE", bWetness ? 1 : 2);
	LightShader.SetDeclarationByName("ENABLE_SSR", bSSR ? 1 : 2);

	VertexFetch.Bind();

	LightShader.BindProgram();

	grlib::ShaderProgram* Program = LightShader.GetActiveProgram();

	grlib::UniformUtility VertexUniformUtil(Program, "UB_CmnVS");

	if (VertexUniformUtil.BeginUniformBlock())
	{
		VertexUniformUtil.SetValueMat44("gProjInv", ViewManager.GetInvProjMatrix(true));
		VertexUniformUtil.EndUniformBlock();
	}

	grlib::UniformUtility PixelUniformUtil(Program, "UB_PS");

	if (PixelUniformUtil.BeginUniformBlock())
	{
		float PixelWidth = 1.0f / DiffuseIBLTarget->GetWidth();
		float PixelHeight = 1.0f / DiffuseIBLTarget->GetHeight();
		mm::Vec2 HalfPixelJitter = ViewManager.GetHalfPixelJitter();
		mm::Vec3 ViewUp = mm::Mat44::GetUp(ViewManager.GetViewMatrix());

		PixelUniformUtil.SetValueVec4("gScreenInfo", PixelWidth, PixelHeight, HalfPixelJitter.X, HalfPixelJitter.Y);
		PixelUniformUtil.SetValueMat44("gInvView", ViewManager.GetInvViewMatrix());
		PixelUniformUtil.SetValueVec4("gMipCount", CubeMapMultiIBL.GetCubeTexture()->GetLevelCount() - 1, 0.0f, 0.0f, 0.0f);
		PixelUniformUtil.SetValueVec4("gViewYVec", ViewUp.X, ViewUp.Y, ViewUp.Z, PostParams.SSRFadeAlpha);

		if (bWetness)
		{
			float WetnessRoughness = mm::Math::Min(1.0f - PostParams.WetnessShininessMax, 0.99f);
			mm::Vec4 WetnessParam[] =
			{
				mm::Vec4(PostParams.WetnessOutdoorStrength, WetnessRoughness, PostParams.WetnessDarkness, PostParams.WetnessOutdoorStrength * PostParams.WetnessShininessScale),
				mm::Vec4(1.25f / (1.0f - WetnessRoughness), PostParams.WetnessPuddlesStrength, 0.0f, 0.0f),
			};

			PixelUniformUtil.SetValueVec4Array("gWetParm[0]", WetnessParam);
		}

		PixelUniformUtil.EndUniformBlock();
	}

	uint32 SHMatrixUniformBlockLocation = Program->GetUniformBlockLocation("UB_SHMatrix");

	View.UniformBlock->BindUniformBlock(SHMatrixUniformBlockLocation);

	uint32 NormalTexLocation = Program->GetTextureLocation("gTNom");
	uint32 DepthTexLocation = Program->GetTextureLocation("gTDep");
	uint32 EtcTexLocation = Program->GetTextureLocation("gTEtc");
	uint32 VelocityTexLocation = Program->GetTextureLocation("gTVelocity");
	uint32 StencilTexLocation = Program->GetTextureLocation("gTStencil");
	uint32 CubeTexLocation = Program->GetTextureLocation("gTPREM");
	uint32 FadeListTexLocation = Program->GetTextureLocation("linkedListBuffer");
	uint32 SSRTexLocation = Program->GetTextureLocation("gTSSR");

	APCache.BeginTextureSampling(ml::DrAPTextureAddress_Clamp, ml::DrAPTextureFilter_Point);
	APCache.SetTexture(PixelManager.GetDepthStencilTarget()->GetStencilViewTexture(), StencilTexLocation);
	APCache.SetTexture(PixelManager.GetColorTarget(ml::DrPixelColorTargetType_NormalsAO), NormalTexLocation);
	APCache.SetTexture(PixelManager.GetColorTarget(ml::DrPixelColorTargetType_PackedDepth), DepthTexLocation);
	APCache.SetTexture(PixelManager.GetColorTarget(ml::DrPixelColorTargetType_Etc), EtcTexLocation);
	APCache.SetTexture(PixelManager.GetColorTarget(ml::DrPixelColorTargetType_Velocity), VelocityTexLocation);
	APCache.SetTexture(PixelManager.GetGlobalIBLFadeTarget(), FadeListTexLocation);

	if (bSSR)
	{
		APCache.BeginTextureSampling(ml::DrAPTextureAddress_Clamp, ml::DrAPTextureFilter_Linear);
		APCache.SetTexture(PixelManager.GetPostManager().GetSSR().GetReflectionsTexture(), SSRTexLocation);
	}

	APCache.BeginTextureSamplingCube(ml::DrAPTextureFilter_Linear, true);
	APCache.SetTexture(CubeMapMultiIBL.GetCubeTexture(), CubeTexLocation);

	ShaderDataManager.BindScreenTriangleTex();
	ShaderDataManager.DrawScreenTriangle();

	grlib::State::BarrierColorRead(ColorTargets, mm::CountOf(ColorTargets));
}

void ml::DrShdLightGlobalIBL::UpdateUniformBlock()
{
	ml::DrShdLightGlobalIBLView& View = Views[ActiveViewIndex];

	grlib::BufferWriter Writer(View.UniformBlock->GetBuffer());

	for (uint32 i = 0; i < ml::GIBL_SLOT_COUNT; ++i)
	{
		for (uint32 j = 0; j < 3; ++j)
		{
			Writer.Mat44Transpose(View.SlotSHMatrices[i][j]);
		}
	}

	for (uint32 i = 0; i < ml::GIBL_SLOT_COUNT; ++i)
	{
		ml::DrShdLightGlobalIBLSlot& Slot = View.Slots[i];

		if (Slot.LightObj)
		{
			Writer.Mat44Transpose(Slot.LightObj->GetInvWorldMatrix());
		}
		else
		{
			Writer.Mat44Transpose(mm::Mat44::Identity);
		}
	}

	for (uint32 i = 0; i < ml::GIBL_SLOT_COUNT; ++i)
	{
		ml::DrShdLightGlobalIBLSlot& Slot = View.Slots[i];

		if (Slot.LightObj)
		{
			Writer.Vec3(Slot.LightObj->GetPosition());
			Writer.Float(1.0f);
		}
		else
		{
			Writer.Vec4(mm::Vec4::Zero);
		}
	}

	View.UniformBlock->Flush();
}

void ml::DrShdLightGlobalIBL::RegisterLight(ml::DrLightObjGlobalIBL* InLightObj, uint8 InViewIndex)
{
	Views[InViewIndex].LightObjs.Add(InLightObj);
}

void ml::DrShdLightGlobalIBL::UnregisterLight(ml::DrLightObjGlobalIBL* InLightObj, uint8 InViewIndex)
{
	ml::DrPixelPostObjCubeMapMultiIBL& CubeMapMultiIBL = DrawManager->GetPixelManager().GetPostManager().GetCubeMapMultiIBL();
	ml::DrShdLightGlobalIBLView& View = Views[InViewIndex];

	for (uint32 i = 0; i < ml::GIBL_SLOT_COUNT; ++i)
	{
		ml::DrShdLightGlobalIBLSlot& Slot = View.Slots[i];

		if (Slot.LightObj == InLightObj and not IsSlotCancel(Slot))
		{
			CubeMapMultiIBL.CancelRequest(Slot.LightObj);
		}
	}

	Views[InViewIndex].LightObjs.Remove(InLightObj);
}

bool ml::DrShdLightGlobalIBL::FindBestSlot(const mm::Vec3& InCameraPos, uint32& OutSlotIndex, mm::Mat44* OutSHMatrices, ml::DrLightObjGlobalIBL*& OutLightObj)
{
	ml::DrShdLightGlobalIBLView& View = Views[ActiveViewIndex];
	ml::DrLightObjGlobalIBL* BestLightObj = nullptr;

	for (ml::DrLightObjGlobalIBL* LightObj : View.SortedLightObjs)
	{
		if (LightObj->IsInRange(InCameraPos))
		{
			BestLightObj = LightObj;

			break;
		}
	}

	if (not BestLightObj)
	{
		return false;
	}

	int32 SlotIndex = FindSlot(BestLightObj);

	if (SlotIndex == NO_INDEX)
	{
		return false;
	}

	ml::DrShdLightGlobalIBLSlot& Slot = View.Slots[SlotIndex];

	if (IsSlotCancel(Slot) or not IsSlotAnyCompleted(Slot))
	{
		return false;
	}

	OutLightObj = BestLightObj;
	OutSlotIndex = SlotIndex;
	mm::Mem::CopyN(OutSHMatrices, View.SlotSHMatrices[SlotIndex], 3);

	return true;
}

int32 ml::DrShdLightGlobalIBL::FindSlot(ml::DrLightObjGlobalIBL* InLightObj)
{
	ml::DrShdLightGlobalIBLView& View = Views[ActiveViewIndex];

	for (uint32 i = 0; i < ml::GIBL_SLOT_COUNT; ++i)
	{
		ml::DrShdLightGlobalIBLSlot& Slot = View.Slots[i];

		if (Slot.LightObj == InLightObj)
		{
			return i;
		}
	}

	return NO_INDEX;
}

void ml::DrShdLightGlobalIBL::ClearSlot(ml::DrShdLightGlobalIBLSlot& InSlot)
{
	for (uint32 i = 0; i < ml::MULTI_IBL_REQ_MAX; ++i)
	{
		InSlot.RequestStates[i] = ml::DrShdMultiIBLRequestState_None;
	}

	InSlot.CurRequestIndex = 0;
	InSlot.LightObj = nullptr;
}

bool ml::DrShdLightGlobalIBL::IsSlotCancel(const ml::DrShdLightGlobalIBLSlot& InSlot)
{
	return InSlot.RequestStates[(InSlot.CurRequestIndex + ml::MULTI_IBL_REQ_MAX - 1) % ml::MULTI_IBL_REQ_MAX] == ml::DrShdMultiIBLRequestState_Canceled;
}

bool ml::DrShdLightGlobalIBL::IsSlotAnyCompleted(const ml::DrShdLightGlobalIBLSlot& InSlot)
{
	for (uint32 i = 0; i < ml::MULTI_IBL_REQ_MAX; ++i)
	{
		if (InSlot.RequestStates[i] == ml::DrShdMultiIBLRequestState_Completed)
		{
			return true;
		}
	}

	return false;
}

bool ml::DrShdLightGlobalIBL::IsRender() const
{
	return not Views[ActiveViewIndex].LightObjs.IsEmpty();
}

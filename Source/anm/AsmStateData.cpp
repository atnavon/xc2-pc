#include "AsmStateData.h"

#include "ResAsmStateArray.h"

anm::AsmStateData::AsmStateData()
{
}

anm::AsmStateData::~AsmStateData()
{
}

void anm::AsmStateData::Setup(const anm::ResAsmState* InResState, anm::IResResolver* InResolver, mm::MemHandle InMemHandle)
{
	ResState = InResState;
	Clips.Initialize(InMemHandle);

	for (uint32 i = 0; i < anm::NOTIFY_LAYER_MAX; ++i)
	{
		EnterNotifies[i].Initialize(InMemHandle);
		LeaveNotifies[i].Initialize(InMemHandle);
	}

	if (mm::OneOf(InResState->Type, anm::ResAsmStateType_Simplex, anm::ResAsmStateType_Frozen))
	{
		const anm::ResAsmSimplexState* SimplexState = mm::BaseCast<anm::ResAsmSimplexState>(InResState);

		Clips.Resize(1);
		Clips[0].Setup(&SimplexState->Clip, InResolver, InMemHandle);
	}
	else
	{
		const anm::ResAsmComplexState* ComplexState = mm::BaseCast<anm::ResAsmComplexState>(InResState);

		switch (ComplexState->BlendTree->Type)
		{
			case anm::ResAsmBlendTreeType_Lerp:
			{
				const anm::ResAsmLerpTree* BlendTree = mm::BaseCast<anm::ResAsmLerpTree>(ComplexState->BlendTree);
				uint32 NodeCount = BlendTree->LerpClips.GetSize();

				Clips.Resize(NodeCount);

				for (uint32 i = 0; i < NodeCount; ++i)
				{
					Clips[i].Setup(&BlendTree->LerpClips[i].Clip, InResolver, InMemHandle);
				}

				break;
			}
			case anm::ResAsmBlendTreeType_SpeedLerp:
			{
				const anm::ResAsmLerpTree* BlendTree = mm::BaseCast<anm::ResAsmLerpTree>(ComplexState->BlendTree);
				uint32 NodeCount = BlendTree->LerpClips.GetSize();

				Clips.Resize(NodeCount);

				for (uint32 i = 0; i < NodeCount; ++i)
				{
					Clips[i].Setup(&BlendTree->LerpClips[i].Clip, InResolver, InMemHandle);
				}

				break;
			}
			case anm::ResAsmBlendTreeType_Add:
			{
				const anm::ResAsmAddTree* BlendTree = mm::BaseCast<anm::ResAsmAddTree>(ComplexState->BlendTree);
				uint32 ClipCount = BlendTree->Clips.GetSize();
				uint32 NodeCount = BlendTree->AddClips.GetSize();

				Clips.Resize(ClipCount + NodeCount);

				for (uint32 i = 0; i < ClipCount; ++i)
				{
					Clips[i].Setup(&BlendTree->Clips[i], InResolver, InMemHandle);
				}

				for (uint32 i = 0; i < NodeCount; ++i)
				{
					Clips[ClipCount + i].Setup(&BlendTree->AddClips[i].Clip, InResolver, InMemHandle);
				}

				break;
			}
			case anm::ResAsmBlendTreeType_LerpAdd:
			{
				const anm::ResAsmLerpAddTree* BlendTree = mm::BaseCast<anm::ResAsmLerpAddTree>(ComplexState->BlendTree);
				uint32 ClipCount = BlendTree->Clips.GetSize();
				uint32 NodeCount = BlendTree->LerpClips.GetSize();

				Clips.Resize(ClipCount + NodeCount);

				for (uint32 i = 0; i < ClipCount; ++i)
				{
					Clips[i].Setup(&BlendTree->Clips[i], InResolver, InMemHandle);
				}

				for (uint32 i = 0; i < NodeCount; ++i)
				{
					Clips[ClipCount + i].Setup(&BlendTree->LerpClips[i].Clip, InResolver, InMemHandle);
				}

				break;
			}
			default:
			{
				MM_UNREACHABLE();
			}
		}
	}

	for (const anm::AsmNotify& Notify : InResState->EnterNotifies)
	{
		EnterNotifies[0].Add(Notify);
	}

	for (const anm::AsmNotify& Notify : InResState->LeaveNotifies)
	{
		LeaveNotifies[0].Add(Notify);
	}

	for (const anm::AsmFrameNotify& FrameNotify : InResState->FrameNotifies)
	{
		Clips[0].SetFrameNotify(0, FrameNotify.Time, FrameNotify.Notify);
	}

	SortNotifies(0);
}

void anm::AsmStateData::Cleanup()
{
	ResState = nullptr;

	for (uint32 i = 0; i < Clips.GetSize(); ++i)
	{
		Clips[i].Cleanup();
	}

	for (uint32 i = 0; i < anm::NOTIFY_LAYER_MAX; ++i)
	{
		EnterNotifies[i].Clear();
		LeaveNotifies[i].Clear();
	}
}

void anm::AsmStateData::SetEnterNotify(uint32 InLayerIndex, const anm::AsmNotify& InNotify)
{
	EnterNotifies[InLayerIndex].Add(InNotify);
}

void anm::AsmStateData::SetLeaveNotify(uint32 InLayerIndex, const anm::AsmNotify& InNotify)
{
	LeaveNotifies[InLayerIndex].Add(InNotify);
}

void anm::AsmStateData::SetFrameNotify(uint32 InLayerIndex, uint32 InClipIndex, float InFrame, const anm::AsmNotify& InNotify)
{
	Clips[InClipIndex].SetFrameNotify(InLayerIndex, InFrame, InNotify);
}

void anm::AsmStateData::SortNotifies(uint32 InLayerIndex)
{
	for (anm::AsmClipData& Clip : Clips)
	{
		if (Clip.IsNeedSortNotifies())
		{
			Clip.SortNotifies(InLayerIndex);
		}
	}
}

const anm::ResAsmState* anm::AsmStateData::GetResState() const
{
	return ResState;
}

const mm::Vector<anm::AsmClipData>& anm::AsmStateData::GetClips() const
{
	return Clips;
}

const mm::Vector<anm::AsmNotify>& anm::AsmStateData::GetEnterNotifies(uint32 InLayerIndex) const
{
	return EnterNotifies[InLayerIndex];
}

const mm::Vector<anm::AsmNotify>& anm::AsmStateData::GetLeaveNotifies(uint32 InLayerIndex) const
{
	return LeaveNotifies[InLayerIndex];
}

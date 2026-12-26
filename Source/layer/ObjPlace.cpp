#include "ObjPlace.h"

#include "Manager.h"
#include "ObjBinary.h"
#include "ObjUtil.h"

#include "mm/Function.h"

layer::ObjPlace::ObjPlace()
{
}

layer::ObjPlace::~ObjPlace()
{
}

void layer::ObjPlace::UpdatePlace()
{
	float ElapsedTime = UpdateGlobalTimer();

	UpdateNodes(ElapsedTime);
}

float layer::ObjPlace::UpdateGlobalTimer()
{
	layer::Timer& Timer = Timers[0];
	float FrameTime;

	if (ObjFlags.Test(layer::ObjFlag_ActionPause))
	{
		FrameTime = 0.0f;

		PrevActionTime = Timer.Time;
	}
	else
	{
		FrameTime = DefWork->BinInfoData->FramesPerSecond * layer::Manager::Get().GetFrameTime() * ControlSpeed;
	}

	if (not ObjFlags.Test(layer::ObjFlag_Action))
	{
		Timer.Time += FrameTime;
	}

	float ElapsedTime = Timer.Time - PrevActionTime;

	if (ControlSpeed >= 0.0f)
	{
		if (Timer.Time > DefWork->ActionEndTime)
		{
			if (ObjFlags.Test(layer::ObjFlag_ActionLoop))
			{
				Timer.Time = DefWork->ActionStartTime + mm::Math::Fmod(Timer.Time - DefWork->ActionStartTime, DefWork->ActionEndTime - DefWork->ActionStartTime);
			}
			else
			{
				Timer.Time = DefWork->ActionEndTime;
			}
		}
	}
	else
	{
		if (Timer.Time < DefWork->ActionStartTime)
		{
			if (ObjFlags.Test(layer::ObjFlag_ActionLoop))
			{
				Timer.Time = DefWork->ActionEndTime - mm::Math::Fmod(DefWork->ActionStartTime - Timer.Time, DefWork->ActionEndTime - DefWork->ActionStartTime);
			}
			else
			{
				Timer.Time = DefWork->ActionStartTime;
			}
		}
	}

	PrevActionTime = Timer.Time;

	Timer.Frame = mm::Math::Trunc(Timer.Time);

	return ElapsedTime;
}

void layer::ObjPlace::UpdateNodes(float InElapsedTime)
{
	for (uint32 i = 0; i < DefWork->NodeCount; ++i)
	{
		const layer::bin::DefNode* BinNode = &DefWork->BinNodes[i];
		const layer::bin::DefPlace* BinPlace = &DefWork->BinPlaces[BinNode->PlaceIndex];
		layer::Node& Node = DefWork->Nodes[i];
		layer::Node* ParentNode = nullptr;
		layer::Timer& Timer = Timers[BinNode->TimerIndex];

		Node.Flags.Clear(layer::NodeFlag_Hide);

		if (BinNode->ParentNodeIndex != NO_INDEX)
		{
			ParentNode = &DefWork->Nodes[BinNode->ParentNodeIndex];

			if (ParentNode->Flags.Test(layer::NodeFlag_Hide))
			{
				Node.Flags.Set(layer::NodeFlag_Hide);

				if (BinNode->Flags & layer::bin::DefNodeFlag_TimerControl)
				{
					Node.PlaceKeyFrameIndex = 0;
					Timer.Time = 0.0f;
					Timer.Frame = 0;
				}

				continue;
			}
		}

		const layer::bin::DefPlaceKeyFrame* BinKeyFrames = mm::Mem::Offset<layer::bin::DefPlaceKeyFrame>(DefWork->BinPlaceData, BinPlace->KeyFramesOffset);

		if (BinPlace->Flags & layer::bin::DefPlaceFlag_NoTimer)
		{
			Node.PlaceKeyFrameIndex = 0;
		}
		else
		{
			if (BinNode->Flags & layer::bin::DefNodeFlag_TimerControl)
			{
				Timer.Time += InElapsedTime;
				Timer.Frame = mm::Math::Trunc(Timer.Time);
			}

			if (Timer.Frame > BinPlace->ActionTimeMax)
			{
				Node.Flags.Set(layer::NodeFlag_Hide);
				Node.PlaceKeyFrameIndex = BinPlace->KeyFrameCount - 1;

				continue;
			}

			if (Timer.Frame < BinPlace->ActionTimeMin)
			{
				Node.Flags.Set(layer::NodeFlag_Hide);
				Node.PlaceKeyFrameIndex = 0;

				continue;
			}

			if (BinNode->Flags & layer::bin::DefNodeFlag_TimerControl)
			{
				if (ControlSpeed >= 0.0f)
				{
					if (Timer.Time > BinPlace->ActionDuration)
					{
						Timer.Time = mm::Math::Fmod(Timer.Time, BinPlace->ActionDuration);
						Timer.Frame = mm::Math::Trunc(Timer.Time);
					}
				}
				else
				{
					if (Timer.Time < 0.0f)
					{
						Timer.Time = BinPlace->ActionDuration - mm::Math::Fmod(-Timer.Time, BinPlace->ActionDuration);
						Timer.Frame = mm::Math::Trunc(Timer.Time);
					}
				}
			}

			if (BinPlace->Flags & layer::bin::DefPlaceFlag_NoKeyFrames)
			{
				Node.PlaceKeyFrameIndex = 0;
			}
			else
			{
				if (Timer.Frame <= BinPlace->KeyFrameTimeMax)
				{
					for (uint32 j = 0; j < BinPlace->KeyFrameCount; ++j)
					{
						if (BinKeyFrames[j].Time <= Timer.Frame)
						{
							Node.PlaceKeyFrameIndex = j;
						}
					}
				}
				else
				{
					Node.PlaceKeyFrameIndex = BinPlace->KeyFrameCount - 1;
				}
			}
		}

		const layer::bin::DefPlaceKeyFrame* BinKeyFrame = &BinKeyFrames[Node.PlaceKeyFrameIndex];

		if (BinKeyFrame->Flags & layer::bin::DefPlaceKeyFrameFlag_Hide)
		{
			Node.Flags.Set(layer::NodeFlag_Hide);
		}
		else
		{
			ResetNode(Node, BinNode);
			PlaceNode(Node, BinPlace);

			if (ParentNode)
			{
				Node.Matrix = layer::ObjUtil::CombineMatrix(Node.Matrix, ParentNode->Matrix);
				Node.Color = layer::ObjUtil::CombineColor(Node.Color, ParentNode->Color);
			}
		}
	}
}

static void ResetNode_None(layer::Node& InNode)
{
}

static void ResetNode_Position(layer::Node& InNode)
{
	InNode.Matrix.O = mm::Vec2::Zero;
}

static void ResetNode_ScaleRotation(layer::Node& InNode)
{
	InNode.Matrix.S = mm::Vec2::UnitX;
	InNode.Matrix.U = mm::Vec2::UnitY;
}

static void ResetNode_PositionScaleRotation(layer::Node& InNode)
{
	InNode.Matrix.O = mm::Vec2::Zero;
	InNode.Matrix.S = mm::Vec2::UnitX;
	InNode.Matrix.U = mm::Vec2::UnitY;
}

static void ResetNode_Color(layer::Node& InNode)
{
	InNode.Color.Mul = mm::Col4(1.0f);
	InNode.Color.Add = mm::Col3(0.0f);
}

static void ResetNode_PositionColor(layer::Node& InNode)
{
	InNode.Matrix.O = mm::Vec2::Zero;
	InNode.Color.Mul = mm::Col4(1.0f);
	InNode.Color.Add = mm::Col3(0.0f);
}

static void ResetNode_ScaleRotationColor(layer::Node& InNode)
{
	InNode.Matrix.S = mm::Vec2::UnitX;
	InNode.Matrix.U = mm::Vec2::UnitY;
	InNode.Color.Mul = mm::Col4(1.0f);
	InNode.Color.Add = mm::Col3(0.0f);
}

static void ResetNode_PositionScaleRotationColor(layer::Node& InNode)
{
	InNode.Matrix.O = mm::Vec2::Zero;
	InNode.Matrix.S = mm::Vec2::UnitX;
	InNode.Matrix.U = mm::Vec2::UnitY;
	InNode.Color.Mul = mm::Col4(1.0f);
	InNode.Color.Add = mm::Col3(0.0f);
}

void layer::ObjPlace::ResetNode(layer::Node& InNode, const layer::bin::DefNode* InBinNode)
{
	static mm::StaticFunction<void(layer::Node&)> FunctionTable[] =
	{
		&ResetNode_None,
		&ResetNode_Position,
		&ResetNode_ScaleRotation,
		&ResetNode_PositionScaleRotation,
		&ResetNode_Color,
		&ResetNode_PositionColor,
		&ResetNode_ScaleRotationColor,
		&ResetNode_PositionScaleRotationColor,
	};

	FunctionTable[InBinNode->ResetType](InNode);
}

static void PlaceNode_Position(layer::Node& InNode, const void* InBinData, uint32 InIndex)
{
	const float* Data = mm::Cast<float>(InBinData);

	InNode.Matrix.O.X = Data[InIndex * 2 + 0];
	InNode.Matrix.O.Y = Data[InIndex * 2 + 1];
}

static void PlaceNode_Scale(layer::Node& InNode, const void* InBinData, uint32 InIndex)
{
	const float* Data = mm::Cast<float>(InBinData);

	InNode.Matrix.S.X = Data[InIndex * 2 + 0];
	InNode.Matrix.U.Y = Data[InIndex * 2 + 1];
}

static void PlaceNode_Rotation(layer::Node& InNode, const void* InBinData, uint32 InIndex)
{
	const float* Data = mm::Cast<float>(InBinData);

	InNode.Matrix.S.Y = Data[InIndex * 2 + 0];
	InNode.Matrix.U.X = Data[InIndex * 2 + 1];
}

static void PlaceNode_ScaleRotation(layer::Node& InNode, const void* InBinData, uint32 InIndex)
{
	const float* Data = mm::Cast<float>(InBinData);

	InNode.Matrix.S.Y = Data[InIndex * 4 + 0];
	InNode.Matrix.U.X = Data[InIndex * 4 + 1];
	InNode.Matrix.S.X = Data[InIndex * 4 + 2];
	InNode.Matrix.U.Y = Data[InIndex * 4 + 3];
}

static void PlaceNode_ColorAdd(layer::Node& InNode, const void* InBinData, uint32 InIndex)
{
	const uint8* Data = mm::Cast<uint8>(InBinData);

	InNode.Color.Add.R = Data[InIndex * 4 + 0] / 255.0f;
	InNode.Color.Add.G = Data[InIndex * 4 + 1] / 255.0f;
	InNode.Color.Add.B = Data[InIndex * 4 + 2] / 255.0f;
}

static void PlaceNode_ColorMul(layer::Node& InNode, const void* InBinData, uint32 InIndex)
{
	const uint8* Data = mm::Cast<uint8>(InBinData);

	InNode.Color.Mul.R = Data[InIndex * 4 + 0] / 255.0f;
	InNode.Color.Mul.G = Data[InIndex * 4 + 1] / 255.0f;
	InNode.Color.Mul.B = Data[InIndex * 4 + 2] / 255.0f;
	InNode.Color.Mul.A = Data[InIndex * 4 + 3] / 255.0f;
}

static void PlaceNode_Color(layer::Node& InNode, const void* InBinData, uint32 InIndex)
{
	const uint8* Data = mm::Cast<uint8>(InBinData);

	InNode.Color.Mul.R = Data[InIndex * 8 + 0] / 255.0f;
	InNode.Color.Mul.G = Data[InIndex * 8 + 1] / 255.0f;
	InNode.Color.Mul.B = Data[InIndex * 8 + 2] / 255.0f;
	InNode.Color.Mul.A = Data[InIndex * 8 + 3] / 255.0f;
	InNode.Color.Add.R = Data[InIndex * 8 + 4] / 255.0f;
	InNode.Color.Add.G = Data[InIndex * 8 + 5] / 255.0f;
	InNode.Color.Add.B = Data[InIndex * 8 + 6] / 255.0f;
}

static void PlaceNode_Blend(layer::Node& InNode, const void* InBinData, uint32 InIndex)
{
	InNode.Flags.Set(layer::NodeFlag_Blend);
	InNode.BlendMode = layer::BlendMode(InIndex);
}

static mm::StaticFunction<void(layer::Node&, const void*, uint32)> PlaceFunctionTable[] =
{
	&PlaceNode_Position,
	&PlaceNode_Scale,
	&PlaceNode_Rotation,
	&PlaceNode_ScaleRotation,
	&PlaceNode_ColorAdd,
	&PlaceNode_ColorMul,
	&PlaceNode_Color,
	&PlaceNode_Blend,
};

static void PlaceNode_Int8(layer::Node& InNode, layer::bin::DefPlaceChannelType InChannelType, const void* InBinData, const void* InBinIndices)
{
	PlaceFunctionTable[InChannelType](InNode, InBinData, mm::Cast<uint8>(InBinIndices)[InNode.PlaceKeyFrameIndex]);
}

static void PlaceNode_Int16(layer::Node& InNode, layer::bin::DefPlaceChannelType InChannelType, const void* InBinData, const void* InBinIndices)
{
	PlaceFunctionTable[InChannelType](InNode, InBinData, mm::Cast<uint16>(InBinIndices)[InNode.PlaceKeyFrameIndex]);
}

static void PlaceNode_Int32(layer::Node& InNode, layer::bin::DefPlaceChannelType InChannelType, const void* InBinData, const void* InBinIndices)
{
	PlaceFunctionTable[InChannelType](InNode, InBinData, mm::Cast<uint32>(InBinIndices)[InNode.PlaceKeyFrameIndex]);
}

void layer::ObjPlace::PlaceNode(layer::Node& InNode, const layer::bin::DefPlace* InBinPlace)
{
	static mm::StaticFunction<void(layer::Node&, layer::bin::DefPlaceChannelType, const void*, const void*)> FunctionTable[] =
	{
		&PlaceNode_Int8,
		&PlaceNode_Int16,
		&PlaceNode_Int32,
	};

	for (uint32 i = 0; i < InBinPlace->ChannelCount; ++i)
	{
		FunctionTable[InBinPlace->ChannelFormats[i]](InNode, InBinPlace->ChannelTypes[i], mm::Mem::Offset(DefWork->BinPlaceData, InBinPlace->ChannelDataOffsets[i]), mm::Mem::Offset(DefWork->BinPlaceData, InBinPlace->ChannelIndicesOffsets[i]));
	}
}

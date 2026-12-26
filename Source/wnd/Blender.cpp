#include "Blender.h"

wnd::Blender::Blender()
{
}

wnd::Blender::~Blender()
{
}

void wnd::Blender::Update(const wnd::UpdateInfo& InUpdateInfo)
{
	if (BlendNode)
	{
		BlendAlpha += InUpdateInfo.DeltaTime / BlendDuration;

		if (BlendAlpha >= 1.0f)
		{
			BlendNode = nullptr;
			BlendAlpha = 0.0f;
		}
	}

	for (uint32 i = 0; i < wnd::WIND_CHANNEL_MAX; ++i)
	{
		if (BlendNode)
		{
			if (Node)
			{
				Channels[i] = mm::Vec3::LerpStable(BlendNode->GetChannel(i), Node->GetChannel(i), BlendAlpha);
			}
			else
			{
				Channels[i] = BlendNode->GetChannel(i);
			}
		}
		else if (Node)
		{
			Channels[i] = Node->GetChannel(i);
		}
		else
		{
			Channels[i] = mm::Vec3::Zero;
		}
	}
}

void wnd::Blender::SetNode(wnd::Node* InNode)
{
	Node = InNode;
	BlendNode = nullptr;
	BlendDuration = 0.0f;
}

void wnd::Blender::ChangeNode(wnd::Node* InNode, float InBlendDuration)
{
	MM_ASSERT(mm::Math::Abs(InBlendDuration) > FLT_EPSILON);

	if (not BlendNode or BlendAlpha >= 0.5f)
	{
		BlendNode = Node;
	}

	Node = InNode;
	BlendDuration = InBlendDuration;
	BlendAlpha = 0.0f;
}

wnd::Node* wnd::Blender::GetNode() const
{
	return Node;
}

wnd::Node* wnd::Blender::GetBlendNode() const
{
	return BlendNode;
}

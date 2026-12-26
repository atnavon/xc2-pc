#pragma once

#include "wnd.h"

#include "Node.h"

MM_NAMESPACE(wnd)

class Blender : public wnd::Node
{
public:
	Blender();
	virtual ~Blender() override;
	virtual void Update(const wnd::UpdateInfo& InUpdateInfo) override;
	void SetNode(wnd::Node* InNode);
	void ChangeNode(wnd::Node* InNode, float InBlendDuration);
	wnd::Node* GetNode() const;
	wnd::Node* GetBlendNode() const;

protected:
	wnd::Node* Node = nullptr;
	wnd::Node* BlendNode = nullptr;
	float BlendDuration = 0.0f;
	float BlendAlpha = 0.0f;
};

MM_NAMESPACE_END()

#pragma once

#include "layer.h"

#include "ObjActDef.h"

MM_NAMESPACE(layer)

class ObjPlace : public layer::ObjActDef
{
public:
	ObjPlace();
	virtual ~ObjPlace() override;
	void UpdatePlace();
	float UpdateGlobalTimer();
	void UpdateNodes(float InElapsedTime);
	void ResetNode(layer::Node& InNode, const layer::bin::DefNode* InBinNode);
	void PlaceNode(layer::Node& InNode, const layer::bin::DefPlace* InBinPlace);

protected:
};

MM_NAMESPACE_END()

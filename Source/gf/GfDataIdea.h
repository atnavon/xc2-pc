#pragma once

#include "gf.h"

MM_NAMESPACE(gf)

class GfDataIdea : public mm::NoInstance
{
public:
	static uint32 GetLevel(const GfDriverIdeagramData& InIdeagramData, GfIdea InIdea);
	static void SetLevel(GfDriverIdeagramData& InIdeagramData, GfIdea InIdea, uint32 InLevel);
	static uint32 GetPoint(const GfDriverIdeagramData& InIdeagramData, GfIdea InIdea);
	static void SetPoint(GfDriverIdeagramData& InIdeagramData, GfIdea InIdea, uint32 InPoint);
	static GfAttribute GetIdeaAttribute1(GfIdea InIdea);
	static GfAttribute GetIdeaAttribute2(GfIdea InIdea);
	static GfIdea GetAttributeIdea(GfAttribute InAttribute);
};

MM_NAMESPACE_END()

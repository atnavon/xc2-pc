#include "VertexFetch.h"

#include "Debug.h"
#include "Device.h"
#include "Helpers.h"
#include "PipelineVk.h"

#include <Volk/volk.h>

grlib::VertexFetch::~VertexFetch()
{
	Finalize();
}

void grlib::VertexFetch::Initialize(const grlib::VertexFetchInput* InInputs, uint32 InInputCount)
{
	Finalize();

	BindingsBitmap = 0;

	Count = InInputCount;

	for (uint32 i = 0; i < InInputCount; ++i)
	{
		const grlib::VertexFetchInput& Element = InInputs[i];

		Locations[i] = Element.Index;
		Bindings[i] = Element.Stream;
		FormatsVk[i] = grlib::GetFormatVk(Element.Format);
		Offsets[i] = Element.Offset;

		mm::Bit::Set(BindingsBitmap, Element.Stream);
	}
}

void grlib::VertexFetch::Finalize()
{
}

void grlib::VertexFetch::BindVertexFetch() const
{
	grlib::PipelineVk::SetVertexInput(Count, Locations, Bindings, mm::PtrCast<VkFormat>(FormatsVk), Offsets, BindingsBitmap);
}

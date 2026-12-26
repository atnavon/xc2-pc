#include "VertexManager.h"

#include "grlib/IndexBuffer.h"
#include "grlib/VertexBuffer.h"

static float QuadTexVertices[] =
{
	-1.0f, -1.0f,  0.5f,  0.0f,  1.0f,
	 1.0f, -1.0f,  0.5f,  1.0f,  1.0f,
	 1.0f,  1.0f,  0.5f,  1.0f,  0.0f,
	-1.0f,  1.0f,  0.5f,  0.0f,  0.0f,
};

static uint8 QuadTexIndices[] =
{
	1, 2, 0, 3,
};

static float PlaneVertices[] =
{
	 0.0f, 0.0f,  0.0f,
	-1.0f, 0.0f, -1.0f,
	 1.0f, 0.0f, -1.0f,
	 1.0f, 0.0f,  1.0f,
	-1.0f, 0.0f,  1.0f,
};

static uint8 PlaneIndices[] =
{
	0, 1, 2, 3, 4, 1,
};

static float PlaneQuadSidesVertices[] =
{
	 0.0f, 0.00f,  0.0f,
	-1.0f, 0.00f, -1.0f,
	 1.0f, 0.00f, -1.0f,
	 1.0f, 0.00f,  1.0f,
	-1.0f, 0.00f,  1.0f,
	-1.0f, 0.02f, -1.0f,
	 1.0f, 0.02f, -1.0f,
	 1.0f, 0.02f,  1.0f,
	-1.0f, 0.02f,  1.0f,
};

static uint8 PlaneQuadSidesIndices[] =
{
	0, 2, 1,
	0, 3, 2,
	0, 4, 3,
	0, 1, 4,
	1, 2, 6,
	5, 1, 6,
	3, 4, 8,
	7, 3, 8,
	5, 8, 4,
	1, 5, 4,
	2, 3, 7,
	6, 2, 7,
};

static float PlaneBoxVertices[] =
{
	 0.0f, -1.0f,  0.0f,
	-1.0f, -1.0f, -1.0f,
	 1.0f, -1.0f, -1.0f,
	 1.0f, -1.0f,  1.0f,
	-1.0f, -1.0f,  1.0f,
	 0.0f,  0.0f,  0.0f,
	-1.0f,  0.0f, -1.0f,
	 1.0f,  0.0f, -1.0f,
	 1.0f,  0.0f,  1.0f,
	-1.0f,  0.0f,  1.0f,
};

static uint8 PlaneBoxIndices[] =
{
	0, 2, 1,
	0, 3, 2,
	0, 4, 3,
	0, 1, 4,
	5, 6, 7,
	5, 7, 8,
	5, 8, 9,
	5, 9, 6,
	1, 2, 7,
	6, 1, 7,
	3, 4, 9,
	8, 3, 9,
	6, 9, 4,
	1, 6, 4,
	2, 3, 8,
	7, 2, 8,
};

cloud::VertexManager::VertexManager()
{
}

cloud::VertexManager::~VertexManager()
{
	for (uint32 i = 0; i < cloud::VertexType_COUNT; ++i)
	{
		mm::Delete(cloud::Mem_Work, IndexBuffers[i]);
		mm::Delete(cloud::Mem_Work, VertexBuffers[i]);
	}
}

void cloud::VertexManager::Initialize()
{
	for (uint32 i = 0; i < cloud::VertexType_COUNT; ++i)
	{
		IndexBuffers[i] = mm::New<grlib::IndexBuffer>(MM_TAG_ALLOC(cloud::Mem_Work));
		VertexBuffers[i] = mm::New<grlib::VertexBuffer>(MM_TAG_ALLOC(cloud::Mem_Work));
	}

	VertexBuffers[cloud::VertexType_ScreenQuad]->Initialize(QuadTexVertices, 4, 5 * sizeof(float));
	VertexBuffers[cloud::VertexType_ScreenQuad]->SetDebugName("Cloud quad tex vtx");
	IndexBuffers[cloud::VertexType_ScreenQuad]->Initialize(QuadTexIndices, 4, grlib::PrimitiveType_TriangleStrip, grlib::IndexType_Int8);
	IndexBuffers[cloud::VertexType_ScreenQuad]->SetDebugName("Cloud quad tex idx");

	VertexBuffers[cloud::VertexType_PlaneQuad]->Initialize(PlaneVertices, 5, 3 * sizeof(float));
	VertexBuffers[cloud::VertexType_PlaneQuad]->SetDebugName("Cloud plane quad vtx");
	IndexBuffers[cloud::VertexType_PlaneQuad]->Initialize(PlaneIndices, 6, grlib::PrimitiveType_TriangleFan, grlib::IndexType_Int8);
	IndexBuffers[cloud::VertexType_PlaneQuad]->SetDebugName("Cloud plane quad idx");

	VertexBuffers[cloud::VertexType_PlaneQuadSides]->Initialize(PlaneQuadSidesVertices, 9, 3 * sizeof(float));
	VertexBuffers[cloud::VertexType_PlaneQuadSides]->SetDebugName("Cloud plane quad sides vtx");
	IndexBuffers[cloud::VertexType_PlaneQuadSides]->Initialize(PlaneQuadSidesIndices, 36, grlib::PrimitiveType_TriangleList, grlib::IndexType_Int8);
	IndexBuffers[cloud::VertexType_PlaneQuadSides]->SetDebugName("Cloud plane quad sides idx");

	VertexBuffers[cloud::VertexType_PlaneBox]->Initialize(PlaneBoxVertices, 10, 3 * sizeof(float));
	VertexBuffers[cloud::VertexType_PlaneBox]->SetDebugName("Cloud plane box vtx");
	IndexBuffers[cloud::VertexType_PlaneBox]->Initialize(PlaneBoxIndices, 48, grlib::PrimitiveType_TriangleList, grlib::IndexType_Int8);
	IndexBuffers[cloud::VertexType_PlaneBox]->SetDebugName("Cloud plane box idx");

	InitializeHalfSphere();
}

void cloud::VertexManager::InitializeHalfSphere()
{
	constexpr uint32 SectionCount = 16;
	constexpr uint32 VertexCount = SectionCount * (SectionCount / 2) + 1;
	DirectX::XMFLOAT3 VertexData[VertexCount];
	DirectX::XMFLOAT3* VertexCursor = VertexData;

	*VertexCursor++ = DirectX::XMFLOAT3(0.0f, 1.0f, 0.0f);

	for (uint32 i = 0; i < SectionCount / 2; ++i)
	{
		float HCos;
		float HSin;

		mm::Math::SinCos((i + 1) * (1.0f / SectionCount) * MM_PI, HSin, HCos);

		for (uint32 j = 0; j < SectionCount; ++j)
		{
			float VCos;
			float VSin;

			mm::Math::SinCos(j * (1.0f / SectionCount) * MM_PI * 2.0f, VSin, VCos);

			*VertexCursor++ = DirectX::XMFLOAT3(HSin * VSin, HCos, HSin * VCos);
		}
	}

	VertexBuffers[cloud::VertexType_HalfSphere]->Initialize(VertexData, VertexCount, sizeof(DirectX::XMFLOAT3));
	VertexBuffers[cloud::VertexType_HalfSphere]->SetDebugName("Cloud half sphere vtx");

	constexpr uint32 IndexCount = (SectionCount - 1) * (SectionCount / 2) * 6;
	uint16 IndexData[IndexCount];
	uint16* IndexCursor = IndexData;

	for (uint32 i = 0; i < SectionCount; ++i)
	{
		*IndexCursor++ = 0;
		*IndexCursor++ = ((i + 1) % SectionCount) + 1;
		*IndexCursor++ = i + 1;
	}

	for (uint32 i = 0; i < (SectionCount / 2) - 1; ++i)
	{
		uint16 HIndex1 = (i * SectionCount) + 1;
		uint16 HIndex2 = ((i + 1) * SectionCount) + 1;

		for (uint32 j = 0; j < SectionCount; ++j)
		{
			uint16 VIndex1 = HIndex1 + j;
			uint16 VIndex2 = HIndex2 + j;

			if (j == SectionCount - 1)
			{
				*IndexCursor++ = VIndex1;
				*IndexCursor++ = HIndex1;
				*IndexCursor++ = VIndex2;
				*IndexCursor++ = VIndex2;
				*IndexCursor++ = HIndex1;
				*IndexCursor++ = HIndex2;
			}
			else
			{
				*IndexCursor++ = VIndex1;
				*IndexCursor++ = VIndex1 + 1;
				*IndexCursor++ = VIndex2;
				*IndexCursor++ = VIndex2;
				*IndexCursor++ = VIndex1 + 1;
				*IndexCursor++ = VIndex2 + 1;
			}
		}
	}

	IndexBuffers[cloud::VertexType_HalfSphere]->Initialize(IndexData, IndexCount, grlib::PrimitiveType_TriangleList, grlib::IndexType_Int16);
	IndexBuffers[cloud::VertexType_HalfSphere]->SetDebugName("Cloud half sphere idx");
}

void cloud::VertexManager::Draw(cloud::VertexType InType)
{
	VertexBuffers[InType]->BindVertexBuffer(0, 0);
	IndexBuffers[InType]->Draw();
}

#include "DrShdDataManager.h"

#include "DeviceFile.h"
#include "DrManager.h"
#include "DrShdDataDepthPassShader.h"
#include "DrShdDataMpfShader.h"
#include "DrShdDataShader.h"
#include "DrShdDataShadowPassShader.h"
#include "DrShdDataStreamOutShader.h"
#include "File.h"
#include "WorkUtil.h"

#include "grlib/BufferWriter.h"
#include "grlib/State.h"

static constexpr float ScreenTriangleVertexData[] =
{
	-1.0f, -1.0f,  0.5f,
	 3.0f, -1.0f,  0.5f,
	-1.0f,  3.0f,  0.5f,
};

static constexpr float ScreenTriangleTexVertexData[] =
{
	-1.0f, -1.0f,  0.5f,  0.0f,  1.0f,
	 3.0f, -1.0f,  0.5f,  2.0f,  1.0f,
	-1.0f,  3.0f,  0.5f,  0.0f, -1.0f,
};

static constexpr float ScreenQuadVertexData[] =
{
	-1.0f, -1.0f,  0.5f,
	 1.0f, -1.0f,  0.5f,
	 1.0f,  1.0f,  0.5f,
	-1.0f,  1.0f,  0.5f,
};

static constexpr float ScreenQuadTexVertexData[] =
{
	-1.0f, -1.0f,  0.5f,  0.0f,  1.0f,
	 1.0f, -1.0f,  0.5f,  1.0f,  1.0f,
	 1.0f,  1.0f,  0.5f,  1.0f,  0.0f,
	-1.0f,  1.0f,  0.5f,  0.0f,  0.0f,
};

static constexpr float BoxVertexData[] =
{
	-1.0f, -1.0f, -1.0f,
	 1.0f, -1.0f, -1.0f,
	 1.0f, -1.0f,  1.0f,
	-1.0f, -1.0f,  1.0f,
	-1.0f,  1.0f, -1.0f,
	 1.0f,  1.0f, -1.0f,
	 1.0f,  1.0f,  1.0f,
	-1.0f,  1.0f,  1.0f,
};

static constexpr float ParticleMeshVertexData[] =
{
	 0.0f,  0.0f, mm::BitCast<float>(0xCCFFFFFF),
	 0.0f,  1.0f, mm::BitCast<float>(0x00FFFFFF),
	 1.0f,  0.0f, mm::BitCast<float>(0x00FFFFFF),
	 0.0f, -1.0f, mm::BitCast<float>(0x00FFFFFF),
	-1.0f,  0.0f, mm::BitCast<float>(0x00FFFFFF),
};

static constexpr uint8 ScreenTriangleIndexData[] =
{
	0, 1, 2,
};

static constexpr uint8 ScreenQuadIndexData[] =
{
	1, 2, 0, 3,
};

static constexpr uint8 BoxIndexData[] =
{
	3, 2, 1,
	3, 1, 0,
	4, 5, 6,
	4, 6, 7,
	0, 1, 5,
	0, 5, 4,
	2, 3, 7,
	2, 7, 6,
	4, 7, 3,
	4, 3, 0,
	1, 2, 6,
	1, 6, 5,
};

static constexpr uint8 ParticleMeshIndexData[] =
{
	0, 1, 2, 3, 4, 1,
};

ml::DrShdDataManager::DrShdDataManager(ml::DrManager* InDrawManager)
{
	DrawManager = InDrawManager;

	InitializeWork();
	InitializeShaders();
}

ml::DrShdDataManager::~DrShdDataManager()
{
	mm::Release(ShaderFile);
	mm::DestructN(StreamOutShaders, ml::DrShdDataStreamOutType_COUNT);
	mm::DestructN(DepthShaders, ml::DrShdDataDepthPassType_COUNT);
	mm::DestructN(ShadowShaders, ml::DrShdDataShadowPassType_COUNT);
	mm::DestructN(MpfShaders, ml::DrShdDataMpfType_COUNT);
	mm::Free(DrawManager->GetSysMem(), WorkBuffer);
}

void ml::DrShdDataManager::InitializeWork()
{
	for (int32 i = 0; i < ml::DrShdDataFetchType_COUNT; ++i)
	{
		VertexFetches[i].InitializeData(ml::DrShdDataFetchType(i));
	}

	ScreenTriangleVertexBuffer.Initialize(ScreenTriangleVertexData, 3, 3 * sizeof(float));
	ScreenTriangleVertexBuffer.SetDebugName("Screen triangle vtx");

	ScreenTriangleTexVertexBuffer.Initialize(ScreenTriangleTexVertexData, 3, 5 * sizeof(float));
	ScreenTriangleTexVertexBuffer.SetDebugName("Screen triangle tex vtx");

	ScreenQuadVertexBuffer.Initialize(ScreenQuadVertexData, 4, 3 * sizeof(float));
	ScreenQuadVertexBuffer.SetDebugName("Screen quad vtx");

	ScreenQuadTexVertexBuffer.Initialize(ScreenQuadTexVertexData, 4, 5 * sizeof(float));
	ScreenQuadTexVertexBuffer.SetDebugName("Screen quad tex vtx");

	BoxVertexBuffer.Initialize(BoxVertexData, 8, 3 * sizeof(float));
	BoxVertexBuffer.SetDebugName("Box vtx");

	ParticleMeshVertexBuffer.Initialize(ParticleMeshVertexData, 5, 3 * sizeof(float));
	ParticleMeshVertexBuffer.SetDebugName("Particle mesh vtx");

	ScreenTriangleIndexBuffer.Initialize(ScreenTriangleIndexData, 3, grlib::PrimitiveType_TriangleList, grlib::IndexType_Int8);
	ScreenTriangleIndexBuffer.SetDebugName("Screen triangle idx");

	ScreenQuadIndexBuffer.Initialize(ScreenQuadIndexData, 4, grlib::PrimitiveType_TriangleStrip, grlib::IndexType_Int8);
	ScreenQuadIndexBuffer.SetDebugName("Screen quad idx");

	BoxIndexBuffer.Initialize(BoxIndexData, 36, grlib::PrimitiveType_TriangleList, grlib::IndexType_Int8);
	BoxIndexBuffer.SetDebugName("Box idx");

	ParticleMeshIndexBuffer.Initialize(ParticleMeshIndexData, 6, grlib::PrimitiveType_TriangleFan, grlib::IndexType_Int8);
	ParticleMeshIndexBuffer.SetDebugName("Particle mesh idx");

	uint32 StreamOutBufferSize = (sizeof(float) * 4 * 3) * 8000;
#ifdef SWITCH2_EDITION
	grlib::BufferUsageFlags StreamOutUsageFlags = grlib::BufferUsageFlag_Storage | grlib::BufferUsageFlag_Vertex;
#else
	grlib::BufferUsageFlags StreamOutUsageFlags = grlib::BufferUsageFlag_Storage | grlib::BufferUsageFlag_StreamOut | grlib::BufferUsageFlag_Vertex;
#endif

	StreamOutBuffers[0].Initialize(StreamOutBufferSize, StreamOutUsageFlags, grlib::BufferAccessFlag_None);
	StreamOutBuffers[1].Initialize(StreamOutBufferSize, StreamOutUsageFlags, grlib::BufferAccessFlag_None);
	StreamOutBuffers[0].SetDebugName("Stream out[0]");
	StreamOutBuffers[1].SetDebugName("Stream out[1]");

	InitializeRainGeometry();
	InitializeAlphaTestUniforms();
}

void ml::DrShdDataManager::InitializeShaders()
{
	ShaderFile = mm::New<ml::File>(MM_TAG_ALLOC(ml::WorkUtil::GetWorkMem()), ml::WorkUtil::GetWorkMem());
	ShaderFile->ReadSync(DrawManager->GetDataMem(), "/monolib/shader/shd_post.wishp");

	ShaderList.Initialize(ShaderFile->GetData(), 1023, true);

	mm::PackedBufferBuilder Builder;

	Builder.Reserve<ml::DrShdDataStreamOutShader>(ml::DrShdDataStreamOutType_COUNT);
	Builder.Reserve<ml::DrShdDataDepthPassShader>(ml::DrShdDataDepthPassType_COUNT);
	Builder.Reserve<ml::DrShdDataShadowPassShader>(ml::DrShdDataShadowPassType_COUNT);
	Builder.Reserve<ml::DrShdDataMpfShader>(ml::DrShdDataMpfType_COUNT);

	WorkBuffer = Builder.Allocate(MM_TAG_ALLOC(DrawManager->GetSysMem()));

	const grlib::bin::ShaderList* BinShaderList = mm::Cast<grlib::bin::ShaderList>(ShaderFile->GetData());

	for (uint32 i = 0; i < ShaderList.GetCategoryCount(); ++i)
	{
		uint32 CategoryFirstShaderIndex = ShaderList.GetCategoryFirstShaderIndex(i);
		uint32 CategoryShaderCount = ShaderList.GetCategoryShaderCount(i);

		CategoryShaders[i] = ShaderList.GetShader(CategoryFirstShaderIndex);

		for (uint32 j = 0; j < CategoryShaderCount; ++j)
		{
			const grlib::bin::ShaderInfo* BinShaderInfo = mm::Mem::Offset<grlib::bin::ShaderInfo>(BinShaderList, BinShaderList->ShaderInfosOffset, CategoryFirstShaderIndex + j);

			if (BinShaderInfo->FetchMode != 2)
			{
				CategoryShaders[i][j].SetVertexFetch(0, &VertexFetches[BinShaderInfo->FetchType]);

				uint16 SecondFetchType = NO_INDEX;

				switch (ml::DrShdDataFetchType(BinShaderInfo->FetchType))
				{
					case ml::DrShdDataFetchType_ZBuffObj:
						SecondFetchType = ml::DrShdDataFetchType_MofZBuffObj;
						break;
					case ml::DrShdDataFetchType_ZBuffObjTex:
						SecondFetchType = ml::DrShdDataFetchType_MofZBuffObjTex;
						break;
					case ml::DrShdDataFetchType_ZBuffMot:
						SecondFetchType = ml::DrShdDataFetchType_MofZBuffMot;
						break;
					case ml::DrShdDataFetchType_ZBuffMotTex:
						SecondFetchType = ml::DrShdDataFetchType_MofZBuffMotTex;
						break;
					case ml::DrShdDataFetchType_ZBuffObjAL:
						SecondFetchType = ml::DrShdDataFetchType_MofZBuffObjAL;
						break;
					case ml::DrShdDataFetchType_ZBuffObjTexAL:
						SecondFetchType = ml::DrShdDataFetchType_MofZBuffObjTexAL;
						break;
					case ml::DrShdDataFetchType_ZBuffMotAL:
						SecondFetchType = ml::DrShdDataFetchType_MofZBuffMotAL;
						break;
					case ml::DrShdDataFetchType_ZBuffMotTexAL:
						SecondFetchType = ml::DrShdDataFetchType_MofZBuffMotTexAL;
						break;
					case ml::DrShdDataFetchType_ShadowObj:
						SecondFetchType = ml::DrShdDataFetchType_MofShadowObj;
						break;
					case ml::DrShdDataFetchType_ShadowObjTex:
						SecondFetchType = ml::DrShdDataFetchType_MofShadowObjTex;
						break;
					case ml::DrShdDataFetchType_ShadowMot:
						SecondFetchType = ml::DrShdDataFetchType_MofShadowMot;
						break;
					case ml::DrShdDataFetchType_ShadowMotTex:
						SecondFetchType = ml::DrShdDataFetchType_MofShadowMotTex;
						break;
					case ml::DrShdDataFetchType_Mpf_Pre_Bill:
						SecondFetchType = ml::DrShdDataFetchType_Mpf_Pre_Dithe_Bill;
						break;
					case ml::DrShdDataFetchType_Mpf_Pre_Bill_Nuki:
						SecondFetchType = ml::DrShdDataFetchType_Mpf_Pre_Dithe_Bill_Nuki;
						break;
					case ml::DrShdDataFetchType_Mpf_Pre_Bill_Nuki_Layer:
						SecondFetchType = ml::DrShdDataFetchType_Mpf_Pre_Dithe_Bill_Nuki_Layer;
						break;
					case ml::DrShdDataFetchType_Mpf_Pre_Mdl:
						SecondFetchType = ml::DrShdDataFetchType_Mpf_Pre_Dithe_Mdl;
						break;
					case ml::DrShdDataFetchType_Mpf_Pre_Mdl_Nuki:
						SecondFetchType = ml::DrShdDataFetchType_Mpf_Pre_Dithe_Mdl_Nuki;
						break;
					case ml::DrShdDataFetchType_Mpf_Pre_Mdl_Nuki_Layer:
						SecondFetchType = ml::DrShdDataFetchType_Mpf_Pre_Dithe_Mdl_Nuki_Layer;
						break;
					case ml::DrShdDataFetchType_Mpf_Pre_Mdl_Def:
						SecondFetchType = ml::DrShdDataFetchType_Mpf_Pre_Dithe_Mdl_Def;
						break;
					case ml::DrShdDataFetchType_Mpf_Pre_Mdl_Def_Nuki:
						SecondFetchType = ml::DrShdDataFetchType_Mpf_Pre_Dithe_Mdl_Def_Nuki;
						break;
					case ml::DrShdDataFetchType_Mpf_Pre_Mdl_Def_Nuki_Layer:
						SecondFetchType = ml::DrShdDataFetchType_Mpf_Pre_Dithe_Mdl_Def_Nuki_Layer;
						break;
					case ml::DrShdDataFetchType_MeshVtxObj:
						SecondFetchType = ml::DrShdDataFetchType_MeshVtxAdd;
						break;
					case ml::DrShdDataFetchType_Mpf_Pre_Mdl_Layer:
						SecondFetchType = ml::DrShdDataFetchType_Mpf_Pre_Dithe_Mdl_Layer;
						break;
					case ml::DrShdDataFetchType_ShadowFw:
						SecondFetchType = ml::DrShdDataFetchType_ShadowFw;
						break;
				}

				if (SecondFetchType != NO_INDEX)
				{
					CategoryShaders[i][j].SetVertexFetch(1, &VertexFetches[SecondFetchType]);
				}
			}
		}
	}

	StreamOutShaders = Builder.AddManyUninitialized<ml::DrShdDataStreamOutShader>(ml::DrShdDataStreamOutType_COUNT);
	DepthShaders = Builder.AddManyUninitialized<ml::DrShdDataDepthPassShader>(ml::DrShdDataDepthPassType_COUNT);
	ShadowShaders = Builder.AddManyUninitialized<ml::DrShdDataShadowPassShader>(ml::DrShdDataShadowPassType_COUNT);
	MpfShaders = Builder.AddManyUninitialized<ml::DrShdDataMpfShader>(ml::DrShdDataMpfType_COUNT);

	for (uint32 i = 0; i < ml::DrShdDataStreamOutType_COUNT; ++i)
	{
		mm::Construct(StreamOutShaders + i, &CategoryShaders[ml::DrShdDataCategory_StreamOut][i], ml::DrShdDataStreamOutType(i));
	}

	for (uint32 i = 0; i < ml::DrShdDataDepthPassType_COUNT; ++i)
	{
		mm::Construct(DepthShaders + i, &CategoryShaders[ml::DrShdDataCategory_DepthPass][i], ml::DrShdDataDepthPassType(i));
	}

	for (uint32 i = 0; i < ml::DrShdDataShadowPassType_COUNT; ++i)
	{
		mm::Construct(ShadowShaders + i, &CategoryShaders[ml::DrShdDataCategory_ShadowPass][i], ml::DrShdDataShadowPassType(i));
	}

	for (uint32 i = 0; i < ml::DrShdDataMpfType_COUNT; ++i)
	{
		mm::Construct(MpfShaders + i, &CategoryShaders[ml::DrShdDataCategory_Mpf][i], ml::DrShdDataMpfType(i));
	}
}

void ml::DrShdDataManager::InitializeRainGeometry()
{
	struct V_Rain
	{
		float Pos[3];
		float TexCoord[2];
	};

	constexpr uint32 SectionCount = 25;
	constexpr uint32 VertexCount = 4 * SectionCount;
	V_Rain VertexData[VertexCount];

	for (uint32 i = 0; i < SectionCount; ++i)
	{
		float Sin;
		float Cos;

		mm::Math::SinCos(((i * 15.0f) * MM_PI) / 180.0f, Sin, Cos);

		VertexData[i].Pos[0] = Cos;
		VertexData[i].Pos[1] = 1.0f;
		VertexData[i].Pos[2] = Sin;
		VertexData[i].TexCoord[0] = mm::Math::FDiv(i, SectionCount - 1);
		VertexData[i].TexCoord[1] = 0.25f;

		VertexData[i + SectionCount].Pos[0] = Cos;
		VertexData[i + SectionCount].Pos[1] = -1.0f;
		VertexData[i + SectionCount].Pos[2] = Sin;
		VertexData[i + SectionCount].TexCoord[0] = mm::Math::FDiv(i, SectionCount - 1);
		VertexData[i + SectionCount].TexCoord[1] = 0.75f;

		VertexData[i + SectionCount * 2].Pos[0] = 0.0f;
		VertexData[i + SectionCount * 2].Pos[1] = 1.5f;
		VertexData[i + SectionCount * 2].Pos[2] = 0.0f;
		VertexData[i + SectionCount * 2].TexCoord[0] = mm::Math::FDiv(i + 0.5f, SectionCount - 1);
		VertexData[i + SectionCount * 2].TexCoord[1] = 0.0f;

		VertexData[i + SectionCount * 3].Pos[0] = 0.0f;
		VertexData[i + SectionCount * 3].Pos[1] = -1.5f;
		VertexData[i + SectionCount * 3].Pos[2] = 0.0f;
		VertexData[i + SectionCount * 3].TexCoord[0] = mm::Math::FDiv(i + 0.5f, SectionCount - 1);
		VertexData[i + SectionCount * 3].TexCoord[1] = 1.0f;
	}

	RainMeshVertexBuffer.Initialize(VertexData, mm::CountOf(VertexData), sizeof(V_Rain));
	RainMeshVertexBuffer.SetDebugName("Rain mesh vtx");

	constexpr uint32 IndexCount = 2 * 2 * 3 * (SectionCount - 1);
	uint16 IndexData[IndexCount];
	uint16* Cursor = IndexData;

	for (uint32 i = 0; i < SectionCount - 1; ++i)
	{
		*Cursor++ = i;
		*Cursor++ = i + 1;
		*Cursor++ = i + SectionCount + 1;
		*Cursor++ = i;
		*Cursor++ = i + SectionCount + 1;
		*Cursor++ = i + SectionCount;
	}

	for (uint32 i = 0; i < SectionCount - 1; ++i)
	{
		*Cursor++ = i;
		*Cursor++ = i + SectionCount * 2;
		*Cursor++ = i + 1;
		*Cursor++ = i + SectionCount;
		*Cursor++ = i + SectionCount + 1;
		*Cursor++ = i + SectionCount * 3;
	}

	RainMeshIndexBuffer.Initialize(IndexData, mm::CountOf(IndexData), grlib::PrimitiveType_TriangleList, grlib::IndexType_Int16);
	RainMeshIndexBuffer.SetDebugName("Rain mesh idx");
}

void ml::DrShdDataManager::InitializeAlphaTestUniforms()
{
	static constexpr const float AlphaRefValues[] =
	{
		0.01f,
		0.1f,
		0.2f,
		0.3f,
		0.4f,
		0.5f,
		0.6f,
		0.7f,
		0.8f,
		0.9f,
		0.99f,
	};

	AlphaTestUniformBlockArray.Initialize(mm::CountOf(AlphaRefValues), sizeof(float), grlib::BufferUsageFlag_Uniform, grlib::BufferAccessFlag_Write);
	AlphaTestUniformBlockArray.SetDebugName("Alpha test");

	grlib::BufferWriter Writer;

	for (uint32 i = 0; i < mm::CountOf(AlphaRefValues); ++i)
	{
		grlib::Buffer1* UniformBlock = AlphaTestUniformBlockArray.Get(i);

		Writer.SetBuffer(UniformBlock->GetBuffer());
		Writer.Float(AlphaRefValues[i]);
		UniformBlock->Flush();
	}
}

grlib::Buffer1* ml::DrShdDataManager::GetStreamOutBuffer(uint32 InIndex)
{
	MM_ASSERT(InIndex < 2);

	return &StreamOutBuffers[InIndex];
}

grlib::Buffer1* ml::DrShdDataManager::GetAlphaTestUniformBlock(float InAlphaRef)
{
	uint32 UniformBlockIndex = mm::Math::Min(mm::Math::Trunc(InAlphaRef * 10.0f), 10);

	return AlphaTestUniformBlockArray.Get(UniformBlockIndex);
}

ml::DrShdDataShader& ml::DrShdDataManager::GetDebugShader(ml::DrShdDataDebugType InType)
{
	return CategoryShaders[ml::DrShdDataCategory_Debug][InType];
}

ml::DrShdDataShader& ml::DrShdDataManager::GetSelectShader(ml::DrShdDataSelectType InType)
{
	return CategoryShaders[ml::DrShdDataCategory_Select][InType];
}

ml::DrShdDataShader& ml::DrShdDataManager::GetShadowShader(ml::DrShdDataShadowType InType)
{
	return CategoryShaders[ml::DrShdDataCategory_Shadow][InType];
}

ml::DrShdDataShader& ml::DrShdDataManager::GetPostShader(ml::DrShdDataPostType InType)
{
	return CategoryShaders[ml::DrShdDataCategory_Post][InType];
}

ml::DrShdDataShader& ml::DrShdDataManager::GetComputeShader(ml::DrShdDataComputeType InType)
{
	return CategoryShaders[ml::DrShdDataCategory_Compute][InType];
}

ml::DrShdDataStreamOutShader& ml::DrShdDataManager::GetStreamOutShader(ml::DrShdDataStreamOutType InType)
{
	return StreamOutShaders[InType];
}

ml::DrShdDataDepthPassShader& ml::DrShdDataManager::GetDepthPassShader(ml::DrShdDataDepthPassType InType)
{
	return DepthShaders[InType];
}

ml::DrShdDataShadowPassShader& ml::DrShdDataManager::GetShadowPassShader(ml::DrShdDataShadowPassType InType)
{
	return ShadowShaders[InType];
}

ml::DrShdDataMpfShader& ml::DrShdDataManager::GetMpfShader(ml::DrShdDataMpfType InType)
{
	return MpfShaders[InType];
}

ml::DrVertexFetch& ml::DrShdDataManager::GetVertexFetch(ml::DrShdDataFetchType InType)
{
	return VertexFetches[InType];
}

void ml::DrShdDataManager::BindScreenTriangle()
{
	ScreenTriangleVertexBuffer.BindVertexBuffer(0, 0);
}

void ml::DrShdDataManager::BindScreenTriangleTex()
{
	ScreenTriangleTexVertexBuffer.BindVertexBuffer(0, 0);
}

void ml::DrShdDataManager::BindScreenQuad()
{
	ScreenQuadVertexBuffer.BindVertexBuffer(0, 0);
}

void ml::DrShdDataManager::BindScreenQuadTex()
{
	ScreenQuadTexVertexBuffer.BindVertexBuffer(0, 0);
}

void ml::DrShdDataManager::BindBox()
{
	BoxVertexBuffer.BindVertexBuffer(0, 0);
}

void ml::DrShdDataManager::BindParticleMesh()
{
	ParticleMeshVertexBuffer.BindVertexBuffer(0, 0);
}

void ml::DrShdDataManager::BindRainMesh()
{
	RainMeshVertexBuffer.BindVertexBuffer(0, 0);
}

void ml::DrShdDataManager::DrawPoints(uint32 InPointCount)
{
	grlib::State::Draw(grlib::PrimitiveType_PointList, InPointCount);
}

void ml::DrShdDataManager::DrawPoints(uint32 InPointCount, uint32 InInstanceCount)
{
	grlib::State::DrawInstanced(grlib::PrimitiveType_PointList, InPointCount, InInstanceCount);
}

void ml::DrShdDataManager::DrawScreenTriangle()
{
	ScreenTriangleIndexBuffer.Draw();
}

void ml::DrShdDataManager::DrawScreenQuad()
{
	ScreenQuadIndexBuffer.Draw();
}

void ml::DrShdDataManager::DrawBox()
{
	BoxIndexBuffer.Draw();
}

void ml::DrShdDataManager::DrawParticleMesh(uint32 InInstanceCount)
{
	ParticleMeshIndexBuffer.DrawInstanced(InInstanceCount);
}

void ml::DrShdDataManager::DrawRainMesh()
{
	RainMeshIndexBuffer.Draw();
}

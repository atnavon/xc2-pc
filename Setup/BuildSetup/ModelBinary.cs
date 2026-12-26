using System.Runtime.InteropServices;

namespace BuildSetup
{
	[StructLayout(LayoutKind.Explicit, Size = 0x34)]
	struct ModelHeader
	{
		public const uint MXMD_MAGIC = 0x4D584D44;
		public const uint VERSION = 10112;

		[FieldOffset(0x0)] public uint Magic;
		[FieldOffset(0x4)] public uint Version;
		[FieldOffset(0xC)] public int MaterialsOffset;
		[FieldOffset(0x18)] public int ShadersOffset;
		[FieldOffset(0x24)] public int StreamingOffset;
	}

	[Flags]
	enum ModelStreamingFlag : uint
	{
		HasGeometry = 0x1,
		HasShaders = 0x2,
		HasLowTextures = 0x4,
		HasTextures = 0x8,
	}

	[StructLayout(LayoutKind.Explicit, Size = 0x40)]
	struct ModelStreamingHeader
	{
		public const uint VERSION = 4097;

		[FieldOffset(0x0)] public uint Version;
		[FieldOffset(0x4)] public ModelStreamingFlag Flags;
		[FieldOffset(0x8)] public short ResourceCount;
		[FieldOffset(0xC)] public int ResourcesOffset;
		[FieldOffset(0x10)] public int BlockCount;
		[FieldOffset(0x14)] public int BlocksOffset;
		[FieldOffset(0x1C)] public int ShaderResourceIndex;
		[FieldOffset(0x24)] public int MiscBlockIndex;
	}

	[StructLayout(LayoutKind.Explicit, Size = 0x14)]
	struct ModelStreamingResource
	{
		[FieldOffset(0x0)] public int DataOffset;
		[FieldOffset(0x4)] public int DataSize;
	}

	[StructLayout(LayoutKind.Explicit, Size = 0xC)]
	struct ModelStreamingBlock
	{
		[FieldOffset(0x0)] public int CompressedDataSize;
		[FieldOffset(0x4)] public int DataSize;
		[FieldOffset(0x8)] public int DataOffset;
	}

	[StructLayout(LayoutKind.Explicit, Size = 0x68)]
	struct MaterialListHeader
	{
		[FieldOffset(0x28)] public int TechniquesOffset;
		[FieldOffset(0x2C)] public int TechniqueCount;
	}

	[StructLayout(LayoutKind.Explicit, Size = 0x44)]
	struct MaterialTechnique
	{
		[FieldOffset(0x18)] public int TexturesOffset;
		[FieldOffset(0x1C)] public int TextureCount;
	}

	enum MaterialTechniqueTextureType : ushort
	{
		Stencil = 44,
	}

	[StructLayout(LayoutKind.Explicit, Size = 0xF4)]
	struct MapHeader
	{
		public const uint MSMD_MAGIC = 0x4D534D44;
		public const uint VERSION = 10112;

		[FieldOffset(0x0)] public uint Magic;
		[FieldOffset(0x4)] public uint Version;
		[FieldOffset(0x18)] public int BaseResourceCount;
		[FieldOffset(0x1C)] public int BaseResourcesOffset;
		[FieldOffset(0x20)] public int InstanceResourceCount;
		[FieldOffset(0x24)] public int InstanceResourcesOffset;
		[FieldOffset(0x30)] public int EnvironmentResourceCount;
		[FieldOffset(0x34)] public int EnvironmentResourcesOffset;
		[FieldOffset(0x3C)] public int StreamingFileNameOffset;
		[FieldOffset(0x60)] public int StringsOffset;
		[FieldOffset(0x7C)] public int InstanceModelsOffset;
		[FieldOffset(0xB8)] public int LowResourceCount;
		[FieldOffset(0xBC)] public int LowResourcesOffset;
	}

	[StructLayout(LayoutKind.Explicit, Size = 0x4C)]
	struct MapBaseResource
	{
		[FieldOffset(0x34)] public int DataOffset;
	}

	[StructLayout(LayoutKind.Explicit, Size = 0x40)]
	struct MapInstanceResource
	{
		[FieldOffset(0x34)] public int DataOffset;
	}

	[StructLayout(LayoutKind.Explicit, Size = 0x3C)]
	struct MapEnvironmentResource
	{
		[FieldOffset(0x34)] public int DataOffset;
	}

	[StructLayout(LayoutKind.Explicit, Size = 0x48)]
	struct MapLowResource
	{
		[FieldOffset(0x28)] public int DataOffset;
	}

	[StructLayout(LayoutKind.Explicit, Size = 0x3C)]
	struct MapBaseHeader
	{
		[FieldOffset(0x10)] public int MaterialsOffset;
		[FieldOffset(0x2C)] public int ShadersOffset;
	}

	[StructLayout(LayoutKind.Explicit, Size = 0x58)]
	struct MapInstanceHeader
	{
		[FieldOffset(0x10)] public int MaterialsOffset;
		[FieldOffset(0x44)] public int ShadersOffset;
	}

	[StructLayout(LayoutKind.Explicit, Size = 0x1C)]
	struct MapEnvironmentHeader
	{
		[FieldOffset(0x4)] public int MaterialsOffset;
		[FieldOffset(0x18)] public int ShadersOffset;
	}

	[StructLayout(LayoutKind.Explicit, Size = 0x30)]
	struct MapLowHeader
	{
		[FieldOffset(0xC)] public int MaterialsOffset;
		[FieldOffset(0x20)] public int ShadersOffset;
	}

	[StructLayout(LayoutKind.Explicit, Size = 0x14)]
	struct MapInstanceModelsHeader
	{
		[FieldOffset(0x0)] public int GroupsOffset;
		[FieldOffset(0x4)] public int GroupCount;
	}

	[StructLayout(LayoutKind.Explicit, Size = 0x1C)]
	struct MapInstanceModelGroup
	{
		[FieldOffset(0x0)] public int ModelOffset;
		[FieldOffset(0x4)] public int StreamingFileNameOffset;
	}
}

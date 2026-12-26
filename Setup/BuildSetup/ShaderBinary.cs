using System.Runtime.InteropServices;

namespace BuildSetup
{
	[StructLayout(LayoutKind.Explicit, Size = 0x48)]
	struct ShaderListHeader
	{
		public const uint SPCH_MAGIC = 0x53504348;
		public const uint VERSION = 1010;

		[FieldOffset(0x0)] public uint Magic;
		[FieldOffset(0x4)] public uint Version;
		[FieldOffset(0x8)] public int ShaderTableOffset;
		[FieldOffset(0xC)] public int ShaderCount;
		[FieldOffset(0x10)] public int CategoriesOffset;
		[FieldOffset(0x14)] public int CategoryCount;
		[FieldOffset(0x18)] public int ShaderSectionOffset;
		[FieldOffset(0x1C)] public int ShaderSectionSize;
		[FieldOffset(0x20)] public int ProgramSectionOffset;
		[FieldOffset(0x24)] public int ProgramSectionSize;
		[FieldOffset(0x28)] public int ControlSectionOffset;
		[FieldOffset(0x2C)] public int ControlSectionSize;
		[FieldOffset(0x30)] public int NameTableOffset;
		[FieldOffset(0x34)] public uint Tag;
	}

	[StructLayout(LayoutKind.Explicit, Size = 0xC)]
	public struct ShaderCategory
	{
		[FieldOffset(0x0)] public int ShaderCount;
		[FieldOffset(0x4)] public int FirstShaderIndex;
		[FieldOffset(0x8)] public uint UNK_8;
	}

	[StructLayout(LayoutKind.Explicit, Size = 0x8)]
	struct ShaderTableItem
	{
		[FieldOffset(0x0)] public int ShaderOffset;
		[FieldOffset(0x4)] public ushort FetchType;
		[FieldOffset(0x6)] public ushort FetchMode;
	}

	[StructLayout(LayoutKind.Explicit, Size = 0x48)]
	struct ShaderHeader
	{
		public const uint TCLS_MAGIC = 0x54434C53;
		public const uint VERSION = 0x1003;

		[FieldOffset(0x0)] public uint Magic;
		[FieldOffset(0x4)] public uint Version;
		[FieldOffset(0x8)] public int DeclarationCount;
		[FieldOffset(0xC)] public int DeclarationsOffset;
		[FieldOffset(0x10)] public int PermutationCount;
		[FieldOffset(0x14)] public int PermutationTableOffset;
		[FieldOffset(0x18)] public int ShaderMode;
		[FieldOffset(0x1C)] public int DataTableOffset;
		[FieldOffset(0x20)] public int PermutationSectionOffset;
		[FieldOffset(0x24)] public int PermutationSectionSize;
		[FieldOffset(0x28)] public int ControlSectionOffset;
		[FieldOffset(0x2C)] public int ControlSectionSize;
		[FieldOffset(0x30)] public int ProgramSectionOffset;
		[FieldOffset(0x34)] public int ProgramSectionSize;
	}

	[StructLayout(LayoutKind.Explicit, Size = 0xC)]
	struct ShaderDeclarationItem
	{
		[FieldOffset(0x0)] public int MaxValue;
		[FieldOffset(0x4)] public int IndexMultiplier;
		[FieldOffset(0x8)] public int NameOffset;
	}

	[StructLayout(LayoutKind.Explicit, Size = 0x8)]
	struct ShaderPermutationTableItem
	{
		[FieldOffset(0x0)] public int PermutationOffset;
		[FieldOffset(0x4)] public int PermutationSize;
	}

	[StructLayout(LayoutKind.Explicit, Size = 0x8)]
	struct ShaderDataTableItem
	{
		[FieldOffset(0x0)] public int ProgramDataOffset;
		[FieldOffset(0x4)] public int ControlDataOffset;
	}

	[StructLayout(LayoutKind.Explicit, Size = 0x78)]
	struct ShaderPermutationHeader
	{
		[FieldOffset(0x0)] public int ControlSectionOffset;
		[FieldOffset(0x4)] public int ProgramSectionOffset;

		[FieldOffset(0x18)] public int ProgramsOffset;
		[FieldOffset(0x1C)] public int ProgramCount;
		[FieldOffset(0x20)] public short UniformBlockCount;
		[FieldOffset(0x22)] public short UniformBlockSlotCount;
		[FieldOffset(0x24)] public int UniformBlocksOffset;
		[FieldOffset(0x28)] public int UniformBlockSlotsOffset;
		[FieldOffset(0x2C)] public short StorageBufferCount;
		[FieldOffset(0x2E)] public short StorageBufferSlotCount;
		[FieldOffset(0x30)] public int StorageBuffersOffset;
		[FieldOffset(0x34)] public int StorageBufferSlotsOffset;
		[FieldOffset(0x38)] public short TextureCount;
		[FieldOffset(0x3A)] public short TextureSlotCount;
		[FieldOffset(0x3C)] public int TexturesOffset;
		[FieldOffset(0x40)] public int TextureSlotsOffset;
		[FieldOffset(0x44)] public short ImageCount;
		[FieldOffset(0x46)] public short ImageSlotCount;
		[FieldOffset(0x48)] public int ImagesOffset;
		[FieldOffset(0x4C)] public int ImageSlotsOffset;
		[FieldOffset(0x50)] public int InputCount;
		[FieldOffset(0x54)] public int InputsOffset;
		[FieldOffset(0x58)] public int ValueCount;
		[FieldOffset(0x5C)] public int ValuesOffset;
		[FieldOffset(0x60)] public uint BinaryData1;
		[FieldOffset(0x64)] public uint BinaryData2;
		[FieldOffset(0x68)] public int ProgramDataSize;
		[FieldOffset(0x6C)] public int ControlDataSize;
		[FieldOffset(0x70)] public uint BinaryMagic;
		[FieldOffset(0x74)] public uint BinaryVersion;
	}

	public enum ShaderProgramType : uint
	{
		Vertex,
		Fragment,
		Geometry,
		TessControl,
		TessEvaluation,
		Compute,
		Count,
	}

	[StructLayout(LayoutKind.Explicit, Size = 0x14)]
	struct ShaderProgramItem
	{
		[FieldOffset(0x0)] public ShaderProgramType Type;
		[FieldOffset(0x4)] public int ProgramDataOffset;
		[FieldOffset(0x8)] public int ProgramDataSize;
		[FieldOffset(0xC)] public int ControlDataOffset;
		[FieldOffset(0x10)] public int ControlDataSize;
	}

	[StructLayout(LayoutKind.Explicit, Size = 0x10)]
	struct ShaderBufferItem
	{
		[FieldOffset(0x0)] public int NameOffset;
		[FieldOffset(0x4)] public short ValueCount;
		[FieldOffset(0x6)] public ushort FirstValueIndex;
		[FieldOffset(0x8)] public int BindingsOffset;
		[FieldOffset(0xC)] public byte Location;
		[FieldOffset(0xD)] public sbyte BindingCount;
		[FieldOffset(0xE)] public ushort Size;
	}

	[StructLayout(LayoutKind.Explicit, Size = 0xC)]
	struct ShaderImageItem
	{
		[FieldOffset(0x0)] public int NameOffset;
		[FieldOffset(0x4)] public int BindingsOffset;
		[FieldOffset(0x8)] public byte Location;
		[FieldOffset(0x9)] public sbyte BindingCount;
	}

	[StructLayout(LayoutKind.Explicit, Size = 0x8)]
	struct ShaderInputItem
	{
		[FieldOffset(0x0)] public int NameOffset;
		[FieldOffset(0x4)] public uint Location;
	}

	[StructLayout(LayoutKind.Explicit, Size = 0x8)]
	struct ShaderValueItem
	{
		[FieldOffset(0x0)] public int NameOffset;
		[FieldOffset(0x4)] public uint Offset;
	}

	[StructLayout(LayoutKind.Explicit, Size = 0x2)]
	public struct ShaderBinding
	{
		[FieldOffset(0x0)] public byte Stage;
		[FieldOffset(0x1)] public byte Register;
	}
}

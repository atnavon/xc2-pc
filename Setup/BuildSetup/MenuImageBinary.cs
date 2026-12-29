using System.Runtime.InteropServices;

namespace BuildSetup
{
	[StructLayout(LayoutKind.Explicit, Size = 0x3C)]
	struct MenuImageHeader
	{
		public const uint LAHD_MAGIC = 0x4448414C;
		public const uint VERSION = 10001;

		[FieldOffset(0x0)] public uint Magic;
		[FieldOffset(0x4)] public uint Version;
		[FieldOffset(0x24)] public int TextureSectionOffset;
	}

	[StructLayout(LayoutKind.Explicit, Size = 0x8)]
	struct MenuTextureSection
	{
		[FieldOffset(0x0)] public int TexturesOffset;
		[FieldOffset(0x4)] public int TextureCount;
	}

	[StructLayout(LayoutKind.Explicit, Size = 0xC)]
	struct MenuTextureItem
	{
		[FieldOffset(0x4)] public int DataOffset;
		[FieldOffset(0x8)] public int DataSize;
	}

	[StructLayout(LayoutKind.Explicit, Size = 0x28)]
	struct TextureFooter
	{
		public const uint LBIM_MAGIC = 0x4D49424C;
		public const uint FORMAT_BC3 = 0x44;

		[FieldOffset(0x8)] public int Width;
		[FieldOffset(0xC)] public int Height;
		[FieldOffset(0x18)] public uint Format;
		[FieldOffset(0x24)] public uint Magic;
	}
}

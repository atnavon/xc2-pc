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
		[FieldOffset(0xC)] public int InfoOffset;
		[FieldOffset(0x14)] public int DrawOffset;
		[FieldOffset(0x24)] public int TextureSectionOffset;
		[FieldOffset(0x2C)] public int IconsOffset;
	}

	[StructLayout(LayoutKind.Explicit, Size = 0x20)]
	struct MenuImageInfo
	{
		[FieldOffset(0x4)] public int PixelWidth;
		[FieldOffset(0xC)] public int PixelHeight;
	}

	[StructLayout(LayoutKind.Explicit, Size = 0x18)]
	struct MenuImageDraw
	{
		[FieldOffset(0x0)] public int MeshesOffset;
		[FieldOffset(0x4)] public int MeshCount;
	}

	enum MenuImageMeshType : byte
	{
		Window = 1,
		WindowHorizontal = 2,
		WindowVertical = 3,
		WindowFrame = 8,
		WindowFrameStretch = 9,
		WindowHorizontalStretch = 10,
		WindowVerticalStretch = 11,
	}

	[StructLayout(LayoutKind.Explicit, Size = 0x1C)]
	struct MenuImageMesh
	{
		public const int WINDOW_PART_SIZE = 4;

		[FieldOffset(0x3)] public MenuImageMeshType Type;
		[FieldOffset(0x4)] public int WindowPartsOffset;

		public static int GetWindowPartCount(MenuImageMeshType type)
		{
			return type switch
			{
				MenuImageMeshType.Window => 2,
				MenuImageMeshType.WindowHorizontal or MenuImageMeshType.WindowVertical or MenuImageMeshType.WindowHorizontalStretch or MenuImageMeshType.WindowVerticalStretch => 3,
				MenuImageMeshType.WindowFrame or MenuImageMeshType.WindowFrameStretch => 9,
				_ => throw new InvalidDataException($"{type} is not a window"),
			};
		}
	}

	[StructLayout(LayoutKind.Explicit, Size = 0x1C)]
	struct MenuImageIcons
	{
		[FieldOffset(0x0)] public int IconCount;
		[FieldOffset(0x18)] public int IconsOffset;
	}

	[StructLayout(LayoutKind.Explicit, Size = 0x1C)]
	struct MenuImageIcon
	{
		[FieldOffset(0x18)] public ushort PixelWidth;
		[FieldOffset(0x1A)] public ushort PixelHeight;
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

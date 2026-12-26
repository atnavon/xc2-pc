using System.Runtime.InteropServices;

namespace BuildSetup
{
	[StructLayout(LayoutKind.Explicit, Size = 0x10)]
	struct FontStyleSetHeader
	{
		public const uint LAST_MAGIC = 0x5453414C;

		[FieldOffset(0x0)] public uint Magic;
		[FieldOffset(0x4)] public uint Version;
		[FieldOffset(0x8)] public int StylesOffset;
		[FieldOffset(0xC)] public int StyleCount;
	}

	[StructLayout(LayoutKind.Explicit, Size = 0x28)]
	struct FontStyleItem
	{
		[FieldOffset(0x4)] public int NameOffset;
		[FieldOffset(0x8)] public int FontNameOffset;
		[FieldOffset(0xC)] public float ScaleX;
		[FieldOffset(0x10)] public float ScaleY;
	}
}

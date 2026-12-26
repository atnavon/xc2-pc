using System.Runtime.InteropServices;

namespace BuildSetup
{
	[StructLayout(LayoutKind.Explicit, Size = 0x28)]
	struct ArchiveHeader
	{
		public const uint ARH_MAGIC = 0x31687261;
		public const uint SCRAMBLE_KEY = 0xF3F35353;

		[FieldOffset(0x0)] public uint Magic;
		[FieldOffset(0x4)] public int StringTableSize;
		[FieldOffset(0x8)] public int NodeCount;
		[FieldOffset(0xC)] public int StringSectionOffset;
		[FieldOffset(0x10)] public int StringSectionSize;
		[FieldOffset(0x14)] public int NodeSectionOffset;
		[FieldOffset(0x18)] public int NodeSectionSize;
		[FieldOffset(0x1C)] public int FilesOffset;
		[FieldOffset(0x20)] public int FileCount;
		[FieldOffset(0x24)] public uint ScrambleKey;
	}

	[StructLayout(LayoutKind.Explicit, Size = 0x8)]
	struct ArchiveNode
	{
		[FieldOffset(0x0)] public int NextIndex;
		[FieldOffset(0x4)] public int PrevIndex;
	}

	[Flags]
	enum ArchiveFileFlag : uint
	{
		None = 0x0,
		Disabled = 0x1,
		Compressed = 0x2,
	}

	[StructLayout(LayoutKind.Explicit, Size = 0x18)]
	struct ArchiveFileEntry
	{
		[FieldOffset(0x0)] public long Offset;
		[FieldOffset(0x8)] public int Size;
		[FieldOffset(0xC)] public int UncompressedSize;
		[FieldOffset(0x10)] public ArchiveFileFlag Flags;
		[FieldOffset(0x14)] public int Index;
	}
}

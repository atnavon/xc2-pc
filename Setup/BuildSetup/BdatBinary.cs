using System.Runtime.InteropServices;

namespace BuildSetup
{
	[Flags]
	internal enum BdatSheetFlags : ushort
	{
		Scrambled = 0x2,
	}

	internal enum BdatMemberType : byte
	{
		Value = 1,
		Array = 2,
		Flag = 3,
	}

	internal enum BdatValueType : byte
	{
		UInt8 = 1,
		UInt16 = 2,
		UInt32 = 3,
		Int8 = 4,
		Int16 = 5,
		Int32 = 6,
		String = 7,
		Float = 8,
	}

	[StructLayout(LayoutKind.Explicit, Size = 0x24)]
	internal struct BdatSheetHeader
	{
		public const uint BDAT_MAGIC = 0x54414442;

		[FieldOffset(0x0)] public uint Magic;
		[FieldOffset(0x4)] public BdatSheetFlags Flags;
		[FieldOffset(0x6)] public ushort NamesOffset;
		[FieldOffset(0x8)] public ushort RowSize;
		[FieldOffset(0xA)] public ushort HashTableOffset;
		[FieldOffset(0xC)] public ushort HashTableSize;
		[FieldOffset(0xE)] public ushort RowsOffset;
		[FieldOffset(0x10)] public ushort RowCount;
		[FieldOffset(0x12)] public ushort FirstRowId;
		[FieldOffset(0x14)] public ushort Unknown;
		[FieldOffset(0x16)] public ushort ScrambleKey;
		[FieldOffset(0x18)] public int StringsOffset;
		[FieldOffset(0x1C)] public int StringsSize;
		[FieldOffset(0x20)] public ushort MembersOffset;
		[FieldOffset(0x22)] public ushort MemberCount;
	}

	[StructLayout(LayoutKind.Explicit, Size = 0x6)]
	internal struct BdatMemberHeader
	{
		[FieldOffset(0x0)] public ushort InfoOffset;
		[FieldOffset(0x2)] public ushort NextMemberOffset;
		[FieldOffset(0x4)] public ushort NameOffset;
	}

	[StructLayout(LayoutKind.Explicit, Size = 0x8)]
	internal struct BdatMemberInfo
	{
		[FieldOffset(0x0)] public BdatMemberType Type;
		[FieldOffset(0x1)] public BdatValueType ValueType;
		[FieldOffset(0x1)] public byte FlagShift;
		[FieldOffset(0x2)] public ushort ValueOffset;
		[FieldOffset(0x2)] public uint FlagMask;
		[FieldOffset(0x4)] public ushort ValueCount;
		[FieldOffset(0x6)] public ushort FlagMemberOffset;
	}
}

using System.Runtime.InteropServices;

namespace BuildSetup
{
	[StructLayout(LayoutKind.Explicit, Size = 0x80)]
	struct SadfHeader
	{
		public const uint SADF_MAGIC = 0x66646173;
		public const uint HEAD_MAGIC = 0x64616568;
		public const uint ADPCM_FORMAT = 0x6D637064;
		public const uint OPUS_FORMAT = 0x7375706F;
		public const byte LOOP_FLAG = 0x2;

		[FieldOffset(0x0)] public uint Magic = SADF_MAGIC;
		[FieldOffset(0x4)] public int Size;
		[FieldOffset(0x8)] public uint DataFormat;
		[FieldOffset(0xC)] public int Version = 1;
		[FieldOffset(0x10)] public uint HeaderMagic = HEAD_MAGIC;
		[FieldOffset(0x14)] public int HeaderSize = 0x80;
		[FieldOffset(0x18)] public byte ChannelCount;
		[FieldOffset(0x19)] public byte Flags;
		[FieldOffset(0x1C)] public int DataOffset;
		[FieldOffset(0x20)] public int DataSize;
		[FieldOffset(0x24)] public int SampleRate;
		[FieldOffset(0x28)] public int SampleCount;
		[FieldOffset(0x2C)] public int LoopStartSample;
		[FieldOffset(0x30)] public int LoopEndSample;
		[FieldOffset(0x34)] public int EncodedDataSize;
		[FieldOffset(0x44)] public int BlockSize;
		[FieldOffset(0x4C)] public int LoopEndBlock;
		[FieldOffset(0x50)] public int BlockCount;
		[FieldOffset(0x54)] public int FrameTableOffset;
		[FieldOffset(0x58)] public int FrameTableSize;
		[FieldOffset(0x64)] public int SecondChannelOffset;

		public SadfHeader()
		{
		}
	}
	[StructLayout(LayoutKind.Explicit, Size = 0x40)]
	struct AdpcmHeader
	{
		[FieldOffset(0x8)] public int SampleCount;
		[FieldOffset(0xC)] public int SampleRate;
		[FieldOffset(0x10)] public byte IsLoop;
		[FieldOffset(0x14)] public int LoopStartSample;
		[FieldOffset(0x18)] public int LoopEndSample;
	}
}

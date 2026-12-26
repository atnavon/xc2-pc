using System.Runtime.InteropServices;

namespace BuildSetup
{
	[StructLayout(LayoutKind.Explicit, Size = 0x20)]
	struct BcHeader
	{
		public const uint BC_MAGIC = 0x4342;

		[FieldOffset(0x0)] public uint Magic;
		[FieldOffset(0x4)] public uint Version;
		[FieldOffset(0x8)] public int FileSize;
		[FieldOffset(0xC)] public int PointersCount;
		[FieldOffset(0x10)] public long DataOffset;
		[FieldOffset(0x18)] public long PointersOffset;
	}

	[StructLayout(LayoutKind.Explicit, Size = 0x10)]
	struct BcArray
	{
		[FieldOffset(0x0)] public long Offset;
		[FieldOffset(0x8)] public int Count;
		[FieldOffset(0xC)] public int Capacity;
	}

	[StructLayout(LayoutKind.Explicit, Size = 0x10)]
	struct AnimResourceHeader
	{
		public const uint ANIM_MAGIC = 0x4D494E41;

		[FieldOffset(0x0)] public uint Version;
		[FieldOffset(0x4)] public uint Magic;
		[FieldOffset(0x8)] public long BindingOffset;
	}

	enum AnimationType : sbyte
	{
		Raw = 0,
		Cubic = 1,
		Empty = 2,
	}

	public enum AnimationSpaceMode : byte
	{
		Local,
		Model,
	}

	[StructLayout(LayoutKind.Explicit, Size = 0x58)]
	struct AnimationHeader
	{
		[FieldOffset(0x18)] public long NameOffset;
		[FieldOffset(0x20)] public AnimationType Type;
		[FieldOffset(0x21)] public AnimationSpaceMode SpaceMode;
		[FieldOffset(0x22)] public byte PlayMode;
		[FieldOffset(0x23)] public byte BlendMode;
		[FieldOffset(0x24)] public float FPS;
		[FieldOffset(0x28)] public float InvFPS;
		[FieldOffset(0x2C)] public int FrameCount;
		[FieldOffset(0x30)] public BcArray Notifies;
		[FieldOffset(0x40)] public long LocomotionOffset;
		[FieldOffset(0x48)] public BcArray Tracks;
	}
}

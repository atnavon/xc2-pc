using System.Numerics;
using System.Runtime.InteropServices;

namespace BuildSetup
{
	enum CameraBlendType : uint
	{
		None,
		Blend,
	}

	[StructLayout(LayoutKind.Explicit, Size = 0x10)]
	struct CameraArchiveHeader
	{
		[FieldOffset(0x0)] public uint Magic;
		[FieldOffset(0x4)] public int CameraCount;
		[FieldOffset(0x8)] public int ParamsOffset;
		[FieldOffset(0xC)] public int NamesOffset;
	}

	[StructLayout(LayoutKind.Explicit, Size = 0x8)]
	struct CameraArchiveItem
	{
		[FieldOffset(0x0)] public int ParamsOffset;
		[FieldOffset(0x4)] public int NameOffset;
	}

	[StructLayout(LayoutKind.Explicit, Size = 0x10)]
	struct CameraHeader
	{
		public const uint MAGIC = 0x504347;

		[FieldOffset(0x0)] public uint Magic;
		[FieldOffset(0x4)] public int KeyFrameCount;
		[FieldOffset(0x8)] public int Size;
	}

	[StructLayout(LayoutKind.Explicit, Size = 0x2C)]
	struct CameraKeyFrame
	{
		[FieldOffset(0x0)] public Vector3 Position;
		[FieldOffset(0xC)] public Vector3 Rotation;
		[FieldOffset(0x18)] public float Fov;
		[FieldOffset(0x1C)] public CameraBlendType BlendType;
		[FieldOffset(0x20)] public uint AxisRotate;
		[FieldOffset(0x24)] public uint SpeedType;
		[FieldOffset(0x28)] public float Time;
	}
}

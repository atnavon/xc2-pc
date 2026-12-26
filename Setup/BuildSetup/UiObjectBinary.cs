using System.Runtime.InteropServices;

namespace BuildSetup
{
	[StructLayout(LayoutKind.Explicit, Size = 0x18)]
	struct UiObjectFileHeader
	{
		public const uint UIB_MAGIC = 0x20424955;
		public const uint VERSION = 2;

		[FieldOffset(0x0)] public uint Magic;
		[FieldOffset(0x4)] public uint Version;
		[FieldOffset(0x8)] public int ObjectCount;
		[FieldOffset(0xC)] public int ObjectsOffset;
		[FieldOffset(0x10)] public int StringCount;
		[FieldOffset(0x14)] public int StringsOffset;
	}

	public enum UiParameterType : ushort
	{
		Type,
		Resource,
		Name,
		Parent,
		AttachLayout,
		TextId,
		TextAlignH,
		TextAlignV,
		TextProperty,
		Priority,
		DefUndisp,
		OffsX,
		OffsY,
		InputType,
		InputId,
		Rot,
		Alpha,
		ColNameMul,
		ColNameAdd,
		ScreenW,
		ScreenH,
		BorderWeight,
		Slope,
		InputDisable,
		ScreenOnMem,
		ImgStreamList,
		ImgIndex,
		ImgCapture,
		ImgCaptureW,
		ImgCaptureH,
		PolyYNum,
		ScaleX,
		ScaleY,
		ImgHFlip,
		ImgVFlip,
		Localize,
		TextFacePtn,
		PolyShapeType,
		PolyFaceVNum,
		PolyRingDiv,
		PolyRingW,
		BlendType,
		PolyParticleFile,
		SaveDefCol,
		ColLinkName,
		IgnoreSizing,
		MaskLinkName,
		ImgMask,
		Dlc,
	}

	[Flags]
	enum UiParameterFlag : ushort
	{
		None = 0x0,
		String = 0x1,
		Float = 0x2,
	}

	[StructLayout(LayoutKind.Explicit, Size = 0x8)]
	struct UiParameterItem
	{
		[FieldOffset(0x0)] public UiParameterType Type;
		[FieldOffset(0x2)] public UiParameterFlag Flags;
		[FieldOffset(0x4)] public int Value;
	}
}

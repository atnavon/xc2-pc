using System;
using System.Buffers.Binary;

namespace ShaderTranslator.Translation
{
    class NvnProgram
    {
        private const int ShaderDataStartOffset = 0x6F4;
        private const int ConstantDataSizeOffset = 0x6FC;
        private const int ConstantDataStartOffset = 0x700;
        private const int ConstantDataEndOffset = 0x704;
        private const int CodeStartOffset = 0x708;
        private const int ScratchSizeOffset = 0x710;
        private const int StageOffset = 0x714;
        private const int EarlyFragmentTestsOffset = 0x718;
        private const int ComputeLocalSizeXOffset = 0x748;
        private const int ComputeLocalSizeYOffset = 0x74C;
        private const int ComputeLocalSizeZOffset = 0x750;
        private const int ComputeSharedMemorySizeOffset = 0x754;

        private const int XfbControlStart = 0x0DC;
        private const int XfbVaryingsOffset = 0x0DC;
        private const int XfbComponentCountsOffset = 0x4DC;
        private const int XfbStrideOffset = 0x6DC;
        private const int XfbVaryingCountOffset = 0x6E8;
        private const int XfbEnableOffset = 0x6EC;
        private const int XfbControlEnd = 0x6F0;
        private const int XfbMaxVaryings = 128;
        private const int XfbUserAttributeBase = 0x20;

        private const int AmpereConstantDataSizeOffset = 0x3C;
        private const int AmpereConstantDataStartOffset = 0x40;
        private const int AmpereConstantDataEndOffset = 0x44;
        private const int AmpereEarlyFragmentTestsOffset = 0x5B;

        private const int ThreadsPerWarp = 32;

        public byte[] Code { get; }

        public ShaderStage Stage { get; }

        public int CodeStart { get; }

        public int LocalMemorySize { get; }

        public bool EarlyFragmentTests { get; }

        public int ComputeLocalSizeX { get; }
        public int ComputeLocalSizeY { get; }
        public int ComputeLocalSizeZ { get; }
        public int ComputeSharedMemorySize { get; }

        public int[] ImmediateConstants { get; }

        public TransformFeedbackLayout TransformFeedback { get; }

        public NvnProgram(byte[] code, byte[] control)
        {
            if (ReadInt32(control, ShaderDataStartOffset) != 0)
            {
                throw new NotSupportedException("Programs with separate shader data aren't supported.");
            }

            Code = code;
            Stage = ReadInt32(control, StageOffset) switch
            {
                0 => ShaderStage.Vertex,
                1 => ShaderStage.Fragment,
                2 => ShaderStage.Geometry,
                5 => ShaderStage.Compute,
                int stage => throw new NotSupportedException($"NVN stage {stage} isn't supported."),
            };
            CodeStart = ReadInt32(control, CodeStartOffset);
            LocalMemorySize = ReadInt32(control, ScratchSizeOffset) / ThreadsPerWarp;
            EarlyFragmentTests = control[EarlyFragmentTestsOffset] != 0;

            if (Stage == ShaderStage.Compute)
            {
                ComputeLocalSizeX = ReadInt32(control, ComputeLocalSizeXOffset);
                ComputeLocalSizeY = ReadInt32(control, ComputeLocalSizeYOffset);
                ComputeLocalSizeZ = ReadInt32(control, ComputeLocalSizeZOffset);
                ComputeSharedMemorySize = ReadInt32(control, ComputeSharedMemorySizeOffset);
            }

            ImmediateConstants = ReadImmediateConstants(
                code,
                ReadInt32(control, ConstantDataStartOffset),
                ReadInt32(control, ConstantDataEndOffset),
                ReadInt32(control, ConstantDataSizeOffset));
            TransformFeedback = ReadTransformFeedbackLayout(control);
        }

        public ulong ReadInstruction(ulong offset)
        {
            return BinaryPrimitives.ReadUInt64LittleEndian(Code.AsSpan(checked((int)offset)));
        }

        public static int[] ReadAmpereImmediateConstants(byte[] code, byte[] control)
        {
            return ReadImmediateConstants(
                code,
                ReadInt32(control, AmpereConstantDataStartOffset),
                ReadInt32(control, AmpereConstantDataEndOffset),
                ReadInt32(control, AmpereConstantDataSizeOffset));
        }

        public static bool ReadAmpereEarlyFragmentTests(byte[] control)
        {
            return control[AmpereEarlyFragmentTestsOffset] != 0;
        }

        private static int ReadInt32(ReadOnlySpan<byte> data, int offset)
        {
            return BinaryPrimitives.ReadInt32LittleEndian(data[offset..]);
        }

        private static int[] ReadImmediateConstants(byte[] code, int start, int end, int size)
        {
            if (size < 0 || size > end - start || code.AsSpan(start + size, end - (start + size)).IndexOfAnyExcept((byte)0) >= 0)
            {
                throw new NotSupportedException($"Embedded constants at 0x{start:X}-0x{end:X} aren't zero past their size 0x{size:X}.");
            }

            int[] constants = new int[Math.Max(4, (size + 15) / 16 * 4)];

            for (int i = 0; (i + 1) * sizeof(int) <= size; i++)
            {
                constants[i] = ReadInt32(code, start + i * sizeof(int));
            }

            return constants;
        }

        private static TransformFeedbackLayout ReadTransformFeedbackLayout(byte[] control)
        {
            byte[] xfbControl = control.AsSpan(XfbControlStart, XfbControlEnd - XfbControlStart).ToArray();

            if (xfbControl.AsSpan().IndexOfAnyExcept((byte)0) < 0)
            {
                return null;
            }

            Span<byte> Field(int offset, int size) => xfbControl.AsSpan(offset - XfbControlStart, size);

            int count = ReadInt32(Field(XfbVaryingCountOffset, sizeof(int)), 0);
            int stride = ReadInt32(Field(XfbStrideOffset, sizeof(int)), 0);

            if (count < 1 || count > XfbMaxVaryings || !Field(XfbEnableOffset, 2).SequenceEqual(new byte[] { 1, 1 }))
            {
                throw new NotSupportedException($"Unknown transform feedback control data (count {count}).");
            }

            var varyings = new TransformFeedbackVarying[count];

            for (int i = 0; i < count; i++)
            {
                varyings[i] = new TransformFeedbackVarying(Field(XfbVaryingsOffset, count)[i] - XfbUserAttributeBase, Field(XfbComponentCountsOffset, count)[i]);
            }

            Field(XfbVaryingsOffset, count).Clear();
            Field(XfbComponentCountsOffset, count).Clear();
            Field(XfbStrideOffset, sizeof(int)).Clear();
            Field(XfbVaryingCountOffset, sizeof(int)).Clear();
            Field(XfbEnableOffset, 2).Clear();

            int unknown = xfbControl.AsSpan().IndexOfAnyExcept((byte)0);

            if (unknown >= 0)
            {
                throw new NotSupportedException($"Unknown transform feedback control data at 0x{XfbControlStart + unknown:X} (another buffer?).");
            }

            return new TransformFeedbackLayout(stride, varyings);
        }
    }
}

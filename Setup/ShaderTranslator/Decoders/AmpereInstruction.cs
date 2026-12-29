using System;
using System.Buffers.Binary;

namespace ShaderTranslator.Decoders
{
    readonly struct AmpereInstruction
    {
        public const int Size = 16;

        private const int FormBit = 9;

        private readonly UInt128 _bits;

        public ulong Address { get; }

        public int Opcode => GetField(0, 12);
        public int AluOpcode => GetField(0, FormBit);
        public int AluForm => GetField(FormBit, 3);
        public int Pred => GetField(12, 3);
        public bool PredInv => GetBit(15);
        public int Dest => GetField(16, 8);
        public int SrcA => GetField(24, 8);
        public int SrcB => GetField(32, 8);
        public int SrcC => GetField(64, 8);
        public int Imm32 => (int)(uint)(_bits >> 32);

        public AmpereInstruction(ReadOnlySpan<byte> code, ulong address)
        {
            _bits = BinaryPrimitives.ReadUInt128LittleEndian(code);
            Address = address;
        }

        public int GetField(int start, int length)
        {
            return (int)(uint)((_bits >> start) & ((UInt128.One << length) - UInt128.One));
        }

        public int GetSignedField(int start, int length)
        {
            return (int)((Int128)(_bits << (128 - start - length)) >> (128 - length));
        }

        public bool GetBit(int index)
        {
            return ((_bits >> index) & UInt128.One) != UInt128.Zero;
        }
    }
}

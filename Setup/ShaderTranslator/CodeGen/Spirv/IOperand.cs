using System;
using System.IO;

namespace ShaderTranslator.CodeGen.Spirv
{
    public interface IOperand : IEquatable<IOperand>
    {
        ushort WordCount { get; }

        void WriteOperand(BinaryWriter writer);
    }
}

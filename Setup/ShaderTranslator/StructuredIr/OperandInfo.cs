using ShaderTranslator.IntermediateRepresentation;
using ShaderTranslator.Translation;
using System;

namespace ShaderTranslator.StructuredIr
{
    static class OperandInfo
    {
        public static AggregateType GetVarType(OperandType type)
        {
            return type switch
            {
                OperandType.Argument => AggregateType.S32,
                OperandType.Constant => AggregateType.S32,
                OperandType.Undefined => AggregateType.S32,
                _ => throw new ArgumentException($"Invalid operand type \"{type}\"."),
            };
        }
    }
}

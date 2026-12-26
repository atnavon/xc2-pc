using ShaderTranslator.StructuredIr;
using ShaderTranslator.Translation;

namespace ShaderTranslator.CodeGen
{
    readonly struct CodeGenParameters
    {
        public readonly AttributeUsage AttributeUsage;
        public readonly ShaderDefinitions Definitions;
        public readonly ShaderProperties Properties;
        public readonly bool SupportsGeometryShaderPassthrough;

        public CodeGenParameters(
            AttributeUsage attributeUsage,
            ShaderDefinitions definitions,
            ShaderProperties properties,
            bool supportsGeometryShaderPassthrough)
        {
            AttributeUsage = attributeUsage;
            Definitions = definitions;
            Properties = properties;
            SupportsGeometryShaderPassthrough = supportsGeometryShaderPassthrough;
        }
    }
}

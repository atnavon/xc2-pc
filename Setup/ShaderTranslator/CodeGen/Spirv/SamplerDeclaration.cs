
namespace ShaderTranslator.CodeGen.Spirv
{
    readonly struct SamplerDeclaration
    {
        public readonly Instruction ImageType;
        public readonly Instruction SampledImageType;
        public readonly Instruction Image;

        public SamplerDeclaration(Instruction imageType, Instruction sampledImageType, Instruction image)
        {
            ImageType = imageType;
            SampledImageType = sampledImageType;
            Image = image;
        }
    }
}

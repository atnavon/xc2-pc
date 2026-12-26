
namespace ShaderTranslator.CodeGen.Spirv
{
    readonly struct ImageDeclaration
    {
        public readonly Instruction ImageType;
        public readonly Instruction Image;

        public ImageDeclaration(Instruction imageType, Instruction image)
        {
            ImageType = imageType;
            Image = image;
        }
    }
}

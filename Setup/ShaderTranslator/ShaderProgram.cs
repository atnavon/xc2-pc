namespace ShaderTranslator
{
    public class ShaderProgram
    {
        public byte[] BinaryCode { get; }

        public ShaderProgram(byte[] binaryCode)
        {
            BinaryCode = binaryCode;
        }
    }
}

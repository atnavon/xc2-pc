namespace ShaderTranslator.Decoders
{
    static class RegisterConsts
    {
        public const int GprsCount = 255;
        public const int PredsCount = 7;
        public const int FlagsCount = 4;
        public const int UniformsCount = 63;
        public const int TotalCount = GprsCount + PredsCount + FlagsCount + UniformsCount + PredsCount;

        public const int RegisterZeroIndex = GprsCount;
        public const int PredicateTrueIndex = PredsCount;
        public const int UniformZeroIndex = UniformsCount;
    }
}

namespace ShaderTranslator.Translation
{
    static class AttributeConsts
    {
        public const int PrimitiveId = 0x060;
        public const int Layer = 0x064;
        public const int ViewportIndex = 0x068;
        public const int PositionX = 0x070;
        public const int PointCoordX = 0x2e0;
        public const int TessCoordX = 0x2f0;
        public const int TessCoordY = 0x2f4;
        public const int InstanceId = 0x2f8;
        public const int VertexId = 0x2fc;
        public const int ViewportMask = 0x3a0;
        public const int FrontFacing = 0x3fc;
        public const int AttributesEnd = 0x400;

        public const int UserAttributesCount = 32;
        public const int UserAttributeBase = 0x80;
        public const int UserAttributeEnd = UserAttributeBase + UserAttributesCount * 16;

        public const int TessLevelOuter0 = 0x000;
        public const int TessLevelInner0 = 0x010;

        public const int UserAttributesPerPatchCount = 31;
        public const int UserAttributePerPatchBase = 0x18;
        public const int UserAttributePerPatchEnd = 0x200;
    }
}

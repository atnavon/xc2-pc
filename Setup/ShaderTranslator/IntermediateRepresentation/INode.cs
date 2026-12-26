namespace ShaderTranslator.IntermediateRepresentation
{
    interface INode
    {
        int DestsCount { get; }
        int SourcesCount { get; }

        Operand GetDest(int index);
        Operand GetSource(int index);

        void SetSource(int index, Operand operand);
    }
}

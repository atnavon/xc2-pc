using System;
using System.Collections.Generic;
using System.Linq;

namespace ShaderTranslator.Translation
{
    sealed class TransformFeedbackLayout
    {
        public int Stride { get; }

        public IReadOnlyList<TransformFeedbackVarying> Varyings { get; }

        public TransformFeedbackLayout(int stride, IReadOnlyList<TransformFeedbackVarying> varyings)
        {
            int size = varyings.Sum(varying => varying.ComponentCount * sizeof(float));

            if (varyings.Count == 0 || stride < size)
            {
                throw new ArgumentException($"Transform feedback stride {stride} doesn't fit {varyings.Count} varyings of {size} bytes in total.");
            }

            Stride = stride;
            Varyings = varyings;
        }
    }
}

using System;

namespace ShaderTranslator.Translation
{
    readonly struct TransformFeedbackVarying
    {
        public int UserAttribute { get; }

        public int ComponentCount { get; }

        public TransformFeedbackVarying(int userAttribute, int componentCount)
        {
            if ((uint)userAttribute >= AttributeConsts.UserAttributesCount)
            {
                throw new ArgumentOutOfRangeException(nameof(userAttribute), userAttribute, "Not a user attribute.");
            }

            if (componentCount < 1 || componentCount > 4)
            {
                throw new ArgumentOutOfRangeException(nameof(componentCount), componentCount, "Must be 1 to 4.");
            }

            UserAttribute = userAttribute;
            ComponentCount = componentCount;
        }
    }
}

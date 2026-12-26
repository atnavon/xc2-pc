using ShaderTranslator.CodeGen;

namespace ShaderTranslator
{
    public interface IGpuAccessor : ILogger
    {
        uint ConstantBuffer1Read(int offset)
        {
            return 0;
        }

        SetBindingPair CreateConstantBufferBinding(int index);

        SetBindingPair CreateImageBinding(int handle, bool isStore);

        SetBindingPair CreateStorageBufferBinding(int index);

        SetBindingPair CreateTextureBinding(int handle);

        uint QueryConstantBufferUse()
        {
            return 0;
        }

        int QueryHostStorageBufferOffsetAlignment()
        {
            return 16;
        }

        int QueryHostSubgroupSize()
        {
            return 32;
        }

        bool QueryHostSupportsGeometryShaderPassthrough()
        {
            return true;
        }

        int QueryConstantBufferSize(int slot)
        {
            return 0x10000;
        }

        bool QueryConstantBufferName(int index, out string name)
        {
            name = null;
            return false;
        }

        bool QueryStorageBufferName(int index, out string name)
        {
            name = null;
            return false;
        }

        bool QueryTextureName(int handle, out string name)
        {
            name = null;
            return false;
        }

        bool QueryImageName(int handle, out string name)
        {
            name = null;
            return false;
        }

        bool QueryInputAttributeName(int index, out string name)
        {
            name = null;
            return false;
        }
    }
}

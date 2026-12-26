using System.Runtime.InteropServices;

namespace BuildSetup
{
	public static class EffectPack
	{
		private const uint EFB_MAGIC = 0x30626665;

		private enum FileType : byte
		{
			Effect = 0x1,
			TexturePack = 0x50,
			ModelPack = 0x51,
			Archive = 0x61,
		}

		[StructLayout(LayoutKind.Explicit, Size = 0x50)]
		private struct Header
		{
			public const int NAME_OFFSET = 0x14;
			public const int NAME_SIZE = 52;

			[FieldOffset(0x0)] public uint Magic;
			[FieldOffset(0x8)] public FileType Type;
			[FieldOffset(0xC)] public int NextOffset;
			[FieldOffset(0x10)] public int DataOffset;
		}

		[StructLayout(LayoutKind.Explicit, Size = 0x10)]
		private struct Resource
		{
			[FieldOffset(0x8)] public int DataSize;
			[FieldOffset(0xC)] public int DataOffset;
		}

		public static List<(string Name, byte[] Data)> ReadModels(ReadOnlySpan<byte> data)
		{
			var models = new List<(string Name, byte[] Data)>();

			ReadModels(data, models);

			return models;
		}

		private static void ReadModels(ReadOnlySpan<byte> data, List<(string Name, byte[] Data)> models)
		{
			var header = Utils.Read<Header>(data, 0);

			if (header.Magic != EFB_MAGIC)
			{
				throw new InvalidDataException("Not an effect");
			}

			if (header.Type == FileType.Archive)
			{
				var offset = header.NextOffset;

				while (offset > 0)
				{
					var nextOffset = Utils.Read<Header>(data, offset).NextOffset;

					ReadModels(data[offset..], models);

					if (nextOffset == 0)
					{
						break;
					}

					offset += nextOffset;
				}
			}
			else if (header.Type != FileType.ModelPack)
			{
				return;
			}

			var name = Utils.ReadString(data.Slice(Header.NAME_OFFSET, Header.NAME_SIZE));
			var resourceData = data[header.DataOffset..];
			var resources = Utils.ReadArray<Resource>(resourceData, sizeof(int), Utils.Read<int>(resourceData, 0));

			for (int i = 0; i < resources.Length; ++i)
			{
				if (Utils.Read<uint>(resourceData, resources[i].DataOffset) == ModelHeader.MXMD_MAGIC)
				{
					models.Add(($"{name}_{i}", resourceData.Slice(resources[i].DataOffset, resources[i].DataSize).ToArray()));
				}
			}
		}
	}
}

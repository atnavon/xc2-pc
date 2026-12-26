using SharpCompress.Archives.SevenZip;
using System.Buffers.Binary;

namespace BuildSetup
{
	public static class InstallerArchive
	{
		private const int HEADER_SIZE = 0x20;

		private static ReadOnlySpan<byte> Signature => [(byte)'7', (byte)'z', 0xBC, 0xAF, 0x27, 0x1C, 0x00];

		public static int Extract(byte[] data, Func<string, string?> getOutputPath)
		{
			var count = 0;

			foreach (var (offset, size) in FindArchives(data))
			{
				using var archive = SevenZipArchive.Open(new MemoryStream(data, offset, size));

				foreach (var entry in archive.Entries.Where(entry => !entry.IsDirectory))
				{
					var outputPath = getOutputPath((entry.Key ?? "").Replace('\\', '/'));

					if (outputPath == null)
					{
						continue;
					}

					Directory.CreateDirectory(Path.GetDirectoryName(outputPath)!);

					using var input = entry.OpenEntryStream();
					using var output = File.Create(outputPath);

					input.CopyTo(output);

					count++;
				}
			}

			return count;
		}

		private static List<(int Offset, int Size)> FindArchives(byte[] data)
		{
			var archives = new List<(int Offset, int Size)>();
			var offset = 0;

			while (true)
			{
				var index = data.AsSpan(offset).IndexOf(Signature);

				if (index < 0 || offset + index + HEADER_SIZE > data.Length)
				{
					return archives;
				}

				offset += index;

				var tableOffset = BinaryPrimitives.ReadInt64LittleEndian(data.AsSpan(offset + 0xC));
				var tableSize = BinaryPrimitives.ReadInt64LittleEndian(data.AsSpan(offset + 0x14));
				var maxSize = data.Length - offset - HEADER_SIZE;

				if (tableOffset < 0 || tableSize <= 0 || tableOffset > maxSize || tableSize > maxSize - tableOffset)
				{
					offset += Signature.Length;

					continue;
				}

				var size = HEADER_SIZE + (int)(tableOffset + tableSize);

				archives.Add((offset, size));
				offset += size;
			}
		}
	}
}

using System.Runtime.InteropServices;

namespace BuildSetup
{
	internal static class IconFile
	{
		[StructLayout(LayoutKind.Explicit, Size = 0x6)]
		private struct Header
		{
			[FieldOffset(0x2)] public ushort Type;
			[FieldOffset(0x4)] public ushort ImageCount;
		}

		[StructLayout(LayoutKind.Explicit, Size = 0x10)]
		private struct ImageItem
		{
			[FieldOffset(0x0)] public byte Width;
			[FieldOffset(0x1)] public byte Height;
			[FieldOffset(0x4)] public ushort PlaneCount;
			[FieldOffset(0x6)] public ushort BitCount;
			[FieldOffset(0x8)] public int DataSize;
			[FieldOffset(0xC)] public int DataOffset;
		}

		[StructLayout(LayoutKind.Explicit, Size = 0x28)]
		private struct BitmapHeader
		{
			[FieldOffset(0x0)] public int HeaderSize;
			[FieldOffset(0x4)] public int Width;
			[FieldOffset(0x8)] public int Height;
			[FieldOffset(0xC)] public ushort PlaneCount;
			[FieldOffset(0xE)] public ushort BitCount;
		}

		public static byte[] Create(byte[] pixels, int size, int[] iconSizes)
		{
			var images = iconSizes.Select(iconSize => CreateBitmap(Resize(pixels, size, iconSize), iconSize)).ToArray();
			var items = new ImageItem[images.Length];
			var writer = new StructWriter();

			writer.Write<Header>([new Header { Type = 1, ImageCount = (ushort)images.Length }]);

			var itemsOffset = writer.Skip<ImageItem>(items.Length);

			for (int i = 0; i < items.Length; ++i)
			{
				items[i] = new ImageItem
				{
					Width = (byte)iconSizes[i],
					Height = (byte)iconSizes[i],
					PlaneCount = 1,
					BitCount = 32,
					DataSize = images[i].Length,
					DataOffset = writer.Write<byte>(images[i]),
				};
			}

			writer.WriteAt<ImageItem>(items, itemsOffset);

			return writer.ToArray();
		}

		private static byte[] CreateBitmap(byte[] pixels, int size)
		{
			var writer = new StructWriter();
			var colors = new byte[pixels.Length];

			for (int y = 0; y < size; ++y)
			{
				for (int x = 0; x < size; ++x)
				{
					var input = pixels.AsSpan(((y * size) + x) * 4, 4);
					var output = colors.AsSpan((((size - 1 - y) * size) + x) * 4, 4);

					output[0] = input[2];
					output[1] = input[1];
					output[2] = input[0];
					output[3] = input[3];
				}
			}

			writer.Write<BitmapHeader>([new BitmapHeader { HeaderSize = Marshal.SizeOf<BitmapHeader>(), Width = size, Height = size * 2, PlaneCount = 1, BitCount = 32 }]);
			writer.Write<byte>(colors);
			writer.Write<byte>(new byte[Utils.AlignUp(size, 32) / 8 * size]);

			return writer.ToArray();
		}

		private static byte[] Resize(byte[] pixels, int size, int newSize)
		{
			if (newSize == size)
			{
				return pixels;
			}

			var values = new float[pixels.Length];

			for (int i = 0; i < pixels.Length; i += 4)
			{
				var alpha = pixels[i + 3] / 255.0f;

				values[i + 0] = pixels[i + 0] * alpha;
				values[i + 1] = pixels[i + 1] * alpha;
				values[i + 2] = pixels[i + 2] * alpha;
				values[i + 3] = alpha;
			}

			values = ResizeRows(ResizeRows(values, size, size, newSize), size, newSize, newSize);

			var newPixels = new byte[newSize * newSize * 4];

			for (int i = 0; i < newPixels.Length; i += 4)
			{
				var alpha = Math.Clamp(values[i + 3], 0.0f, 1.0f);

				for (int j = 0; j < 3 && alpha > 0.0f; ++j)
				{
					newPixels[i + j] = (byte)Math.Clamp(MathF.Round(values[i + j] / alpha), 0.0f, 255.0f);
				}

				newPixels[i + 3] = (byte)MathF.Round(alpha * 255.0f);
			}

			return newPixels;
		}

		private static float[] ResizeRows(float[] values, int width, int height, int newWidth)
		{
			var output = new float[newWidth * height * 4];
			var scale = (float)width / newWidth;
			var filterScale = MathF.Max(scale, 1.0f);

			for (int x = 0; x < newWidth; ++x)
			{
				var center = ((x + 0.5f) * scale) - 0.5f;
				var start = (int)MathF.Ceiling(center - (2.0f * filterScale));
				var end = (int)MathF.Floor(center + (2.0f * filterScale));
				var weights = Enumerable.Range(start, end - start + 1).Select(i => GetWeight((i - center) / filterScale)).ToArray();
				var weightSum = weights.Sum();

				for (int y = 0; y < height; ++y)
				{
					for (int i = 0; i < weights.Length; ++i)
					{
						var inputOffset = ((y * width) + Math.Clamp(start + i, 0, width - 1)) * 4;
						var outputOffset = ((x * height) + y) * 4;

						for (int j = 0; j < 4; ++j)
						{
							output[outputOffset + j] += values[inputOffset + j] * weights[i] / weightSum;
						}
					}
				}
			}

			return output;
		}

		private static float GetWeight(float distance)
		{
			distance = MathF.Abs(distance);

			return distance switch
			{
				< 1.0f => (((1.5f * distance) - 2.5f) * distance * distance) + 1.0f,
				< 2.0f => (((((-0.5f * distance) + 2.5f) * distance) - 4.0f) * distance) + 2.0f,
				_ => 0.0f,
			};
		}
	}
}

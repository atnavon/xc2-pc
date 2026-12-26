namespace BuildSetup
{
	public class MenuImage
	{
		private const int BLOCK_SIZE = 16;
		private const int BLOCK_PIXELS = 4;
		private const int GROUP_WIDTH = 64;
		private const int GROUP_HEIGHT = 8;
		private const int GROUP_COUNT_Y = 16;
		private const int MIN_HEIGHT = 341;

		private readonly byte[] _data;

		public int Width { get; }
		public int Height { get; }

		public MenuImage(byte[] file)
		{
			var header = Utils.Read<MenuImageHeader>(file, 0);

			if (header.Magic != MenuImageHeader.LAHD_MAGIC || header.Version != MenuImageHeader.VERSION)
			{
				throw new InvalidDataException("Not a menu image");
			}

			var section = file.AsSpan(header.TextureSectionOffset);
			var item = Utils.ReadArray<MenuTextureItem>(section, Utils.Read<MenuTextureSection>(section, 0).TexturesOffset, 1)[0];

			_data = section.Slice(item.DataOffset, item.DataSize).ToArray();

			var footer = Utils.Read<TextureFooter>(_data.AsSpan(^0x28..), 0);

			if (footer.Magic != TextureFooter.LBIM_MAGIC || footer.Format != TextureFooter.FORMAT_BC3 || footer.Height < MIN_HEIGHT)
			{
				throw new NotSupportedException("The format of the menu image is not supported");
			}

			Width = footer.Width;
			Height = footer.Height;
		}

		public byte[] GetPixels(int x, int y, int width, int height)
		{
			if (x < 0 || y < 0 || x + width > Width || y + height > Height || (x | y | width | height) % BLOCK_PIXELS != 0)
			{
				throw new ArgumentOutOfRangeException(nameof(x), "The part is not inside of the image");
			}

			var pixels = new byte[width * height * 4];

			for (int i = 0; i < height; i += BLOCK_PIXELS)
			{
				for (int j = 0; j < width; j += BLOCK_PIXELS)
				{
					DecodeBlock(_data.AsSpan(GetBlockOffset((x + j) / BLOCK_PIXELS, (y + i) / BLOCK_PIXELS), BLOCK_SIZE), pixels, ((i * width) + j) * 4, width * 4);
				}
			}

			return pixels;
		}

		private int GetBlockOffset(int blockX, int blockY)
		{
			var x = blockX * BLOCK_SIZE;
			var groupCountX = Utils.AlignUp((Width + BLOCK_PIXELS - 1) / BLOCK_PIXELS * BLOCK_SIZE, GROUP_WIDTH) / GROUP_WIDTH;
			var groupX = x / GROUP_WIDTH;
			var groupY = blockY / GROUP_HEIGHT;
			var groupIndex = (((groupY / GROUP_COUNT_Y * groupCountX) + groupX) * GROUP_COUNT_Y) + (groupY % GROUP_COUNT_Y);

			x %= GROUP_WIDTH;
			blockY %= GROUP_HEIGHT;

			return (groupIndex * GROUP_WIDTH * GROUP_HEIGHT) + (x / 32 * 256) + (blockY / 2 * 64) + (x % 32 / 16 * 32) + (blockY % 2 * 16);
		}

		private static void DecodeBlock(ReadOnlySpan<byte> block, byte[] pixels, int offset, int stride)
		{
			Span<int> alphas = [block[0], block[1], 0, 0, 0, 0, 0, 255];
			Span<int> colors = stackalloc int[4 * 3];

			var color0 = Utils.Read<ushort>(block, 8);
			var color1 = Utils.Read<ushort>(block, 10);
			var alphaBits = Utils.Read<ulong>(block, 0) >> 16;
			var colorBits = Utils.Read<uint>(block, 12);

			if (alphas[0] > alphas[1])
			{
				for (int i = 2; i < 8; ++i)
				{
					alphas[i] = (((8 - i) * alphas[0]) + ((i - 1) * alphas[1])) / 7;
				}
			}
			else
			{
				for (int i = 2; i < 6; ++i)
				{
					alphas[i] = (((6 - i) * alphas[0]) + ((i - 1) * alphas[1])) / 5;
				}
			}

			UnpackColor(color0, colors);
			UnpackColor(color1, colors[3..]);

			for (int i = 0; i < 3; ++i)
			{
				colors[6 + i] = ((2 * colors[i]) + colors[3 + i]) / 3;
				colors[9 + i] = (colors[i] + (2 * colors[3 + i])) / 3;
			}

			for (int i = 0; i < 16; ++i)
			{
				var pixel = pixels.AsSpan(offset + (i / 4 * stride) + (i % 4 * 4), 4);
				var color = colors[((int)((colorBits >> (i * 2)) & 3) * 3)..];

				pixel[0] = (byte)color[0];
				pixel[1] = (byte)color[1];
				pixel[2] = (byte)color[2];
				pixel[3] = (byte)alphas[(int)((alphaBits >> (i * 3)) & 7)];
			}
		}

		private static void UnpackColor(ushort color, Span<int> output)
		{
			var red = color >> 11;
			var green = (color >> 5) & 0x3F;
			var blue = color & 0x1F;

			output[0] = (red << 3) | (red >> 2);
			output[1] = (green << 2) | (green >> 4);
			output[2] = (blue << 3) | (blue >> 2);
		}
	}
}

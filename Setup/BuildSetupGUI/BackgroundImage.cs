using System.Drawing.Drawing2D;
using System.Drawing.Text;

namespace BuildSetupGUI
{
	internal static class BackgroundImage
	{
		private const string TEXT = "SLOP スロップ";
		private const float FONT_SIZE = 22.0f;
		private const int LINE_COUNT = 4;
		private const int TEXT_ALPHA = 15;

		public static Bitmap Create(Color backColor, int dpi)
		{
			using var font = new Font("Comic Sans MS", FONT_SIZE * dpi / 72.0f, FontStyle.Bold, GraphicsUnit.Pixel);
			using var brush = new SolidBrush(Color.FromArgb(TEXT_ALPHA, Color.Black));

			var size = (int)MathF.Ceiling((MeasureText(font) + font.Size) * MathF.Sqrt(2.0f));
			var textDistance = size / MathF.Sqrt(2.0f);
			var lineDistance = textDistance / LINE_COUNT;
			var image = new Bitmap(size, size);

			using var graphics = Graphics.FromImage(image);

			graphics.Clear(backColor);
			graphics.SmoothingMode = SmoothingMode.AntiAlias;
			graphics.TextRenderingHint = TextRenderingHint.AntiAlias;
			graphics.RotateTransform(-45.0f);

			for (int line = -LINE_COUNT - 1; line <= LINE_COUNT * 2; ++line)
			{
				var offset = (line & 1) * textDistance / 2.0f;

				for (int i = -3; i <= 2; ++i)
				{
					graphics.DrawString(TEXT, font, brush, i * textDistance + offset, line * lineDistance, StringFormat.GenericTypographic);
				}
			}

			return image;
		}

		private static float MeasureText(Font font)
		{
			using var image = new Bitmap(1, 1);
			using var graphics = Graphics.FromImage(image);

			graphics.TextRenderingHint = TextRenderingHint.AntiAlias;

			return graphics.MeasureString(TEXT, font, PointF.Empty, StringFormat.GenericTypographic).Width;
		}
	}
}

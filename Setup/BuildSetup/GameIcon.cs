namespace BuildSetup
{
	public class GameIcon(SetupContext context) : SetupStep(context)
	{
		private const string IMAGE_FILE = "menu/image/face.wilay";
		private const string ICON_FILE = "XC2/XC2.ico";

		private const int IMAGE_WIDTH = 1024;
		private const int PORTRAIT_X = 0;
		private const int PORTRAIT_Y = 128;
		private const int PORTRAIT_SIZE = 128;

		private static readonly int[] _iconSizes = [256, 128, 64, 48, 32, 24, 16];

		public override SetupProgress Progress => new("Creating", 0, 0);

		protected override void Execute()
		{
			var image = new MenuImage(Context.GameFiles.Read(IMAGE_FILE));
			var scale = image.Width / IMAGE_WIDTH;
			var size = PORTRAIT_SIZE * scale;
			var icon = IconFile.Create(image.GetPixels(PORTRAIT_X * scale, PORTRAIT_Y * scale, size, size), size, _iconSizes);
			var path = Context.GetSourcePath(ICON_FILE);

			if (!File.Exists(path) || !File.ReadAllBytes(path).AsSpan().SequenceEqual(icon))
			{
				Directory.CreateDirectory(Path.GetDirectoryName(path)!);
				File.WriteAllBytes(path, icon);
			}

			Context.Log(SetupMessageType.Info, $"Icon: {IMAGE_FILE}");
		}
	}
}

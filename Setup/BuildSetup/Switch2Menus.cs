using System.Runtime.InteropServices;

namespace BuildSetup
{
	public class Switch2Menus(SetupContext context) : SetupStep(context)
	{
		private const string IMAGE_DIR = "menu/image";
		private const string FONT_DIR = "menu/font";
		private const string FONT_ICON_FILE = "menu/image/font_icon.wilay";

		private static readonly string[] _layoutFiles = ["menu/layout/mnu001_title.wilay", "menu/layout/mnu089_bl_main.wilay"];

		private const float FONT_SCALE = 0.6925208f;
		private const float FONT_ICON_SCALE = 0.75f;

		private int _fileCount;
		private int _completedFileCount;

		public override SetupProgress Progress => new("Copying", _completedFileCount, _fileCount);

		protected override void Execute()
		{
			if (Context.Switch2Files is not GameFiles switch2Files)
			{
				return;
			}

			var actions = new List<Action>();

			void AddFiles(string extension, string dir, Action<string> action)
			{
				actions.AddRange(Context.GameFiles.Find(extension, dir).Where(switch2Files.Exists).Select(file => (Action)(() => action(file))));
			}

			AddFiles(".wilay", IMAGE_DIR, file => WriteFile(file, file.Equals(FONT_ICON_FILE, StringComparison.OrdinalIgnoreCase) ? ScaleImage(switch2Files.Read(file), FONT_ICON_SCALE) : RestoreSizes(switch2Files.Read(file), Context.GameFiles.Read(file))));
			AddFiles(".wifnt", FONT_DIR, file => WriteFile(file, switch2Files.Read(file)));

			actions.AddRange(_layoutFiles.Select(file => (Action)(() => WriteFile(file, switch2Files.Read(file)))));
			actions.AddRange(Context.GameFiles.Find(".wisty", FONT_DIR).Select(file => (Action)(() => WriteFile(file, ScaleFontStyles(switch2Files, Context.GameFiles.Read(file))))));

			_fileCount = actions.Count;

			Parallel.ForEach(actions, action =>
			{
				action();

				Interlocked.Increment(ref _completedFileCount);
			});

			Context.Log(SetupMessageType.Info, $"Switch 2 menus: {actions.Count} files");
		}

		private void WriteFile(string file, byte[] data)
		{
			var path = Context.GetWorkPath(file);

			Directory.CreateDirectory(Path.GetDirectoryName(path)!);
			File.WriteAllBytes(path, data);
		}

		private static byte[] RestoreSizes(byte[] data, byte[] originalData)
		{
			var header = Utils.Read<MenuImageHeader>(data, 0);
			var originalHeader = Utils.Read<MenuImageHeader>(originalData, 0);

			if (header.Magic != MenuImageHeader.LAHD_MAGIC || originalHeader.Magic != MenuImageHeader.LAHD_MAGIC)
			{
				return data;
			}

			ref var info = ref MemoryMarshal.AsRef<MenuImageInfo>(data.AsSpan(header.InfoOffset));
			var originalInfo = Utils.Read<MenuImageInfo>(originalData, originalHeader.InfoOffset);

			info.PixelWidth = originalInfo.PixelWidth;
			info.PixelHeight = originalInfo.PixelHeight;

			if (header.IconsOffset != 0 && originalHeader.IconsOffset != 0)
			{
				var icons = GetIcons(data, header);
				var originalIcons = GetIcons(originalData, originalHeader);

				for (int i = 0; i < Math.Min(icons.Length, originalIcons.Length); ++i)
				{
					icons[i].PixelWidth = originalIcons[i].PixelWidth;
					icons[i].PixelHeight = originalIcons[i].PixelHeight;
				}
			}

			var meshes = GetMeshes(data, header);
			var originalMeshes = GetMeshes(originalData, originalHeader);

			for (int i = 0; i < Math.Min(meshes.Length, originalMeshes.Length); ++i)
			{
				if (meshes[i].WindowPartsOffset != 0 && originalMeshes[i].WindowPartsOffset != 0)
				{
					var partsSize = MenuImageMesh.GetWindowPartCount(originalMeshes[i].Type) * MenuImageMesh.WINDOW_PART_SIZE;

					originalData.AsSpan(originalHeader.DrawOffset + originalMeshes[i].WindowPartsOffset, partsSize).CopyTo(data.AsSpan(header.DrawOffset + meshes[i].WindowPartsOffset));
				}
			}

			return data;
		}

		private static Span<MenuImageIcon> GetIcons(byte[] data, MenuImageHeader header)
		{
			var icons = Utils.Read<MenuImageIcons>(data, header.IconsOffset);

			return MemoryMarshal.Cast<byte, MenuImageIcon>(data.AsSpan(header.IconsOffset + icons.IconsOffset))[..icons.IconCount];
		}

		private static MenuImageMesh[] GetMeshes(byte[] data, MenuImageHeader header)
		{
			var draw = Utils.Read<MenuImageDraw>(data, header.DrawOffset);

			return Utils.ReadArray<MenuImageMesh>(data, header.DrawOffset + draw.MeshesOffset, draw.MeshCount);
		}

		private static byte[] ScaleImage(byte[] data, float scale)
		{
			ref var info = ref MemoryMarshal.AsRef<MenuImageInfo>(data.AsSpan(Utils.Read<MenuImageHeader>(data, 0).InfoOffset));

			info.PixelWidth = (int)(info.PixelWidth * scale);
			info.PixelHeight = (int)(info.PixelHeight * scale);

			return data;
		}

		private static byte[] ScaleFontStyles(GameFiles switch2Files, byte[] data)
		{
			var header = Utils.Read<FontStyleSetHeader>(data, 0);

			if (header.Magic != FontStyleSetHeader.LAST_MAGIC)
			{
				throw new InvalidDataException("Not a font style file");
			}

			foreach (ref var style in MemoryMarshal.Cast<byte, FontStyleItem>(data.AsSpan(header.StylesOffset))[..header.StyleCount])
			{
				if (switch2Files.Exists($"{FONT_DIR}/{Utils.ReadString(data.AsSpan(style.FontNameOffset))}.wifnt"))
				{
					style.ScaleX *= FONT_SCALE;
					style.ScaleY *= FONT_SCALE;
				}
			}

			return data;
		}
	}
}

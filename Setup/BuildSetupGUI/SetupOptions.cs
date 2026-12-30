using BuildSetup;

namespace BuildSetupGUI
{
	internal record StepInfo(string CommandName, string Title, Func<SetupContext, SetupStep> Create, StepInfo? TurnedOffStep = null, GameVersion? Version = null);

	internal class SetupOptions
	{
		private const string SOLUTION_PATH = "Source/XC2.slnx";

		public static StepInfo StreamlineStep { get; } = new("Streamline", "Setup Streamline (DLSS)", context => new StreamlineInstall(context),
			new("NoStreamline", "Delete Streamline", context => new StreamlineInstall(context) { IsWanted = false }));

		public static StepInfo FidelityFXStep { get; } = new("FidelityFX", "Setup FidelityFX (FSR)", context => new FidelityFXInstall(context),
			new("NoFidelityFX", "Delete FidelityFX", context => new FidelityFXInstall(context) { IsWanted = false }));

		public static StepInfo ShortcutsStep { get; } = new("Shortcuts", "Create shortcuts", context => new ShortcutInstall(context),
			new("NoShortcuts", "Delete shortcuts", context => new ShortcutInstall(context) { IsWanted = false }));

		public static StepInfo[] AllSteps { get; } =
		[
			new("VulkanSdk", "Setup Vulkan SDK", context => new VulkanSdkInstall(context)),
			StreamlineStep,
			FidelityFXStep,
			new("BdatClasses", "Generate bdat classes", context => new BdatClasses(context)),
			new("UiNames", "Generate menu names", context => new UiNames(context)),
			new("GameIcon", "Create icon", context => new GameIcon(context)),
			new("BuildGame", "Build game", context => new GameBuild(context)),
			new("PatchAnimations", "Patch animations", context => new AnimBake(context)),
			new("PatchPostShaders", "Patch post shaders", context => new PostShaderPatch(context)),
			new("PatchLayoutShaders", "Patch menu shaders", context => new LayoutShaderPatch(context)),
			new("PatchIni", "Patch settings", context => new IniPatch(context)),
			new("PatchMenus", "Patch menus", context => new MenuPatch(context)),
			new("PatchMenuTexts", "Patch texts", context => new MenuTextPatch(context)),
			new("ShaderCache", "Translate shaders", context => new ShaderCache(context)),
			new("CopyStream", "Copy streaming files", context => new StreamCopy(context)),
			new("ConvertSounds", "Convert sounds", context => new Switch2Sounds(context), Version: GameVersion.Switch2),
			new("DisableFeatures", "Disable unsupported features", context => new Switch2FeaturePatch(context), Version: GameVersion.Switch2),
			new("OutfitMenu", "Add outfit menu", context => new OutfitMenu(context)),
			new("PackFiles", "Pack files", context => new ArchivePack(context)),
			ShortcutsStep,
		];

		public static string UserDir { get; } = Path.Combine(Environment.GetFolderPath(Environment.SpecialFolder.LocalApplicationData), "Xenoblade Chronicles 2");

		public SetupDirectories Directories { get; private set; } = new(FindRepository(), "", null, null);
		public bool IsConsole { get; private set; }
		public bool IsStreamlineEnabled { get; private set; } = true;
		public bool IsFidelityFXEnabled { get; private set; } = true;
		public bool AreShortcutsEnabled { get; private set; } = true;
		public List<StepInfo> Steps { get; } = [];

		public static string Usage { get; } = $"""
			BuildSetupGUI [steps] [--run] [--no-streamline] [--no-fidelityfx] [--no-shortcuts] [--repository <directory>] [--root <game files>] [--work <directory>] [--user-cache <directory>]
			  steps            Runs only these steps without a window, needs --work: {string.Join(", ", AllSteps.Select(step => step.CommandName))}
			  --run            Runs all steps without a window
			  --no-streamline  Doesn't download Streamline, and deletes it if it's there
			  --no-fidelityfx  Doesn't download FidelityFX, and deletes it if it's there
			  --no-shortcuts   Doesn't create shortcuts to the game, and deletes them if they are there
			  --repository     The directory with Source and Game, if this program is not inside of it
			  --root           The files of the Switch or Switch 2 version: extracted, or packed in bf2.arh and bf2.ard with the DLC files next to them
			  --work           Keeps the changed files in this directory, instead of a temporary one that is deleted afterwards
			  --user-cache     The directory with the compiled shaders of the game, which is deleted when the shader cache changes
			""";

		private static string FindRepository()
		{
			for (var dir = new DirectoryInfo(AppContext.BaseDirectory); dir != null; dir = dir.Parent)
			{
				if (File.Exists(Path.Combine(dir.FullName, SOLUTION_PATH)))
				{
					return dir.FullName;
				}
			}

			return "";
		}

		public bool IsStepEnabled(StepInfo step)
		{
			return (step != StreamlineStep || IsStreamlineEnabled) && (step != FidelityFXStep || IsFidelityFXEnabled) && (step != ShortcutsStep || AreShortcutsEnabled);
		}

		public static SetupOptions? Parse(string[] args)
		{
			var options = new SetupOptions();

			for (int i = 0; i < args.Length; ++i)
			{
				var step = AllSteps.FirstOrDefault(step => step.CommandName.Equals(args[i], StringComparison.OrdinalIgnoreCase));

				if (step != null)
				{
					options.Steps.Add(step);
					options.IsConsole = true;
				}
				else if (args[i] == "--run")
				{
					options.IsConsole = true;
				}
				else if (args[i] == "--no-streamline")
				{
					options.IsStreamlineEnabled = false;
				}
				else if (args[i] == "--no-fidelityfx")
				{
					options.IsFidelityFXEnabled = false;
				}
				else if (args[i] == "--no-shortcuts")
				{
					options.AreShortcutsEnabled = false;
				}
				else if (args[i] == "--repository" && i + 1 < args.Length)
				{
					options.Directories = options.Directories with { Repository = args[++i] };
				}
				else if (args[i] == "--root" && i + 1 < args.Length)
				{
					options.Directories = options.Directories with { Root = args[++i] };
				}
				else if (args[i] == "--work" && i + 1 < args.Length)
				{
					options.Directories = options.Directories with { Work = args[++i] };
				}
				else if (args[i] == "--user-cache" && i + 1 < args.Length)
				{
					options.Directories = options.Directories with { UserShaderCache = args[++i] };
				}
				else
				{
					return null;
				}
			}

			if (options.IsConsole && (options.Directories.Root == "" || (options.Steps.Count > 0 && options.Directories.Work == null)))
			{
				return null;
			}

			if (options.Steps.Count == 0)
			{
				options.Steps.AddRange(AllSteps);
			}

			return options;
		}
	}
}

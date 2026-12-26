using System.Runtime.Versioning;

namespace BuildSetup
{
	[SupportedOSPlatform("windows")]
	public class ShortcutInstall(SetupContext context) : SetupStep(context)
	{
		private const string PROGRAM_NAME = "XC2.exe";
		private const string SHORTCUT_NAME = "Xenoblade Chronicles 2.lnk";

		private static readonly Environment.SpecialFolder[] _folders = [Environment.SpecialFolder.DesktopDirectory, Environment.SpecialFolder.Programs];

		public bool IsWanted { get; init; } = true;

		public override SetupProgress Progress => new(IsWanted ? "Creating" : "Deleting", 0, 0);

		protected override void Execute()
		{
			Exception? exception = null;

			var thread = new Thread(() =>
			{
				try
				{
					UpdateShortcuts();
				}
				catch (Exception e)
				{
					exception = e;
				}
			});

			thread.SetApartmentState(ApartmentState.STA);
			thread.Start();
			thread.Join();

			if (exception != null)
			{
				throw new IOException($"The shortcuts could not be changed: {exception.Message}", exception);
			}
		}

		private void UpdateShortcuts()
		{
			var programPath = Context.GetOutputPath(PROGRAM_NAME);

			if (IsWanted && !File.Exists(programPath))
			{
				throw new FileNotFoundException($"{programPath} doesn't exist, the game has to be built first");
			}

			foreach (var folder in _folders)
			{
				var path = Path.Combine(Environment.GetFolderPath(folder), SHORTCUT_NAME);

				if (IsWanted)
				{
					ShortcutFile.Write(path, programPath);
					Context.Log(SetupMessageType.Info, $"Shortcut: {path}");
				}
				else if (File.Exists(path) && ShortcutFile.ReadTargetPath(path).Equals(programPath, StringComparison.OrdinalIgnoreCase))
				{
					File.Delete(path);
					Context.Log(SetupMessageType.Info, $"{path} was deleted");
				}
			}
		}
	}
}

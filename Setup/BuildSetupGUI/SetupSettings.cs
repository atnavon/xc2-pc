using System.Text.Json;

namespace BuildSetupGUI
{
	internal record SetupSettings(string Root = "", bool IsStreamlineEnabled = true, bool IsFidelityFXEnabled = true, bool AreShortcutsEnabled = true, string Switch2Root = "")
	{
		private static readonly string _path = Path.Combine(SetupOptions.UserDir, "setup.json");
		private static readonly JsonSerializerOptions _jsonOptions = new() { WriteIndented = true };

		public static SetupSettings Load()
		{
			try
			{
				return JsonSerializer.Deserialize<SetupSettings>(File.ReadAllText(_path)) ?? new SetupSettings();
			}
			catch (Exception e) when (e is IOException or UnauthorizedAccessException or JsonException)
			{
				return new SetupSettings();
			}
		}

		public void Save()
		{
			try
			{
				Directory.CreateDirectory(SetupOptions.UserDir);
				File.WriteAllText(_path, JsonSerializer.Serialize(this, _jsonOptions));
			}
			catch (Exception e) when (e is IOException or UnauthorizedAccessException)
			{
			}
		}
	}
}

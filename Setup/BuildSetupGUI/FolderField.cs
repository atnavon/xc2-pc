using BuildSetup;

namespace BuildSetupGUI
{
	internal class FolderField
	{
		private readonly TextBox _textBox;
		private readonly Label _statusLabel;

		public event Action? Changed;

		public string Folder => _textBox.Text.Trim();

		public GameVersion? Version { get; private set; }

		public FolderField(TextBox textBox, Label statusLabel)
		{
			_textBox = textBox;
			_statusLabel = statusLabel;

			_statusLabel.Text = "";
			_textBox.TextChanged += (sender, e) => Check();
		}

		private async void Check()
		{
			var folder = Folder;

			Version = null;
			_statusLabel.Text = "";

			Changed?.Invoke();

			if (folder == "")
			{
				return;
			}

			var version = await Task.Run(() => GameFiles.FindVersion(folder));

			if (folder != Folder || _textBox.IsDisposed)
			{
				return;
			}

			Version = version;
			_statusLabel.Text = version switch
			{
				GameVersion.Switch => "\u2713 Switch 1",
				GameVersion.Switch2 => "\u2713 Switch 2",
				_ => "\u2717",
			};
			_statusLabel.ForeColor = version != null ? Color.ForestGreen : Color.Firebrick;

			Changed?.Invoke();
		}
	}
}

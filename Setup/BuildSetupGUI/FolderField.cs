using BuildSetup;

namespace BuildSetupGUI
{
	internal class FolderField
	{
		private readonly TextBox _textBox;
		private readonly Label _statusLabel;
		private readonly GameVersion _version;

		public event Action? Changed;

		public string Folder => _textBox.Text.Trim();
		public bool IsEmpty => Folder == "";

		public bool IsValid { get; private set; }

		public FolderField(TextBox textBox, Label statusLabel, GameVersion version)
		{
			_textBox = textBox;
			_statusLabel = statusLabel;
			_version = version;

			_statusLabel.Text = "";
			_textBox.TextChanged += (sender, e) => Check();
		}

		private async void Check()
		{
			var folder = Folder;

			IsValid = false;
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

			IsValid = version == _version;
			_statusLabel.Text = IsValid ? "\u2713" : "\u2717";
			_statusLabel.ForeColor = IsValid ? Color.ForestGreen : Color.Firebrick;

			Changed?.Invoke();
		}
	}
}

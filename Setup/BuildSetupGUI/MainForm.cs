using BuildSetup;
using System.Collections.Concurrent;
using System.Diagnostics;

namespace BuildSetupGUI
{
	internal partial class MainForm : Form
	{
		private readonly SetupOptions _options;
		private readonly FolderField _rootField;
		private readonly FolderField _switch2Field;
		private readonly ConcurrentQueue<(SetupMessageType Type, string Text)> _messages = [];

		private bool _isRunning;
		private int _messageCount;
		private SetupStep? _step;
		private ListViewItem? _stepItem;

		public MainForm(SetupOptions options)
		{
			InitializeComponent();

			BackgroundImage = BuildSetupGUI.BackgroundImage.Create(BackColor, DeviceDpi);
			DoubleBuffered = true;

			_options = options;
			_rootField = new FolderField(rootTextBox, rootStatusLabel, GameVersion.Switch);
			_switch2Field = new FolderField(switch2TextBox, switch2StatusLabel, GameVersion.Switch2);

			_rootField.Changed += UpdateControls;
			_switch2Field.Changed += Switch2Field_Changed;

			var settings = SetupSettings.Load();

			rootTextBox.Text = options.Directories.Root != "" ? options.Directories.Root : settings.Root;
			switch2TextBox.Text = options.Directories.Switch2Root ?? settings.Switch2Root;
			streamlineCheckBox.Checked = options.IsStreamlineEnabled && settings.IsStreamlineEnabled;
			fidelityFXCheckBox.Checked = options.IsFidelityFXEnabled && settings.IsFidelityFXEnabled;
			shortcutsCheckBox.Checked = options.AreShortcutsEnabled && settings.AreShortcutsEnabled;

			ResetSteps("");
			UpdateControls();
			UpdateLogButton();
		}

		private void UpdateControls()
		{
			rootTextBox.ReadOnly = _isRunning;
			browseButton.Enabled = !_isRunning;
			switch2TextBox.ReadOnly = _isRunning;
			switch2BrowseButton.Enabled = !_isRunning;
			streamlineCheckBox.Enabled = !_isRunning;
			fidelityFXCheckBox.Enabled = !_isRunning;
			shortcutsCheckBox.Enabled = !_isRunning;
			startButton.Enabled = !_isRunning && _rootField.IsValid && (_switch2Field.IsEmpty || _switch2Field.IsValid);
		}

		private void UpdateLogButton()
		{
			logButton.Text = $"{(logPanel.Visible ? '▾' : '▸')} Log{(_messageCount > 0 ? $" ({_messageCount})" : "")}";
		}

		private void SetLogVisible(bool isVisible)
		{
			if (logPanel.Visible == isVisible)
			{
				return;
			}

			var height = isVisible ? logPanel.Height : -logPanel.Height;
			var windowHeight = Height + height;

			SuspendLayout();

			logPanel.Visible = isVisible;
			MinimumSize = new Size(MinimumSize.Width, MinimumSize.Height + height);

			if (WindowState == FormWindowState.Normal)
			{
				Height = windowHeight;
			}

			ResumeLayout();
			UpdateLogButton();
		}

		private void logButton_Click(object sender, EventArgs e)
		{
			SetLogVisible(!logPanel.Visible);
		}

		private void Switch2Field_Changed()
		{
			ResetSteps("");
			UpdateControls();
		}

		private void streamlineCheckBox_CheckedChanged(object sender, EventArgs e)
		{
			ResetSteps("");
		}

		private void fidelityFXCheckBox_CheckedChanged(object sender, EventArgs e)
		{
			ResetSteps("");
		}

		private void shortcutsCheckBox_CheckedChanged(object sender, EventArgs e)
		{
			ResetSteps("");
		}

		private void SaveSettings()
		{
			new SetupSettings(_rootField.Folder, streamlineCheckBox.Checked, fidelityFXCheckBox.Checked, shortcutsCheckBox.Checked, _switch2Field.Folder).Save();
		}

		private bool IsStepEnabled(StepInfo step)
		{
			return (step != SetupOptions.StreamlineStep || streamlineCheckBox.Checked) && (step != SetupOptions.FidelityFXStep || fidelityFXCheckBox.Checked) && (step != SetupOptions.ShortcutsStep || shortcutsCheckBox.Checked) && ((step != SetupOptions.Switch2MenusStep && step != SetupOptions.Switch2MoviesStep) || !_switch2Field.IsEmpty);
		}

		private void ResetSteps(string status)
		{
			stepsListView.BeginUpdate();
			stepsListView.Items.Clear();

			foreach (var step in _options.Steps.Where(IsStepEnabled))
			{
				stepsListView.Items.Add(new ListViewItem([step.Title, status]) { Tag = step });
			}

			stepsListView.EndUpdate();
		}

		private ListViewItem? FindStepItem(StepInfo step)
		{
			return stepsListView.Items.Cast<ListViewItem>().FirstOrDefault(item => (StepInfo)item.Tag! == step);
		}

		private void browseButton_Click(object sender, EventArgs e)
		{
			BrowseFolder(rootTextBox);
		}

		private void switch2BrowseButton_Click(object sender, EventArgs e)
		{
			BrowseFolder(switch2TextBox);
		}

		private void BrowseFolder(TextBox textBox)
		{
			folderBrowserDialog.SelectedPath = textBox.Text;

			if (folderBrowserDialog.ShowDialog(this) == DialogResult.OK)
			{
				textBox.Text = folderBrowserDialog.SelectedPath;
			}
		}

		private async void startButton_Click(object sender, EventArgs e)
		{
			_isRunning = true;

			SaveSettings();

			logTextBox.Clear();
			_messageCount = 0;
			progressBar.Value = 0;

			ResetSteps("Waiting");
			UpdateControls();
			UpdateLogButton();
			updateTimer.Start();

			var isSuccess = await RunSteps(_rootField.Folder, _switch2Field.Folder);

			updateTimer.Stop();
			ShowMessages();

			_isRunning = false;

			activityLabel.Text = isSuccess ? "Finished" : "Failed, see the log";

			UpdateControls();

			if (isSuccess)
			{
				Process.Start(new ProcessStartInfo(Path.GetFullPath(_options.Directories.Game)) { UseShellExecute = true });
				Close();
			}
		}

		private async Task<bool> RunSteps(string rootDir, string switch2Dir)
		{
			try
			{
				activityLabel.Text = "Opening the game files";

				using var context = await Task.Run(() => new SetupContext(_options.Directories with { Root = rootDir, Switch2Root = switch2Dir != "" ? switch2Dir : null }, AddMessage));

				var steps = _options.Steps.Select(step => (IsStepEnabled(step) ? step : step.TurnedOffStep!).Create(context)).ToArray();

				if (await Task.Run(() => steps.Count(step => !step.Prepare())) > 0)
				{
					ResetSteps("");

					return false;
				}

				for (int i = 0; i < steps.Length; ++i)
				{
					var step = steps[i];

					_step = step;
					_stepItem = FindStepItem(_options.Steps[i]);

					if (_stepItem != null)
					{
						stepsListView.EnsureVisible(Math.Min(_stepItem.Index + 1, stepsListView.Items.Count - 1));
						stepsListView.EnsureVisible(_stepItem.Index);
					}

					ShowProgress();

					var isStepSuccess = await Task.Run(step.Run);

					ShowProgress();

					if (_stepItem != null)
					{
						_stepItem.SubItems[1].Text = isStepSuccess ? "Done" : "Failed";
					}

					_step = null;

					if (!isStepSuccess)
					{
						for (int j = i + 1; j < _options.Steps.Count; ++j)
						{
							if (FindStepItem(_options.Steps[j]) is { } item)
							{
								item.SubItems[1].Text = "Skipped";
							}
						}

						return false;
					}
				}
			}
			catch (Exception e)
			{
				AddMessage(SetupMessageType.Error, e.Message);

				ResetSteps("");

				return false;
			}

			return true;
		}

		private void updateTimer_Tick(object sender, EventArgs e)
		{
			ShowProgress();
			ShowMessages();
		}

		private void ShowProgress()
		{
			if (_step == null)
			{
				return;
			}

			var (activity, completedCount, totalCount, unit) = _step.Progress;

			if (_stepItem != null)
			{
				_stepItem.SubItems[1].Text = totalCount > 0 ? $"{activity}: {(long)completedCount * 100 / totalCount}%" : activity;
			}

			activityLabel.Text = totalCount > 0 ? $"{activity}: {completedCount} of {totalCount} {unit}".TrimEnd() : activity;

			progressBar.Maximum = Math.Max(totalCount, 1);
			progressBar.Value = Math.Min(completedCount, progressBar.Maximum);
		}

		private void AddMessage(SetupMessageType type, string text)
		{
			if (type != SetupMessageType.Info)
			{
				_messages.Enqueue((type, text));
			}
		}

		private void logTextBox_LinkClicked(object sender, LinkClickedEventArgs e)
		{
			Process.Start(new ProcessStartInfo(e.LinkText!) { UseShellExecute = true });
		}

		private void ShowMessages()
		{
			while (_messages.TryDequeue(out var message))
			{
				logTextBox.SelectionStart = logTextBox.TextLength;
				logTextBox.SelectionColor = message.Type == SetupMessageType.Error ? Color.Firebrick : Color.DarkGoldenrod;
				logTextBox.AppendText($"{message.Text}{Environment.NewLine}");
				logTextBox.ScrollToCaret();

				++_messageCount;

				UpdateLogButton();

				if (message.Type == SetupMessageType.Error)
				{
					SetLogVisible(true);
				}
			}
		}

		protected override void OnFormClosed(FormClosedEventArgs e)
		{
			SaveSettings();

			base.OnFormClosed(e);
		}

		private void MainForm_FormClosing(object sender, FormClosingEventArgs e)
		{
			if (_isRunning && e.CloseReason == CloseReason.UserClosing)
			{
				e.Cancel = MessageBox.Show(this, "The setup is still running. The game may not work until it has finished once. Close anyway?", Text, MessageBoxButtons.YesNo, MessageBoxIcon.Warning) != DialogResult.Yes;
			}
		}
	}
}

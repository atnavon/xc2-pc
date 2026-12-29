namespace BuildSetupGUI
{
	partial class MainForm
	{
		private System.ComponentModel.IContainer components = null!;

		protected override void Dispose(bool disposing)
		{
			if (disposing && (components != null))
			{
				components.Dispose();
			}

			base.Dispose(disposing);
		}

		#region Windows Form Designer generated code

		private void InitializeComponent()
		{
			components = new System.ComponentModel.Container();
			mainPanel = new Panel();
			rootLabel = new Label();
			rootTextBox = new TextBox();
			rootStatusLabel = new Label();
			browseButton = new Button();
			streamlineCheckBox = new CheckBox();
			fidelityFXCheckBox = new CheckBox();
			shortcutsCheckBox = new CheckBox();
			stepsListView = new ListView();
			stepColumn = new ColumnHeader();
			statusColumn = new ColumnHeader();
			activityLabel = new Label();
			progressBar = new ProgressBar();
			logButton = new Button();
			logPanel = new Panel();
			logTextBox = new RichTextBox();
			bottomPanel = new Panel();
			startButton = new Button();
			folderBrowserDialog = new FolderBrowserDialog();
			updateTimer = new System.Windows.Forms.Timer(components);
			mainPanel.SuspendLayout();
			logPanel.SuspendLayout();
			bottomPanel.SuspendLayout();
			SuspendLayout();
			mainPanel.Controls.Add(rootLabel);
			mainPanel.Controls.Add(rootTextBox);
			mainPanel.Controls.Add(rootStatusLabel);
			mainPanel.Controls.Add(browseButton);
			mainPanel.Controls.Add(streamlineCheckBox);
			mainPanel.Controls.Add(fidelityFXCheckBox);
			mainPanel.Controls.Add(shortcutsCheckBox);
			mainPanel.Controls.Add(stepsListView);
			mainPanel.Controls.Add(activityLabel);
			mainPanel.Controls.Add(progressBar);
			mainPanel.Controls.Add(logButton);
			mainPanel.Dock = DockStyle.Fill;
			mainPanel.Location = new Point(0, 0);
			mainPanel.BackColor = Color.Transparent;
			mainPanel.Name = "mainPanel";
			mainPanel.Size = new Size(640, 365);
			mainPanel.TabIndex = 0;
			rootLabel.AutoSize = true;
			rootLabel.Location = new Point(12, 15);
			rootLabel.Name = "rootLabel";
			rootLabel.Size = new Size(70, 15);
			rootLabel.TabIndex = 0;
			rootLabel.Text = "Game files";
			rootTextBox.Anchor = AnchorStyles.Top | AnchorStyles.Left | AnchorStyles.Right;
			rootTextBox.Location = new Point(100, 12);
			rootTextBox.Name = "rootTextBox";
			rootTextBox.Size = new Size(437, 23);
			rootTextBox.TabIndex = 1;
			rootStatusLabel.AutoSize = true;
			rootStatusLabel.Font = new Font("Segoe UI", 9F, FontStyle.Bold);
			rootStatusLabel.Location = new Point(97, 38);
			rootStatusLabel.Name = "rootStatusLabel";
			rootStatusLabel.Size = new Size(62, 15);
			browseButton.Anchor = AnchorStyles.Top | AnchorStyles.Right;
			browseButton.Location = new Point(543, 11);
			browseButton.Name = "browseButton";
			browseButton.Size = new Size(85, 25);
			browseButton.TabIndex = 2;
			browseButton.Text = "Browse...";
			browseButton.UseVisualStyleBackColor = true;
			browseButton.Click += browseButton_Click;
			streamlineCheckBox.AutoSize = true;
			streamlineCheckBox.Checked = true;
			streamlineCheckBox.CheckState = CheckState.Checked;
			streamlineCheckBox.Location = new Point(100, 67);
			streamlineCheckBox.Name = "streamlineCheckBox";
			streamlineCheckBox.Size = new Size(260, 19);
			streamlineCheckBox.TabIndex = 8;
			streamlineCheckBox.Text = "Enable DLSS";
			streamlineCheckBox.UseVisualStyleBackColor = true;
			streamlineCheckBox.CheckedChanged += streamlineCheckBox_CheckedChanged;
			fidelityFXCheckBox.AutoSize = true;
			fidelityFXCheckBox.Checked = true;
			fidelityFXCheckBox.CheckState = CheckState.Checked;
			fidelityFXCheckBox.Location = new Point(200, 67);
			fidelityFXCheckBox.Name = "fidelityFXCheckBox";
			fidelityFXCheckBox.Size = new Size(260, 19);
			fidelityFXCheckBox.TabIndex = 9;
			fidelityFXCheckBox.Text = "Enable FSR";
			fidelityFXCheckBox.UseVisualStyleBackColor = true;
			fidelityFXCheckBox.CheckedChanged += fidelityFXCheckBox_CheckedChanged;
			shortcutsCheckBox.AutoSize = true;
			shortcutsCheckBox.Checked = true;
			shortcutsCheckBox.CheckState = CheckState.Checked;
			shortcutsCheckBox.Location = new Point(290, 67);
			shortcutsCheckBox.Name = "shortcutsCheckBox";
			shortcutsCheckBox.Size = new Size(260, 19);
			shortcutsCheckBox.TabIndex = 10;
			shortcutsCheckBox.Text = "Create Desktop and Start Menu shortcuts";
			shortcutsCheckBox.UseVisualStyleBackColor = true;
			shortcutsCheckBox.CheckedChanged += shortcutsCheckBox_CheckedChanged;
			stepsListView.Anchor = AnchorStyles.Top | AnchorStyles.Bottom | AnchorStyles.Left | AnchorStyles.Right;
			stepsListView.Columns.AddRange(new ColumnHeader[] { stepColumn, statusColumn });
			stepsListView.FullRowSelect = true;
			stepsListView.HeaderStyle = ColumnHeaderStyle.Nonclickable;
			stepsListView.Location = new Point(12, 97);
			stepsListView.MultiSelect = false;
			stepsListView.Name = "stepsListView";
			stepsListView.Size = new Size(616, 175);
			stepsListView.TabIndex = 11;
			stepsListView.UseCompatibleStateImageBehavior = false;
			stepsListView.View = View.Details;
			stepColumn.Text = "Step";
			stepColumn.Width = 300;
			statusColumn.Text = "Status";
			statusColumn.Width = 286;
			activityLabel.Anchor = AnchorStyles.Bottom | AnchorStyles.Left;
			activityLabel.AutoSize = true;
			activityLabel.Location = new Point(12, 281);
			activityLabel.Name = "activityLabel";
			activityLabel.Size = new Size(39, 15);
			activityLabel.TabIndex = 12;
			activityLabel.Text = "Ready";
			progressBar.Anchor = AnchorStyles.Bottom | AnchorStyles.Left | AnchorStyles.Right;
			progressBar.Location = new Point(12, 301);
			progressBar.Name = "progressBar";
			progressBar.Size = new Size(616, 23);
			progressBar.TabIndex = 13;
			logButton.Anchor = AnchorStyles.Bottom | AnchorStyles.Left;
			logButton.Location = new Point(12, 334);
			logButton.Name = "logButton";
			logButton.Size = new Size(85, 25);
			logButton.TabIndex = 14;
			logButton.Text = "Log";
			logButton.UseVisualStyleBackColor = true;
			logButton.Click += logButton_Click;
			logPanel.Controls.Add(logTextBox);
			logPanel.Dock = DockStyle.Bottom;
			logPanel.Location = new Point(0, 215);
			logPanel.BackColor = Color.Transparent;
			logPanel.Name = "logPanel";
			logPanel.Size = new Size(640, 150);
			logPanel.TabIndex = 1;
			logPanel.Visible = false;
			logTextBox.Anchor = AnchorStyles.Top | AnchorStyles.Bottom | AnchorStyles.Left | AnchorStyles.Right;
			logTextBox.BackColor = SystemColors.Window;
			logTextBox.Location = new Point(12, 3);
			logTextBox.Name = "logTextBox";
			logTextBox.ReadOnly = true;
			logTextBox.Size = new Size(616, 144);
			logTextBox.TabIndex = 0;
			logTextBox.Text = "";
			logTextBox.LinkClicked += logTextBox_LinkClicked;
			bottomPanel.Controls.Add(startButton);
			bottomPanel.Dock = DockStyle.Bottom;
			bottomPanel.Location = new Point(0, 365);
			bottomPanel.BackColor = Color.Transparent;
			bottomPanel.Name = "bottomPanel";
			bottomPanel.Size = new Size(640, 46);
			bottomPanel.TabIndex = 2;
			startButton.Anchor = AnchorStyles.Bottom | AnchorStyles.Right;
			startButton.Location = new Point(528, 5);
			startButton.Name = "startButton";
			startButton.Size = new Size(100, 30);
			startButton.TabIndex = 1;
			startButton.Text = "Start";
			startButton.UseVisualStyleBackColor = true;
			startButton.Click += startButton_Click;
			updateTimer.Tick += updateTimer_Tick;
			AcceptButton = startButton;
			AutoScaleDimensions = new SizeF(7F, 15F);
			AutoScaleMode = AutoScaleMode.Font;
			ClientSize = new Size(640, 411);
			Controls.Add(mainPanel);
			Controls.Add(logPanel);
			Controls.Add(bottomPanel);
			MinimumSize = new Size(560, 406);
			Name = "MainForm";
			StartPosition = FormStartPosition.CenterScreen;
			Text = "Xenoblade Chronicles 2 PC Setup";
			FormClosing += MainForm_FormClosing;
			mainPanel.ResumeLayout(false);
			mainPanel.PerformLayout();
			logPanel.ResumeLayout(false);
			bottomPanel.ResumeLayout(false);
			ResumeLayout(false);
		}

		#endregion

		private Panel mainPanel;
		private Label rootLabel;
		private TextBox rootTextBox;
		private Label rootStatusLabel;
		private Button browseButton;
		private CheckBox streamlineCheckBox;
		private CheckBox fidelityFXCheckBox;
		private CheckBox shortcutsCheckBox;
		private ListView stepsListView;
		private ColumnHeader stepColumn;
		private ColumnHeader statusColumn;
		private Label activityLabel;
		private ProgressBar progressBar;
		private Button logButton;
		private Panel logPanel;
		private RichTextBox logTextBox;
		private Panel bottomPanel;
		private Button startButton;
		private FolderBrowserDialog folderBrowserDialog;
		private System.Windows.Forms.Timer updateTimer;
	}
}

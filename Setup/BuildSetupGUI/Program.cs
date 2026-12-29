using BuildSetup;
using System.Diagnostics;
using System.Runtime.InteropServices;

namespace BuildSetupGUI
{
	internal static class Program
	{
		private const int ATTACH_PARENT_PROCESS = -1;

		private static readonly Lock _consoleLock = new();

		[DllImport("kernel32.dll")]
		[return: MarshalAs(UnmanagedType.Bool)]
		private static extern bool AttachConsole(int processId);

		[STAThread]
		private static int Main(string[] args)
		{
			var options = SetupOptions.Parse(args);

			if (options == null || options.IsConsole)
			{
				AttachConsole(ATTACH_PARENT_PROCESS);

				if (options == null)
				{
					Console.WriteLine(SetupOptions.Usage);

					return 1;
				}

				return RunInConsole(options) ? 0 : 1;
			}

			ApplicationConfiguration.Initialize();
			Application.Run(new MainForm(options));

			return 0;
		}

		private static bool RunInConsole(SetupOptions options)
		{
			try
			{
				using var context = new SetupContext(options.Directories, WriteMessage);

				var stepInfos = options.Steps.Where(step => step.Version == null || step.Version == context.Version).Select(step => options.IsStepEnabled(step) ? step : step.TurnedOffStep!).ToArray();
				var steps = stepInfos.Select(step => step.Create(context)).ToArray();

				if (steps.Count(step => !step.Prepare()) > 0)
				{
					return false;
				}

				foreach (var (stepInfo, step) in stepInfos.Zip(steps))
				{
					var stopwatch = Stopwatch.StartNew();

					WriteMessage(SetupMessageType.Info, $"{stepInfo.Title}...");

					var isStepSuccess = step.Run();

					WriteMessage(SetupMessageType.Info, $"{(isStepSuccess ? "Done" : "Failed")} after {stopwatch.Elapsed.TotalSeconds:F0} s");

					if (!isStepSuccess)
					{
						return false;
					}
				}
			}
			catch (Exception e)
			{
				WriteMessage(SetupMessageType.Error, e.Message);

				return false;
			}

			return true;
		}

		private static void WriteMessage(SetupMessageType type, string text)
		{
			lock (_consoleLock)
			{
				if (type != SetupMessageType.Info)
				{
					Console.ForegroundColor = type == SetupMessageType.Error ? ConsoleColor.Red : ConsoleColor.Yellow;
				}

				Console.WriteLine(text);
				Console.ResetColor();
			}
		}
	}
}

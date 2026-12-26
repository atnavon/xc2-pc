namespace BuildSetup
{
	public record SetupProgress(string Activity, int CompletedCount, int TotalCount, string Unit = "");

	public abstract class SetupStep(SetupContext context)
	{
		private int _errorCount;

		protected SetupContext Context { get; } = context;
		protected int ErrorCount => _errorCount;

		public abstract SetupProgress Progress { get; }

		protected virtual void CheckRequirements()
		{
		}

		protected abstract void Execute();

		public bool Prepare()
		{
			return Run(CheckRequirements);
		}

		public bool Run()
		{
			return Run(Execute);
		}

		private bool Run(Action action)
		{
			try
			{
				action();
			}
			catch (AggregateException e)
			{
				foreach (var innerException in e.Flatten().InnerExceptions)
				{
					ReportError(innerException.Message);
				}
			}
			catch (Exception e)
			{
				ReportError(e.Message);
			}

			return _errorCount == 0;
		}

		protected void ReportError(string text)
		{
			Interlocked.Increment(ref _errorCount);
			Context.Log(SetupMessageType.Error, text);
		}
	}
}

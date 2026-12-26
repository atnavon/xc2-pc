using System.Collections.Concurrent;

namespace BuildSetup
{
	public class TaskRunner
	{
		private ConcurrentBag<Task> _tasks = [];
		private bool _async = true;

		public TaskRunner(bool async = true)
		{
			_async = async;
		}

		public void Run(Action action)
		{
			if (_async)
			{
				_tasks.Add(Task.Run(action));
			}
			else
			{
				action();
			}
		}

		public void Wait()
		{
			if (_async)
			{
				Task.WaitAll(_tasks.ToArray());

				_tasks.Clear();
			}
		}
	}
}

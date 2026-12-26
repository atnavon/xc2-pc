using System.Security.Cryptography;

namespace BuildSetup
{
	public record DownloadFile(string Url, string Hash);

	public static class Download
	{
		private const int BUFFER_SIZE = 1 << 20;

		private static readonly HttpClient _client = new() { Timeout = TimeSpan.FromMinutes(1) };

		public static byte[] Get(DownloadFile file, Action<long, long>? setProgress = null)
		{
			var data = Get(file.Url, setProgress);

			if (Convert.ToHexString(SHA256.HashData(data)) != file.Hash)
			{
				throw new InvalidDataException($"{file.Url} is not the expected file");
			}

			return data;
		}

		private static byte[] Get(string url, Action<long, long>? setProgress)
		{
			using var response = _client.Send(new HttpRequestMessage(HttpMethod.Get, url), HttpCompletionOption.ResponseHeadersRead);

			if (!response.IsSuccessStatusCode)
			{
				throw new HttpRequestException($"{url} could not be downloaded: {(int)response.StatusCode} {response.ReasonPhrase}");
			}

			using var stream = response.Content.ReadAsStream();

			var totalSize = response.Content.Headers.ContentLength ?? 0;
			var output = new MemoryStream((int)totalSize);
			var buffer = new byte[BUFFER_SIZE];

			while (true)
			{
				var size = stream.Read(buffer);

				if (size == 0)
				{
					return output.ToArray();
				}

				output.Write(buffer, 0, size);
				setProgress?.Invoke(output.Length, totalSize);
			}
		}
	}
}

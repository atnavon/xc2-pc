using System.Text;

namespace BuildSetup
{
	internal static class BdatTextSheet
	{
		private const string STYLE_MEMBER = "style";
		private const string TEXT_MEMBER = "name";
		private const int FIRST_ROW_ID = 1;

		private static readonly BdatMember[] _members =
		[
			new(STYLE_MEMBER, BdatMemberType.Value, BdatValueType.UInt16),
			new(TEXT_MEMBER, BdatMemberType.Value, BdatValueType.String),
		];

		public static BdatTable Create(string name, (int Style, string Text)[] rows)
		{
			var table = new BdatTable(new BdatSheet(name, _members), FIRST_ROW_ID);

			foreach (var (style, text) in rows)
			{
				table.AddRow();
				table.SetInteger(table.LastRowId, STYLE_MEMBER, style);
				table.SetString(table.LastRowId, TEXT_MEMBER, Utils.StringEncoding.GetString(Encoding.UTF8.GetBytes(text)));
			}

			return table;
		}
	}
}
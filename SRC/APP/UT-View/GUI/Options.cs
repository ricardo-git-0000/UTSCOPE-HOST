using System;
using System.Collections.Generic;
using System.Drawing;
using System.Linq;
using System.Text;
using System.Threading.Tasks;

namespace UTView.GUI
{
	class Options
	{
		#region Data Types

		public struct T_GUIOptions
		{
			public Color color;
			public Int32 pen_width;
		}

		#endregion Data Types

		#region Fields

		private T_GUIOptions[] sw_gate = null;
		private T_GUIOptions[] hw_gate = null;
		private T_GUIOptions ascan;

		#endregion Fields

		#region Properties

		#endregion Properties

	}
}

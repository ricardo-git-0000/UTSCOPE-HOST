using UTSCOPE_Wrapper;
using UTGraph;
using System;
using System.Collections.Generic;
using System.Linq;
using System.Text;
using System.Threading.Tasks;
using System.Windows.Forms;
using UTView.TOOLS;
using System.Drawing;

namespace UTView.IMAGE
{
    public class C_ListPaint
    {
		#region Fields

		private List<C_Paint> paint_ = new List<C_Paint>();
		XMLConfiguration xml_ = null;

		#endregion Fields

		#region Properties

		#endregion Properties

		#region Public Methods

		// -----------------------------------------------------------------------------
		/**

        */
		// -----------------------------------------------------------------------------
		public C_ListPaint()
        {
		}
		// -----------------------------------------------------------------------------
		/**

		*/
		// -----------------------------------------------------------------------------
		public void Add(C_Paint paint)
		{
			paint_.Add(paint);
		}
		// -----------------------------------------------------------------------------
		/**

		*/
		// -----------------------------------------------------------------------------
		public bool EndAcquisition()
		{
		bool result = true;

			foreach (C_Paint paint in paint_) result = result ? paint.EndAcquisition : false;
			return result;
		}
		// -----------------------------------------------------------------------------
		/**

		*/
		// -----------------------------------------------------------------------------
		public void Reset()
		{
			foreach (C_Paint paint in paint_) paint.Reset();
		}
		// -----------------------------------------------------------------------------
		/**

        */
		// -----------------------------------------------------------------------------
		public void Clear()
		{
			foreach (C_Paint paint in paint_) paint.Clear();
		}

		// -----------------------------------------------------------------------------
		/**

		*/
		// -----------------------------------------------------------------------------
		public Int32 Update()
        {
		Int32 result;

			foreach (C_Paint paint in paint_)
			{ 
				if ((result = paint.Update()) < 0) return -1;
			}
			return 0;
        }
		// -----------------------------------------------------------------------------
		/**

        */
		// -----------------------------------------------------------------------------
		public Int32 Paint()
        {
			Int32 result;

			foreach (C_Paint paint in paint_)
			{
				if ((result = paint.Paint()) < 0) return -1;
			}
			return 0;
        }

		#endregion public Methods
	}
}

using System;
using System.Collections.Generic;
using System.Drawing;
using System.Linq;
using System.Text;
using System.Threading.Tasks;
using System.Windows.Forms;

namespace UTView.TOOLS
{
	#region Data Types

	public interface I_ControlLine 
	{
		//void Start(Int32 data);// { set; } 		
		Int32 Top { set; get; }
		Int32 Bottom { set; get; }
		Int32 Left { set; get; }
		Int32 Right { set; get; }
		Int32 Height { set; get; }
		List<Control> Line { set; get; }
	}
	public struct T_ControlLine : I_ControlLine
	{
		Int32 I_ControlLine.Top { set => top = value; get => top; }
		Int32 I_ControlLine.Bottom { set => bottom = value; get => bottom; }
		Int32 I_ControlLine.Left { set => left = value; get => left; }
		Int32 I_ControlLine.Right { set => right = value; get => right; }
		Int32 I_ControlLine.Height { set => height = value; get => height; }
		List<Control> I_ControlLine.Line { set => line = value; get => line; }

		public Int32 top;
		public Int32 bottom;
		public Int32 left;
		public Int32 right;
		public Int32 height;
		public List<Control> line;
	};

	#endregion Data Types

	public enum ProgressBarDisplayText
	{
		Percentage,
		CustomText
	}

	internal class CustomProgressBar : ProgressBar
	{
		//Property to set to decide whether to print a % or Text
		public ProgressBarDisplayText DisplayStyle { get; set; }

		//Property to hold the custom text
		public String CustomText { get; set; }

		public CustomProgressBar()
		{
			// Modify the ControlStyles flags
			//http://msdn.microsoft.com/en-us/library/system.windows.forms.controlstyles.aspx
			SetStyle(ControlStyles.UserPaint | ControlStyles.AllPaintingInWmPaint, true);
		}

		protected override void OnPaint(PaintEventArgs e)
		{
			Rectangle rect = ClientRectangle;
			Graphics g = e.Graphics;

			ProgressBarRenderer.DrawHorizontalBar(g, rect);
			rect.Inflate(-3, -3);
			if (Value > 0)
			{
				// As we doing this ourselves we need to draw the chunks on the progress bar
				Rectangle clip = new Rectangle(rect.X, rect.Y, (int)Math.Round(((float)Value / Maximum) * rect.Width), rect.Height);
				ProgressBarRenderer.DrawHorizontalChunks(g, clip);
			}

			// Set the Display text (Either a % amount or our custom text
			string text = DisplayStyle == ProgressBarDisplayText.Percentage ? ((float)Value * 100 / (float)Maximum).ToString("N0") + " %" : CustomText;


			//using (Font f = new Font(FontFamily.GenericSerif, 10))
			using (Font f = new Font("Microsoft Sans Serif", 8, FontStyle.Bold))
			{
				SizeF len = g.MeasureString(text, f);
				// Calculate the location of the text (the middle of progress bar)
				// Point location = new Point(Convert.ToInt32((rect.Width / 2) - (len.Width / 2)), Convert.ToInt32((rect.Height / 2) - (len.Height / 2)));
				Point location = new Point(Convert.ToInt32((Width / 2) - len.Width / 2), Convert.ToInt32((Height / 2) - len.Height / 2));
				// The commented-out code will centre the text into the highlighted area only. This will centre the text regardless of the highlighted area.
				// Draw the custom text
				g.DrawString(text, f, Brushes.Black, location);
			}
		}
	}

	public class TabControlUtils
	{
		private TabControl _tabControl;
		private List<KeyValuePair<TabPage, int>> _pagesIndexed;
		public TabControlUtils(TabControl tabControl)
		{
			_tabControl = tabControl;
			_pagesIndexed = new List<KeyValuePair<TabPage, int>>();

			for (int i = 0; i < tabControl.TabPages.Count; i++)
			{
				_pagesIndexed.Add(new KeyValuePair<TabPage, int>(tabControl.TabPages[i], i));
			}
		}

		public void HideAllPages()
		{
			for (int i = 0; i < _pagesIndexed.Count; i++)
			{
				_tabControl.TabPages.Remove(_pagesIndexed[i].Key);
			}
		}

		public void ShowAllPages()
		{
			for (int i = 0; i < _pagesIndexed.Count; i++)
			{
				_tabControl.TabPages.Add(_pagesIndexed[i].Key);
			}
		}

		public void HidePage(TabPage tabpage)
		{
			if (!_tabControl.TabPages.Contains(tabpage)) return;
			_tabControl.TabPages.Remove(tabpage);
		}

		public void ShowPage(TabPage tabpage)
		{
			KeyValuePair<TabPage, int> tab_page;

			if (_tabControl.TabPages.Contains(tabpage)) return;
			InsertTabPage(GetTabPage(tabpage).Key, GetTabPage(tabpage).Value);
		}

		private void InsertTabPage(TabPage tabpage, int index)
		{
			if (tabpage == null) return;
			if (index < 0) index = 0;
			if (index > _tabControl.TabCount) index = _tabControl.TabCount;
			_tabControl.TabPages.Add(tabpage);
			if (index < _tabControl.TabCount - 1)
				do
				{
					SwapTabPages(tabpage, (_tabControl.TabPages[_tabControl.TabPages.IndexOf(tabpage) - 1]));
				}
				while (_tabControl.TabPages.IndexOf(tabpage) != index);
			_tabControl.SelectedTab = tabpage;
		}

		private void SwapTabPages(TabPage tabpage1, TabPage tabpage2)
		{
			if (_tabControl.TabPages.Contains(tabpage1) == false || _tabControl.TabPages.Contains(tabpage2) == false)
				throw new ArgumentException("TabPages must be in the TabControls TabPageCollection.");

			int Index1 = _tabControl.TabPages.IndexOf(tabpage1);
			int Index2 = _tabControl.TabPages.IndexOf(tabpage2);
			_tabControl.TabPages[Index1] = tabpage2;
			_tabControl.TabPages[Index2] = tabpage1;
		}

		private KeyValuePair<TabPage, int> GetTabPage(TabPage tabpage)
		{
			var list = _pagesIndexed.Where(p => p.Key == tabpage);
			if (list.ToList().Count > 0)
				return _pagesIndexed.Where(p => p.Key == tabpage).First();
			else return new KeyValuePair<TabPage, int>();
		}
	}

	public class Utils
	{
		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		//public void AlignHorizontalCenterControls(Control control)
		//{
		//	Int32 i, offset, left, last_right, total_width;
		//	List<I_ControlLine> controls = new List<I_ControlLine>();
		//	bool flag;

		//	foreach (Control item in control.Controls)
		//	{
		//		if (item.Name.Contains(TOOLS.Constants.gui_ALIGN_HORIZONTAL))
		//		{
		//			if (controls.Count == 0)
		//			{
		//				controls.Add(new T_ControlLine { start = item.Left, end = item.Right, line = new List<Control>() });
		//				controls.Last().Line.Add(item);
		//			}
		//			else
		//			{
		//				for (i = 0, flag = false; !flag && i < controls.Count; i++)
		//				{
		//					if (item.Left >= controls[i].Start && item.Left <= controls[i].End ||
		//						 item.Right >= controls[i].Start && item.Right <= controls[i].End)
		//					{
		//						flag = true;
		//						controls[i].Line.Add(item);
		//						controls[i].Start = controls[i].Start < item.Left ? controls[i].Start : item.Left;
		//						controls[i].End = controls[i].End > item.Right ? controls[i].End : item.Right;
		//					}
		//				}
		//				if (!flag)
		//				{
		//					controls.Add(new T_ControlLine { start = item.Left, end = item.Right, line = new List<Control>() });
		//					controls.Last().Line.Add(item);
		//				}
		//			}
		//		}
		//	}
		//	if (controls.Count > 0)
		//	{
		//		total_width = 0;
		//		foreach (T_ControlLine item in controls) total_width += (item.end - item.start);
		//		offset = Convert.ToInt32((control.DisplayRectangle.Width - total_width) / (controls.Count + 1));

		//		last_right = left = control.DisplayRectangle.Left;
		//		foreach (T_ControlLine ctr_line in controls)
		//		{
		//			foreach (Control ctr in ctr_line.line)
		//			{
		//				ctr.Left = left + offset;
		//				last_right = last_right > ctr.Bottom ? last_right : ctr.Bottom;
		//			}
		//			left = last_right;
		//		}
		//	}
		//}
		public void AlignHorizontalCenterControls(Control control)
		{
			Int32 offset, last_right, total_width, n_controls = 0;

			foreach (Control item in control.Controls) if (item.Name.Contains(TOOLS.Constants.gui_ALIGN_HORIZONTAL)) n_controls++;
			if (n_controls > 0)
			{
				total_width = 0;
				foreach (Control item in control.Controls) if (item.Name.Contains(TOOLS.Constants.gui_ALIGN_HORIZONTAL)) total_width += item.Width;
				offset = Convert.ToInt32((control.Width - total_width) / (n_controls + 1));

				last_right = 0;
				foreach (Control item in control.Controls)
				{
					if (item.Name.Contains(TOOLS.Constants.gui_ALIGN_HORIZONTAL))
					{
						item.Left = last_right + offset;
						last_right = item.Right;
					}
				}
			}
		}
		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		public void AlignVerticalCenterControls(Control control)
		{
			Int32 offset, last_bottom, total_height, n_controls = 0;

			foreach (Control item in control.Controls) if (item.Name.Contains(TOOLS.Constants.gui_ALIGN_VERTICAL)) n_controls++;
			if (n_controls > 0)
			{
				total_height = 0;
				foreach (Control item in control.Controls) if (item.Name.Contains(TOOLS.Constants.gui_ALIGN_VERTICAL)) total_height += item.Height;
				offset = Convert.ToInt32((control.DisplayRectangle.Height - total_height) / (n_controls + 1));

				last_bottom = control.DisplayRectangle.Top;
				foreach (Control item in control.Controls)
				{
					if (item.Name.Contains(TOOLS.Constants.gui_ALIGN_VERTICAL))
					{
						item.Top = last_bottom + offset;
						last_bottom = item.Bottom;
					}
				}
			}
		}
		//public void AlignVerticalCenterControls(Control control)
		//{
		//	Int32 i, offset, top, last_bottom, total_height;
		//	List<I_ControlLine> controls = new List<I_ControlLine>();
		//	bool flag;

		//	foreach (Control item in control.Controls)
		//	{
		//		if (item.Name.Contains(TOOLS.Constants.gui_ALIGN_VERTICAL))
		//		{
		//			if (controls.Count == 0)
		//			{
		//				controls.Add(new T_ControlLine { start = item.Top, end = item.Bottom, line = new List<Control>() });
		//				controls.Last().Line.Add(item);
		//			}
		//			else
		//			{
		//				for (i = 0, flag = false; !flag && i < controls.Count; i++)
		//				{
		//					if ( item.Top >= controls[i].Start && item.Top <= controls[i].End || 
		//						 item.Bottom >= controls[i].Start && item.Bottom <= controls[i].End)
		//					{
		//						flag = true;
		//						controls[i].Line.Add(item);
		//						controls[i].Start = controls[i].Start < item.Top ? controls[i].Start : item.Top;
		//						controls[i].End = controls[i].End > item.Bottom ? controls[i].End : item.Bottom;
		//					}
		//				}
		//				if (!flag)
		//				{
		//					controls.Add(new T_ControlLine { start = item.Top, end = item.Bottom, line = new List<Control>() });
		//					controls.Last().Line.Add(item);
		//				}
		//			}
		//		}
		//	}
		//	if (controls.Count > 0)
		//	{
		//		total_height = 0;
		//		foreach (T_ControlLine item in controls) total_height += (item.end - item.start);
		//		offset = Convert.ToInt32((control.DisplayRectangle.Height - total_height) / (controls.Count + 1));

		//		last_bottom = top = control.DisplayRectangle.Top;
		//		foreach (T_ControlLine ctr_line in controls)
		//		{
		//			foreach (Control ctr in ctr_line.line)
		//			{
		//				ctr.Top = top + offset;
		//				last_bottom = last_bottom > ctr.Bottom ? last_bottom : ctr.Bottom;
		//			}
		//			top = last_bottom;
		//		}
		//	}
		//}
		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		public void AlignCenterControls(Control control)
		{
			Int32 i, offset_vertical, offset_horizontal, top, last_bottom, last_right, total_height, total_width;
			List<I_ControlLine> controls = new List<I_ControlLine>();
			bool flag;

			foreach (Control item in control.Controls)
			{
				if (item.Name.Contains(TOOLS.Constants.gui_ALIGN_VERTICAL))
				{
					if (controls.Count == 0)
					{
						controls.Add(new T_ControlLine { top = item.Top, bottom = item.Bottom, left = item.Left, right = item.Right, line = new List<Control>() });
						controls.Last().Line.Add(item);
					}
					else
					{
						for (i = 0, flag = false; !flag && i < controls.Count; i++)
						{
							if (item.Top >= controls[i].Top && item.Top <= controls[i].Bottom ||
								 item.Bottom >= controls[i].Top && item.Bottom <= controls[i].Bottom)
							{
								flag = true;
								controls[i].Line.Add(item);
								controls[i].Top = controls[i].Top < item.Top ? controls[i].Top : item.Top;
								controls[i].Bottom = controls[i].Bottom > item.Bottom ? controls[i].Bottom : item.Bottom;
								controls[i].Height = controls[i].Bottom - controls[i].Top;
								controls[i].Left = controls[i].Left;
								controls[i].Right = controls[i].Right;
							}
						}
						if (!flag)
						{
							controls.Add(new T_ControlLine { top = item.Top, bottom = item.Bottom, left = item.Left, right = item.Right, line = new List<Control>() });
							controls.Last().Line.Add(item);
						}
					}
				}
			}
			if (controls.Count > 0)
			{
				total_height = 0;
				foreach (T_ControlLine item in controls) total_height += (item.bottom - item.top);
				offset_vertical = Convert.ToInt32((control.DisplayRectangle.Height - total_height) / (controls.Count + 1));

				last_bottom = top = control.DisplayRectangle.Top;
				foreach (T_ControlLine ctr_line in controls)
				{
					total_width = 0;
					foreach (Control item in ctr_line.line) total_width += item.Width;
					offset_horizontal = Convert.ToInt32((control.DisplayRectangle.Width - total_width) / (ctr_line.line.Count + 1));

					last_right = control.DisplayRectangle.Left;
					foreach (Control ctr in ctr_line.line)
					{
						ctr.Top = top + offset_vertical;
						if (ctr.Height < ctr_line.height) ctr.Top += (ctr_line.height - ctr.Height) / 2;
						last_bottom = last_bottom > ctr.Bottom ? last_bottom : ctr.Bottom;

						if (ctr.Name.Contains(TOOLS.Constants.gui_ALIGN_VERTICAL))
						{
							ctr.Left = last_right + offset_horizontal;
							last_right = ctr.Right;
						}
					}
					top = last_bottom;
				}
			}
		}
	}
}

using System;
using System.Collections.Generic;
using System.Drawing;
using System.Linq;
using System.Text;
using System.Threading.Tasks;
using System.Windows.Forms;

namespace UTView.TOOLS
{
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
			if (_tabControl.TabPages.Contains(tabpage)) return;
			InsertTabPage(GetTabPage(tabpage).Key, GetTabPage(tabpage).Value);
		}

		private void InsertTabPage(TabPage tabpage, int index)
		{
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
			return _pagesIndexed.Where(p => p.Key == tabpage).First();
		}
	}

	public class Utils
	{
		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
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
	}
}

using System;
using System.Drawing;
using System.Windows.Forms;

namespace UTGraph.TOOLS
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

	static public class TopMostMessageBox
	{
		static public DialogResult Show(string message)
		{
			return Show(message, string.Empty, MessageBoxButtons.OK, MessageBoxIcon.None);
		}

		static public DialogResult Show(string message, string title)
		{
			return Show(message, title, MessageBoxButtons.OK, MessageBoxIcon.None);
		}

		static public DialogResult Show(string message, string title, MessageBoxIcon icon)
		{
			return Show(message, title, MessageBoxButtons.OK, icon);
		}

		static public DialogResult Show(string message, string title, MessageBoxButtons buttons, MessageBoxIcon icon)
		{
			DialogResult result;
			// Create a host form that is a TopMost window which will be the 
			// parent of the MessageBox.
			using (Form form = new Form { TopMost = true })
			{
				// We do not want anyone to see this window so position it off the 
				// visible screen and make it as small as possible
				form.Size = new System.Drawing.Size(1, 1);
				form.StartPosition = FormStartPosition.Manual;
				System.Drawing.Rectangle rect = SystemInformation.VirtualScreen;
				form.Location = new System.Drawing.Point(rect.Bottom + 10, rect.Right + 10);
				form.Show();
				// Make this form the active form and make it TopMost
				form.Focus();
				form.BringToFront();
				// Finally show the MessageBox with the form just created as its owner
				result = MessageBox.Show(form, message, title, buttons, icon);
			}
			return result;
		}
	}

	static public class Utils
	{
		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		public static void Clear(Control.ControlCollection controls, bool dispose)
		{
			for (int ix = controls.Count - 1; ix >= 0; --ix)
			{
				Control c = controls[ix];
                controls.Remove(controls[ix]);
                if (dispose) c.Dispose();

                //if (dispose) controls[ix].Dispose();
                //else controls.RemoveAt(ix);

            }
		}

	}
}

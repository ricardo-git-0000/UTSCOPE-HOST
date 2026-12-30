using System;
using System.Windows.Forms;

namespace UTSCOPE_Wrapper
{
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
}


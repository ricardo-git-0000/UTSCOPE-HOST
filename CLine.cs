using System;
using System.Collections.Generic;
using System.Drawing;
using System.Runtime.CompilerServices;
using System.Windows.Forms;

namespace UTGraph
{
	public class CLine
	{
		#region Data Types

		public enum T_Line_Type
		{
			None = 0,
			SingleLine = 1,
			DoubleLine = 2
		};

		#endregion Data Types

		#region Fields

		private bool is_gate_ = false;
		private bool start_mouse_click_ = false;
		private bool end_mouse_click_ = false;
		private String name_;
		private Color color_;
		private Int32 pen_width_;
		private T_Line_Type start_type_;
		private T_Line_Type end_type_;
		private Point start_point_;
		private Point end_point_;
		private Point start_pixel_;
		private Point end_pixel_;
		private Int32 end_line_size_ = 5;

		private Int32 start_paint_sample_ = 0;
		private Int32 end_paint_sample_ = 0;
		private Int32 n_paint_samples_ = 0;
		private Int32 n_samples_ = 0;
		private Int32 max_amplitude_data_ = 0;
		private Int32 min_amplitude_data_ = 0;
		private Int32 n_amplitude_data_ = 0;
		private bool signed_data_ = true;

		private Int32 size_mouse_ = 5;

		private bool orthogonal_data_format_orientation_ = false;
		private bool visible_ = true;
		private PictureBox picture_box_ = null;

		#endregion Fields

		#region Properties

		public String Name { get => name_; }
		public bool OrthogonalDataFormatOrientation { get => orthogonal_data_format_orientation_; set => orthogonal_data_format_orientation_ = value; }
		public bool Visible { get => visible_; }
		public bool IsGate { get => is_gate_; set => is_gate_ = value; }

		public PictureBox Picture_Box { set => picture_box_ = value; }

		#endregion Properties

		#region Public Methods

		// -----------------------------------------------------------------------------
		/**
 
        */
		// -----------------------------------------------------------------------------
		public CLine (	String name,
						Color color,
						Int32 pen_width,
						T_Line_Type start_type,
						T_Line_Type end_type,
						Point start_point, 
						Point end_point,
						Int32 min_amplitude_data,
						Int32 max_amplitude_data,
						int n_samples,
						bool orthogonal_data_format_orientation,
						bool is_gate,
						PictureBox picture_box)
		{
			name_ = name;
			picture_box_ = picture_box;
			Config_Style(color, pen_width, start_type, end_type);
			Config_ImageRange(min_amplitude_data, max_amplitude_data, n_samples, orthogonal_data_format_orientation);
			Config_Range(start_point, end_point);
			is_gate_ = is_gate;
		}
		// -----------------------------------------------------------------------------
		/**
 
        */
		// -----------------------------------------------------------------------------
		public CLine (	String name,
						Color color,
						Int32 pen_width,
						T_Line_Type start_type,
						T_Line_Type end_type,
						Int32 min_amplitude_data,
						Int32 max_amplitude_data,
						int n_samples,
						bool orthogonal_data_format_orientation,
						PictureBox picture_box)
		{
			name_ = name;
			picture_box_ = picture_box;
			Config_Style(color, pen_width, start_type, end_type);
			Config_ImageRange(min_amplitude_data, max_amplitude_data, n_samples, orthogonal_data_format_orientation);
		}
		// -----------------------------------------------------------------------------
		/**
 
        */
		// -----------------------------------------------------------------------------
		public Int32 Config(Color color, Int32 pen_width, T_Line_Type start_type, T_Line_Type end_type, Point start_point, Point end_point)
		{
			color_ = color;
			pen_width_ = pen_width;
			start_type_ = start_type;
			end_type_ = end_type;
			start_point_ = start_point;
			end_point_ = end_point;
			return 0;
		}
		// -----------------------------------------------------------------------------
		/**
 
        */
		// -----------------------------------------------------------------------------
		public void SetVisible(bool data)
		{
			visible_ = data;
			//if (picture_box_ != null) picture_box_.Refresh();
		}
		// -----------------------------------------------------------------------------
		/**
 
        */
		// -----------------------------------------------------------------------------
		public Int32 Config_Style (Color color, Int32 pen_width, T_Line_Type start_type, T_Line_Type end_type)
		{
			color_ = color;
			pen_width_ = pen_width;
			start_type_ = start_type;
			end_type_ = end_type;
			return 0;
		}
		// -----------------------------------------------------------------------------
		/**
 
        */
		// -----------------------------------------------------------------------------
		public Int32 Config_Range(Point start_point, Point end_point)
		{
			start_point_ = start_point;
			end_point_ = end_point;
			Render(picture_box_);
			return 0;
		}
		// -----------------------------------------------------------------------------
		/**
 
        */
		// -----------------------------------------------------------------------------
		public Int32 Config_ImageRange (Int32 min_amplitude_data, Int32 max_amplitude_data, int n_samples, bool orthogonal_data_format_orientation)
		{
			min_amplitude_data_ = min_amplitude_data;
			max_amplitude_data_ = max_amplitude_data;
			n_amplitude_data_ = max_amplitude_data_ - min_amplitude_data_;
			n_samples_ = n_samples;
			start_paint_sample_ = 0;
			end_paint_sample_ = n_samples_ - 1;
			n_paint_samples_ = n_samples_;
			orthogonal_data_format_orientation_ = orthogonal_data_format_orientation;
			Render(picture_box_);
			return 0;
		}
		// -----------------------------------------------------------------------------
		/**
	 
		*/
		// -----------------------------------------------------------------------------
		public Int32 PaintRange(Int32 start_paint_sample, Int32 end_paint_sample)
		{
			if (start_paint_sample < end_paint_sample && end_paint_sample - start_paint_sample < n_samples_)
			{
				start_paint_sample_ = start_paint_sample;
				end_paint_sample_ = end_paint_sample;
				n_paint_samples_ = end_paint_sample_ - start_paint_sample_;
				Render(picture_box_);
			}
			return 0;
		}
		// -----------------------------------------------------------------------------
		/**

        */
		// -----------------------------------------------------------------------------
		public void Render(PictureBox picture_box)
		{
		Int32 value;

			if (Visible)
			{
				if (n_amplitude_data_ == 0) return;
				if (picture_box != null)
				{
					if (orthogonal_data_format_orientation_)
					{
						if (signed_data_) value = Convert.ToInt32(start_point_.Y);
						else value = Convert.ToInt32((ushort)start_point_.Y);
						start_pixel_.Y = Convert.ToInt32(picture_box.Height * (start_point_.X  - start_paint_sample_) / (n_paint_samples_ - 1));
						start_pixel_.X = Convert.ToInt32(picture_box.Width * (value - min_amplitude_data_) / n_amplitude_data_);

						if (signed_data_) value = Convert.ToInt32(end_point_.Y);
						else value = Convert.ToInt32((ushort)end_point_.Y);
						end_pixel_.Y = Convert.ToInt32(picture_box.Height * (end_point_.X - start_paint_sample_) / (n_paint_samples_ - 1));
						end_pixel_.X = Convert.ToInt32(picture_box.Width * (value - min_amplitude_data_) / n_amplitude_data_);
					}
					else
					{
						if (signed_data_) value = Convert.ToInt32(start_point_.Y);
						else value = Convert.ToInt32((ushort)start_point_.Y);
						start_pixel_.X = Convert.ToInt32(picture_box.Width * (start_point_.X - start_paint_sample_) / (n_paint_samples_ - 1));
						start_pixel_.Y = picture_box.Height - Convert.ToInt32(picture_box.Height * (value - min_amplitude_data_) / n_amplitude_data_);

						if (signed_data_) value = Convert.ToInt32(end_point_.Y);
						else value = Convert.ToInt32((ushort)end_point_.Y);
						end_pixel_.X = Convert.ToInt32(picture_box.Width * (end_point_.X - start_paint_sample_) / (n_paint_samples_ - 1));
						end_pixel_.Y = picture_box.Height - Convert.ToInt32(picture_box.Height * (value - min_amplitude_data_) / n_amplitude_data_);
					}
					//picture_box.Refresh();
				}
			}
		}
		// -----------------------------------------------------------------------------
		/**
 
        */
		// -----------------------------------------------------------------------------
		[MethodImplAttribute(MethodImplOptions.AggressiveInlining)]
		public void Paint(object sender, PaintEventArgs e)
		{
			Int32 offset = end_line_size_ * Convert.ToInt32((float)pen_width_ * 1.5);// Convert.ToInt32((float)end_line_size_ * 2);
			Int32 sep_line = Convert.ToInt32((float)pen_width_ * 1.5);

			if (Visible)
			{
				switch (start_type_)
				{
					case T_Line_Type.DoubleLine:
						if (orthogonal_data_format_orientation_)
						{
							e.Graphics.DrawLine(new Pen(color_, pen_width_), start_pixel_.X - offset, start_pixel_.Y, start_pixel_.X + offset, start_pixel_.Y);
							e.Graphics.DrawLine(new Pen(color_, pen_width_), start_pixel_.X - offset, start_pixel_.Y - sep_line, start_pixel_.X + offset, start_pixel_.Y - sep_line);
							e.Graphics.DrawLine(new Pen(color_, pen_width_), end_pixel_.X - offset, end_pixel_.Y, end_pixel_.X + offset, end_pixel_.Y);
							e.Graphics.DrawLine(new Pen(color_, pen_width_), end_pixel_.X - offset, end_pixel_.Y + sep_line, end_pixel_.X + offset, end_pixel_.Y + sep_line);
						}
						else
						{
							e.Graphics.DrawLine(new Pen(color_, pen_width_), start_pixel_.X, start_pixel_.Y - offset, start_pixel_.X, start_pixel_.Y + offset);
							e.Graphics.DrawLine(new Pen(color_, pen_width_), start_pixel_.X - sep_line, start_pixel_.Y - offset, start_pixel_.X - sep_line, start_pixel_.Y + offset);
							e.Graphics.DrawLine(new Pen(color_, pen_width_), end_pixel_.X, end_pixel_.Y - offset, end_pixel_.X, end_pixel_.Y + offset);
							e.Graphics.DrawLine(new Pen(color_, pen_width_), end_pixel_.X + sep_line, end_pixel_.Y - offset, end_pixel_.X + sep_line, end_pixel_.Y + offset);
						}
						break;
					case T_Line_Type.SingleLine:
						if (orthogonal_data_format_orientation_)
						{
							e.Graphics.DrawLine(new Pen(color_, pen_width_), start_pixel_.X - offset, start_pixel_.Y, start_pixel_.X + offset, start_pixel_.Y);
							e.Graphics.DrawLine(new Pen(color_, pen_width_), end_pixel_.X - offset, end_pixel_.Y, end_pixel_.X + offset, end_pixel_.Y);
						}
						else
						{
							e.Graphics.DrawLine(new Pen(color_, pen_width_), start_pixel_.X, start_pixel_.Y - offset, start_pixel_.X, start_pixel_.Y + offset);
							e.Graphics.DrawLine(new Pen(color_, pen_width_), end_pixel_.X, end_pixel_.Y - offset, end_pixel_.X, end_pixel_.Y + offset);
						}
						break;
				}
				e.Graphics.DrawLine(new Pen(color_, pen_width_), start_pixel_, end_pixel_);
			}
		}
		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		public bool OnMouseMove(Int32 x, Int32 y)
		{
			Int32 width = end_pixel_.X - start_pixel_.X;

			if (start_mouse_click_)
			{
				start_pixel_.X = x;
				start_pixel_.Y = y;
				end_pixel_.X = start_pixel_.X + width;
				end_pixel_.Y = y;
				return true;
			}
			else if (IsGate && Math.Abs(x - start_pixel_.X) < size_mouse_) return true;
			else return false;
		}
		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		public bool OnMouseDown(Int32 x, Int32 y)
		{
			if (IsGate)
			{
				if (Math.Abs(x - start_pixel_.X) < size_mouse_) start_mouse_click_ = true;
				if (Math.Abs(x - end_pixel_.X) < size_mouse_) end_mouse_click_ = true;
			}
			return start_mouse_click_ || end_mouse_click_;
		}
		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		public void OnMouseUp()
		{
			start_mouse_click_ = false;
			end_mouse_click_ = false;
		}

		#endregion Public Methods

		#region Private Methods

		#endregion Private Methods

	}
}

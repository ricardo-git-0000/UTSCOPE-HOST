using System;
using System.Collections.Generic;
using System.Drawing;
using System.Runtime.CompilerServices;
using System.Windows.Forms;
using UTGraph.TOOLS;

namespace UTGraph
{
	public class CCircle
	{
		#region Data Types

		public enum T_Circle_Type
		{
			None = 0,
			FillCircle = 1,
		};

		#endregion Data Types

		#region Fields

		private String name_;
		private String group_;
		private Color color_;
		private Int32 pen_width_;
		private T_Circle_Type type_;
		private Point data_pixel_;
		private Int32 offset_pixel_r_ = 0;
		private Int32 offset_pixel_l_ = 0;
		private Int32 offset_pixel_t_ = 0;
		private Int32 offset_pixel_b_ = 0;
		private Int32 radius_;

		private PointF start_paint_ = new PointF(0, 0);
		private PointF end_paint_ = new Point(1, 1);
		private PointF range_paint_ = new Point(1, 1);

		protected PointF max_data_ = new Point(1, 1);
		protected PointF min_data_ = new Point(0, 0);
		protected PointF range_data_ = new Point(1, 1);
		protected PointF max_value_ = new Point(1, 1);
		protected PointF min_value_ = new Point(0, 0);
		protected PointF range_value_ = new Point(1, 1);
		protected PointF data_ = new Point(0, 0);

		private bool out_fo_range_ = false;
		private bool start_top_ = false;
		private bool visible_ = false;

		private bool data_value_ = false;
		private PictureBox picture_box_ = null;

		#endregion Fields

		#region Properties

		public String Name { get => name_; }
		public String Group { get => group_; }
		public bool StartTop { get => start_top_; set => start_top_ = value; }
		public bool Visible { get => visible_; }
		public bool OutOfRange { get => out_fo_range_; set => out_fo_range_ = value; }
		public PointF GetData { get => data_; }

		public PictureBox Picture_Box { set => picture_box_ = value; }

		public Int32 OffsetPixel_R { set => offset_pixel_r_ = value; }
		public Int32 OffsetPixel_L { set => offset_pixel_l_ = value; }
		public Int32 OffsetPixel_T { set => offset_pixel_t_ = value; }
		public Int32 OffsetPixel_B { set => offset_pixel_b_ = value; }

		#endregion Properties

		#region Public Methods

		// -----------------------------------------------------------------------------
		/**
		 
		*/
		// -----------------------------------------------------------------------------
		public CCircle(String name, String group, Color color, Int32 pen_width, T_Circle_Type type, Int32 radius, bool orthogonal_data_format_orientation, PictureBox picture_box)
		{
			name_ = name;
			picture_box_ = picture_box;
			group_ = group;
			start_top_ = orthogonal_data_format_orientation;
			Config_Style(color, pen_width, type, radius);
		}
		// -----------------------------------------------------------------------------
		/**
 
        */
		// -----------------------------------------------------------------------------
		public Int32 Config_Style (Color color, Int32 pen_width, T_Circle_Type type, Int32 radius)
		{
			color_ = color;
			pen_width_ = pen_width;
			type_ = type;
			radius_ = radius;
			return 0;
		}
		// -----------------------------------------------------------------------------
		/**
 
        */
		// -----------------------------------------------------------------------------
		public Int32 RangeValue_Y(float min, float max)
		{
			if (min >= max) return E.Log(E.PARAMETER);
			min_value_.Y = min;
			max_value_.Y = max;
			range_value_.Y = max_value_.Y - min_value_.Y;
			ZoomReset();
			return 0;
		}
		// -----------------------------------------------------------------------------
		/**
 
        */
		// -----------------------------------------------------------------------------
		public Int32 RangeValue_X(float min, float max)
		{
			if (min >= max) 
				return E.Log(E.PARAMETER);
			min_value_.X = min;
			max_value_.X = max;
			range_value_.X = max_value_.X - min_value_.X;
			ZoomReset();
			return 0;
		}
		// -----------------------------------------------------------------------------
		/**
 
        */
		// -----------------------------------------------------------------------------
		public Int32 RangeData_Y(float min, float max)
		{
			if (min >= max) return E.Log(E.PARAMETER);
			min_data_.Y = min;
			max_data_.Y = max;
			range_data_.Y = max_data_.Y - min_data_.Y;
			ZoomReset();
			return 0;
		}
		// -----------------------------------------------------------------------------
		/**
 
        */
		// -----------------------------------------------------------------------------
		public Int32 RangeData_X(float min, float max)
		{
			if (min >= max) return E.Log(E.PARAMETER);
			min_data_.X = min;
			max_data_.X = max;
			range_data_.X = max_data_.X - min_data_.X;
			ZoomReset();
			return 0;
		}
		// -----------------------------------------------------------------------------
		/**
 
        */
		// -----------------------------------------------------------------------------
		public void SetValue(PointF value)
		{
			data_ = value;
			data_value_ = true;
			Render(picture_box_);
		}
		// -----------------------------------------------------------------------------
		/**
 
        */
		// -----------------------------------------------------------------------------
		public void SetDataPixels(Point data)
		{
			data_pixel_ = data;
		}
		// -----------------------------------------------------------------------------
		/**
 
        */
		// -----------------------------------------------------------------------------
		public void SetData(Int16 x, Int16 y)
		{
			UInt16 udata;

			udata = (UInt16)x;
			if (min_data_.X >= 0) data_.X = udata;
			else data_.X = x;
			udata = (UInt16)y;
			if (min_data_.Y >= 0) data_.Y = udata;
			else data_.Y = y;
			data_value_ = false;
			Render(picture_box_);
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
		public void Render(PictureBox picture_box)
		{
			if (picture_box != null)// && Visible)
			{
				if (data_value_)
				{
					data_pixel_.X = offset_pixel_l_ + Convert.ToInt32((picture_box.Width - offset_pixel_r_ - offset_pixel_l_) * (data_.X - min_value_.X) / range_value_.X);
					if (StartTop) data_pixel_.Y = Convert.ToInt32((picture_box.Height - offset_pixel_t_ - offset_pixel_b_) * (data_.Y - min_value_.Y) / range_value_.Y);
					else data_pixel_.Y = picture_box.Height - (offset_pixel_t_ + Convert.ToInt32((picture_box.Height - offset_pixel_t_ - offset_pixel_b_) * (data_.Y - min_value_.Y) / range_value_.Y));
				}
				else
				{
					data_pixel_.X = offset_pixel_l_ + Convert.ToInt32((picture_box.Width - offset_pixel_r_ - offset_pixel_l_) * (data_.X - min_data_.X) / range_data_.X);
					if (StartTop) data_pixel_.Y = offset_pixel_t_ + Convert.ToInt32((picture_box.Height - offset_pixel_t_ - offset_pixel_b_) * (data_.Y - min_data_.Y) / range_data_.Y);
					else data_pixel_.Y = picture_box.Height - (offset_pixel_t_ + Convert.ToInt32((picture_box.Height - offset_pixel_t_ - offset_pixel_b_) * (data_.Y - min_data_.Y) / range_data_.Y));
				}
				//picture_box.Refresh();
			}
		}
		// -----------------------------------------------------------------------------
		/**
 
        */
		// -----------------------------------------------------------------------------
		[MethodImplAttribute(MethodImplOptions.AggressiveInlining)]
		public void Paint(object sender, PaintEventArgs e)
		{
			if (Visible && !out_fo_range_)
			{
				switch (type_)
				{
					case T_Circle_Type.FillCircle:
						e.Graphics.FillEllipse(new SolidBrush(color_), data_pixel_.X - radius_, data_pixel_.Y - radius_, radius_ * 2, radius_ * 2);
						break;
					default:
						e.Graphics.DrawEllipse(new Pen(color_, pen_width_), data_pixel_.X - radius_, data_pixel_.Y - radius_, radius_ * 2, radius_ * 2);
						break;
				}
			}
		}
		// -----------------------------------------------------------------------------
		/**

		*/
		// -----------------------------------------------------------------------------
		public int PaintRange(float start_paint, float end_paint)
		{
			start_paint_.Y = 0;
			end_paint_.Y = max_data_.Y;
			start_paint_.X = start_paint > 0 ? start_paint : 0;
			end_paint_.X = end_paint > 0 ? end_paint : max_data_.X;
			if (end_paint_.X == start_paint_.X) end_paint_.X = start_paint_.X + 1;
			range_paint_.X = end_paint_.X - start_paint_.X;
			range_paint_.Y = end_paint_.Y - start_paint_.Y;
			return 0;
		}
		// -----------------------------------------------------------------------------
		/**

		*/
		// -----------------------------------------------------------------------------
		public int ZoomReset()
		{
			start_paint_ = new PointF(0, 0);
			end_paint_ = max_data_;
			range_paint_ = range_data_;
			return 0;
		}

		#endregion Public Methods

		#region Private Methods

		#endregion Private Methods

	}
}

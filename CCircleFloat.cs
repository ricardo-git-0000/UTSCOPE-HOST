using System;
using System.Collections.Generic;
using System.Drawing;
using System.Runtime.CompilerServices;
using System.Windows.Forms;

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
		private Int32 radius_;

		protected PointF max_ = new Point(1, 1);
		protected PointF min_ = new Point(0, 0);
		protected PointF range_ = new Point(1, 1);
		protected PointF data_ = new Point(0, 0);

		private bool out_fo_range_ = false;
		private bool orthogonal_data_format_orientation_ = false;
		private bool visible_ = false;

		#endregion Fields

		#region Properties

		public String Name { get => name_; }
		public String Group { get => group_; }
		public bool OrthogonalDataFormatOrientation { get => orthogonal_data_format_orientation_; set => orthogonal_data_format_orientation_ = value; }
		public bool Visible { get => visible_; set => visible_ = value; }
		public bool OutOfRange { get => out_fo_range_; set => out_fo_range_ = value; }
		public PointF Data { get => data_; set => data_ = value; }

		#endregion Properties

		#region Public Methods

		// -----------------------------------------------------------------------------
		/**
		 
		*/
		// -----------------------------------------------------------------------------
		public CCircle(String name, String group, Color color, Int32 pen_width, T_Circle_Type type, Int32 radius, bool orthogonal_data_format_orientation)
		{
			name_ = name;
			group_ = group;
			orthogonal_data_format_orientation_ = orthogonal_data_format_orientation;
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
		public Int32 RangeY(float min, float max)
		{
			if (min >= max) return -1;
			min_.Y = min;
			max_.Y = max;
			range_.Y = max_.Y - min_.Y;
			return 0;
		}
		// -----------------------------------------------------------------------------
		/**
 
        */
		// -----------------------------------------------------------------------------
		public Int32 RangeX(float min, float max)
		{
			if (min >= max) return -1;
			min_.X = min;
			max_.X = max;
			range_.X = max_.X - min_.X;
			return 0;
		}
		// -----------------------------------------------------------------------------
		/**

        */
		// -----------------------------------------------------------------------------
		public void Render(PictureBox picture_box)
		{
			OutOfRange = data_.X > max_.X || data_.X < min_.X || data_.Y > max_.Y || data_.Y < min_.Y;
			if (picture_box != null && Visible && !OutOfRange)
			{
				if (OrthogonalDataFormatOrientation)
				{
					//if (signed_data_) value = Convert.ToInt16(data_.Y);
					//else value = Convert.ToInt16((ushort)data_.Y);
					data_pixel_.Y = Convert.ToInt32(picture_box.Height * (data_.X - min_.X) / range_.X);
					data_pixel_.X = Convert.ToInt32(picture_box.Width * (data_.Y - min_.Y) / range_.Y);
				}
				else
				{
					//if (signed_data_) value = Convert.ToInt16(data_.Y);
					//else value = Convert.ToInt16((ushort)data_.Y);
					data_pixel_.X = Convert.ToInt32(picture_box.Width * (data_.X - min_.X) / range_.X);
					data_pixel_.Y = picture_box.Height - Convert.ToInt32(picture_box.Height * (data_.Y - min_.Y) / range_.Y);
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

		#endregion Public Methods

		#region Private Methods

		#endregion Private Methods

	}
}

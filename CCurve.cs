using System;
using System.Collections.Generic;
using System.Drawing;
using System.Linq;
using System.Runtime.CompilerServices;
using System.Windows.Forms;
using UTGraph.TOOLS;

namespace UTGraph
{
    public class CCurve
	{
		#region Data Types

		#endregion Data Types

		#region Fields

		private bool start_mouse_click_ = false;
		private bool end_mouse_click_ = false;
		private String name_;
		private Color color_ = Color.Black;
		private Int32 pen_width_ = 1;
		private Point start_point_;
		private Point end_point_;
		private Point start_pixel_;
		private Point end_pixel_;
		private Int32 offset_pixel_r_ = 0;
		private Int32 offset_pixel_l_ = 0;
		private Int32 offset_pixel_t_ = 0;
		private Int32 offset_pixel_b_ = 0; 
		private List<Point> data_pixel_ = new List<Point>();
		private bool start_top_ = false;

		private List<PointF> data_value_ = new List<PointF>();

		private Int32 start_paint_sample_ = 0;
		private Int32 end_paint_sample_ = 0;
		private Int32 n_paint_samples_ = 0;
		private Int32 n_samples_signal_ = 0;
		private Int32 max_amplitude_data_ = 0;
		private Int32 min_amplitude_data_ = 0;
		private Int32 n_amplitude_data_ = 0;
		//private bool signed_data_ = true;

		protected PointF max_value_ = new Point(1, 1);
		protected PointF min_value_ = new Point(0, 0);
		protected PointF range_value_ = new Point(1, 1);

		protected PointF max_data_ = new Point(1, 1);
		protected PointF min_data_ = new Point(0, 0);
		protected PointF range_data_ = new Point(1, 1);

		//private Int32 size_mouse_ = 5;

		//private bool orthogonal_data_format_orientation_ = false;
		private bool visible_ = true;
		private PictureBox picture_box_ = null;

		#endregion Fields

		#region Properties

		public String Name { get => name_; }
		//public bool OrthogonalDataFormatOrientation { get => orthogonal_data_format_orientation_; set => orthogonal_data_format_orientation_ = value; }
		public bool Visible { get => visible_; }

		public PictureBox Picture_Box { set => picture_box_ = value; }
		public bool StartTop { get => start_top_; set => start_top_ = value; }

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
		public CCurve (String name, Color color, Int32 pen_width, bool orthogonal_data_format_orientation, PictureBox picture_box)
		{
			name_ = name;
			picture_box_ = picture_box;
			//orthogonal_data_format_orientation_ = orthogonal_data_format_orientation;
			start_top_ = orthogonal_data_format_orientation;
			Config_Style(color, pen_width);
		}
		// -----------------------------------------------------------------------------
		/**
 
        */
		// -----------------------------------------------------------------------------
		public void SetDataPixels(List<Point> data)
		{
			data_pixel_ = data;
		}
		// -----------------------------------------------------------------------------
		/**
 
        */
		// -----------------------------------------------------------------------------
		public void SetDataPixels(Point[] data)
		{
		//Point point_null = new Point(0, 0);

			data_pixel_ = data.ToList();
			//data_pixel_.RemoveAll(x => x == point_null);
			data_pixel_.RemoveAll(x => x.X == 0 && x.Y == 0);
			//data_pixel_.RemoveAll(x => x.X == 0xFFFF || x.Y == 0xFFFF);
		}
		// -----------------------------------------------------------------------------
		/**
 
        */
		// -----------------------------------------------------------------------------
		public void SetData(List<PointF> data)
		{
			data_value_ = data;
			if (data.Count > 0)
			{
				if (data.Count == 1)
				{
					//if (OrthogonalDataFormatOrientation) data_value_.Add(new PointF(data_value_[0].Y, range_value_.X));
					//else 
					data_value_.Add(new PointF(range_value_.X, data_value_[0].Y));
				}
				Render(picture_box_);
			}
		}
		// -----------------------------------------------------------------------------
		/**
 
        */
		// -----------------------------------------------------------------------------
		public void SetData(UInt16[] data)
		{
			Int32 i;

			if (data.Length > 0)
			{
				data_value_.Clear();
				//if (OrthogonalDataFormatOrientation)
				//{
				//	if (data.Length == 1) data_value_.Add(new PointF(data_value_[0].Y, range_value_.X));
				//	else
				//	{
				//		for (i = 0; i < data.Length; i++) data_value_.Add(new PointF(data[i], i));
				//	}
				//}
				//else
				{
					if (data.Length == 1) data_value_.Add(new PointF(range_value_.X, data_value_[0].Y));
					else
					{
						for (i=0; i<data.Length; i++) data_value_.Add(new PointF(i, data[i]));
					}
				}
				Render(picture_box_);
			}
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
		public Int32 RangeData_Y(float min, float max)
		{
			if (min >= max) return E.Log(E.PARAMETER);
			min_data_.Y = min;
			max_data_.Y = max;
			//range_.X = max_.X - min_.X;
			range_data_.Y = max_data_.Y - min_data_.Y;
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
			//range_.Y = max_.Y - min_.Y;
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
			//range_.X = max_.X - min_.X;
			range_value_.Y = max_value_.Y - min_value_.Y;
			return 0;
		}
		// -----------------------------------------------------------------------------
		/**
 
        */
		// -----------------------------------------------------------------------------
		public Int32 RangeValue_X(float min, float max)
		{
			if (min >= max) return E.Log(E.PARAMETER);
			min_value_.X = min;
			max_value_.X = max;
			range_value_.X = max_value_.X - min_value_.X;
			//range_.Y = max_.Y - min_.Y;
			return 0;
		}
		// -----------------------------------------------------------------------------
		/**
 
        */
		// -----------------------------------------------------------------------------
		public Int32 Config_Style (Color color, Int32 pen_width)
		{
			color_ = color;
			pen_width_ = pen_width;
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
			return 0;
		}
		// -----------------------------------------------------------------------------
		/**
 
        */
		// -----------------------------------------------------------------------------
		public Int32 Config_ImageRange (Int32 min_amplitude_data, Int32 max_amplitude_data, int n_samples_signal, bool orthogonal_data_format_orientation)
		{
			min_amplitude_data_ = min_amplitude_data;
			max_amplitude_data_ = max_amplitude_data;
			n_amplitude_data_ = max_amplitude_data_ - min_amplitude_data_;
			n_samples_signal_ = n_samples_signal;
			start_paint_sample_ = 0;
			end_paint_sample_ = n_samples_signal - 1;
			n_paint_samples_ = n_samples_signal;
			start_top_ = orthogonal_data_format_orientation;
			//orthogonal_data_format_orientation_ = orthogonal_data_format_orientation;
			return 0;
		}
		// -----------------------------------------------------------------------------
		/**
	 
		*/
		// -----------------------------------------------------------------------------
		public Int32 PaintRange(Int32 start_paint_sample, Int32 end_paint_sample)
		{
			if (start_paint_sample < end_paint_sample && end_paint_sample - start_paint_sample < n_samples_signal_)
			{
				start_paint_sample_ = start_paint_sample;
				end_paint_sample_ = end_paint_sample;
				n_paint_samples_ = end_paint_sample_ - start_paint_sample_;
			}
			return 0;
		}
		// -----------------------------------------------------------------------------
		/**

        */
		// -----------------------------------------------------------------------------
		public void Render(PictureBox picture_box)
		{
		Int32 i;

			if (data_value_ != null && picture_box != null && Visible)
			{
				if (data_pixel_ == null) data_pixel_ = new List<Point>();
				if (data_value_.Count < data_pixel_.Count) data_pixel_.RemoveRange(data_value_.Count, data_pixel_.Count - data_value_.Count);
				else if (data_value_.Count > data_pixel_.Count) data_pixel_.AddRange(Enumerable.Repeat(default(Point), data_value_.Count - data_pixel_.Count));

				//if (OrthogonalDataFormatOrientation)
				//{
				//	for (i = 0; i < data_value_.Count; i++)
				//		data_pixel_[i] = new Point(offset_pixel_l_ + Convert.ToInt32((picture_box.Width - offset_pixel_r_ - offset_pixel_l_) * (data_value_[i].X - min_value_.X) / range_value_.X),
				//									 picture_box.Height - (offset_pixel_t_ + Convert.ToInt32((picture_box.Height - offset_pixel_t_ - offset_pixel_b_) * (data_value_[i].Y - min_value_.Y) / range_value_.Y)));
				//}
				//else
				{
					if (StartTop)
					{
						for (i = 0; i < data_value_.Count; i++)
							data_pixel_[i] = new Point(offset_pixel_l_ + Convert.ToInt32((picture_box.Width - offset_pixel_r_ - offset_pixel_l_) * (data_value_[i].X - min_value_.X) / range_value_.X),
													 offset_pixel_t_ + Convert.ToInt32((picture_box.Height - offset_pixel_t_ - offset_pixel_b_) * (data_value_[i].Y - min_value_.Y) / range_value_.Y));
					}
					else
					{
						for (i = 0; i < data_value_.Count; i++)
							data_pixel_[i] = new Point(offset_pixel_l_ + Convert.ToInt32((picture_box.Width - offset_pixel_r_ - offset_pixel_l_) * (data_value_[i].X - min_value_.X) / range_value_.X),
													 picture_box.Height - (offset_pixel_t_ + Convert.ToInt32((picture_box.Height - offset_pixel_t_ - offset_pixel_b_) * (data_value_[i].Y - min_value_.Y) / range_value_.Y)));
					}
				}
			}
			//picture_box.Refresh();
		}
		// -----------------------------------------------------------------------------
		/**
 
        */
		// -----------------------------------------------------------------------------
		[MethodImplAttribute(MethodImplOptions.AggressiveInlining)]
		public void Paint(object sender, PaintEventArgs e)
		{
			if (Visible && data_pixel_ != null && data_pixel_.Count > 1)
			{
				//if (data_pixel_[0].Y > 1) e.Graphics.DrawLine(new Pen(color_, pen_width_), data_pixel_[0].X, 1, data_pixel_[0].X, data_pixel_[0].Y);
				e.Graphics.DrawLines(new Pen(color_, pen_width_), data_pixel_.ToArray());
				//if (data_pixel_[data_pixel_.Count - 1].Y < ) e.Graphics.DrawLine(new Pen(color_, pen_width_), 1, data_pixel_[0].Y, data_pixel_[0].X, data_pixel_[0].Y);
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
			//else if (IsGate && Math.Abs(x - start_pixel_.X) < size_mouse_) return true;
			else return false;
		}
		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		public bool OnMouseDown(Int32 x, Int32 y)
		{
			//if (IsGate)
			//{
			//	if (Math.Abs(x - start_pixel_.X) < size_mouse_) start_mouse_click_ = true;
			//	if (Math.Abs(x - end_pixel_.X) < size_mouse_) end_mouse_click_ = true;
			//}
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

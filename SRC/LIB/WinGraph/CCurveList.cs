using System;
using System.Collections.Generic;
using System.Drawing;
using System.Runtime.CompilerServices;
using System.Windows.Forms;
using UTGraph.TOOLS;

namespace UTGraph
{
	public class CCurveList
	{
		#region Data Types

		#endregion Data Types

		#region Fields

		private Int32 start_paint_sample_ = 0;
		private Int32 end_paint_sample_ = 0;
		private Int32 n_samples_signal_ = 0;
		private Int32 max_amplitude_data_ = 0;
		private Int32 min_amplitude_data_ = 0;
		private bool orthogonal_data_format_orientation_ = false;
		private PictureBox picture_box_ = null;
		private Int32 offset_pixel_r_ = 0;
		private Int32 offset_pixel_l_ = 0;
		private Int32 offset_pixel_t_ = 0;
		private Int32 offset_pixel_b_ = 0;
		private List<CCurve> list_ = new List<CCurve>();
		private bool start_top_ = false;


		#endregion Fields

		#region Properties

		//public PictureBox Picture_Box { set => picture_box_ = value; }

		#endregion Properties

		#region Public Methods

		// -----------------------------------------------------------------------------
		/**
 
        */
		// -----------------------------------------------------------------------------
		public CCurveList()
		{
		}
		// -----------------------------------------------------------------------------
		/**

		*/
		// -----------------------------------------------------------------------------
		public void SetOffsetPixel(Int32 offset_pixel_l, Int32 offset_pixel_r, Int32 offset_pixel_t, Int32 offset_pixel_b)
		{
			offset_pixel_r_ = offset_pixel_r;
			offset_pixel_l_ = offset_pixel_l;
			offset_pixel_t_ = offset_pixel_t;
			offset_pixel_b_ = offset_pixel_b;
			foreach (CCurve item in list_)
			{
				item.OffsetPixel_B = offset_pixel_b;
				item.OffsetPixel_T = offset_pixel_t;
				item.OffsetPixel_L = offset_pixel_l;
				item.OffsetPixel_R = offset_pixel_r;
			}
		}
		// -----------------------------------------------------------------------------
		/**

		*/
		// -----------------------------------------------------------------------------
		public void SetPictureBox(PictureBox picture_box)
		{
			picture_box_ = picture_box;
			foreach (CCurve item in list_) item.Picture_Box = picture_box_;
		}

		// -----------------------------------------------------------------------------
		/**

		*/
		// -----------------------------------------------------------------------------
		public void Add(CCurve data)
		{
			list_.Add(data);
		}
		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		public void Clear()
		{
			if (list_ != null) list_.Clear();
		}
		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		public void Delete(String name)
		{
			Int32 id;

			if (list_ != null && (id = Exist(name)) < 0)
				list_.RemoveAt(id);
		}
		// -----------------------------------------------------------------------------
		/**
 
        */
		// -----------------------------------------------------------------------------
		public Int32 Config(String name, Color color, Int32 pen_width)
		{
			Int32 id;

			if ((id = Exist(name)) < 0)
			{
				list_.Add(new CCurve(name, color, pen_width, start_top_, picture_box_));
				id = list_.Count - 1;
			}
			else list_[id].Config_Style(color, pen_width);
			return id;
		}
		// -----------------------------------------------------------------------------
		/**
 
        */
		// -----------------------------------------------------------------------------
		public Int32 Value(String name, List<PointF> data)
		{
			Int32 id;

			if ((id = Exist(name)) < 0) list_[id].SetData(data);
			return 0;
		}
		// -----------------------------------------------------------------------------
		/**
		 
		*/
		// -----------------------------------------------------------------------------
		public void Pixels(Int32 id, List<Point> data)
		{
			if (id >= 0 && id < list_.Count && data != null)
				list_[id].SetDataPixels(data);
		}
		// -----------------------------------------------------------------------------
		/**
		 
		*/
		// -----------------------------------------------------------------------------
		public void Pixels(Int32 id, Point[] data)
		{
			if (id >= 0 && id < list_.Count && data != null)
				list_[id].SetDataPixels(data);
		}
		// -----------------------------------------------------------------------------
		/**
		 
		*/
		// -----------------------------------------------------------------------------
		public void Value(Int32 id, List<PointF> data)
		{
			if (id >= 0 && id < list_.Count && data != null)
				list_[id].SetData(data);
		}
		// -----------------------------------------------------------------------------
		/**
		 
		*/
		// -----------------------------------------------------------------------------
		public void Value(Int32 id, UInt16[] data)
		{
			if (id >= 0 && id < list_.Count && data != null)
				list_[id].SetData(data);
		}
		// -----------------------------------------------------------------------------
		/**
 
        */
		// -----------------------------------------------------------------------------
		public Int32 RangeValue_X(float min, float max)
		{
			foreach (CCurve element in list_)
			{
				element.RangeValue_X(min, max);
			}
			return 0;
		}
		// -----------------------------------------------------------------------------
		/**
 
        */
		// -----------------------------------------------------------------------------
		public Int32 RangeValue_Y(float min, float max)
		{
			foreach (CCurve element in list_)
			{
				element.RangeValue_Y(min, max);
			}
			return 0;
		}
		// -----------------------------------------------------------------------------
		/**
 
        */
		// -----------------------------------------------------------------------------
		public Int32 Config_Range(String name, Point start_point, Point end_point)
		{
			Int32 id;

			if ((id = Exist(name)) >= 0)
				list_[id].Config_Range(start_point, end_point);
			return 0;
		}
		// -----------------------------------------------------------------------------
		/**
 
        */
		// -----------------------------------------------------------------------------
		public Int32 Config_Range(Int32 id, Point start_point, Point end_point)
		{
			if (id >= 0 && id < list_.Count) list_[id].Config_Range(start_point, end_point);
			return 0;
		}
		// -----------------------------------------------------------------------------
		/**
 
        */
		// -----------------------------------------------------------------------------
		public void Visible(String name, bool data)
		{
			Int32 id;

			if ((id = Exist(name)) >= 0) list_[id].SetVisible(data);
		}
		// -----------------------------------------------------------------------------
		/**
 
        */
		// -----------------------------------------------------------------------------
		public void Visible(Int32 id, bool data)
		{
			if (id >= 0 && id < list_.Count) list_[id].SetVisible(data);
		}
		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		public void Config_Style(String name, Color color, Int32 pen_width)
		{
			Int32 id;

			if ((id = Exist(name)) < 0)
			{
				list_.Add(new CCurve(name, color, pen_width, start_top_, picture_box_));
			}
			else list_[id].Config_Style(color, pen_width);
		}
		// -----------------------------------------------------------------------------
		/**
 
        */
		// -----------------------------------------------------------------------------
		public Int32 Config_ImageRange(Int32 min_amplitude_data, Int32 max_amplitude_data, int n_samples, bool orthogonal_data_format_orientation)
		{
			min_amplitude_data_ = min_amplitude_data;
			max_amplitude_data_ = max_amplitude_data;
			n_samples_signal_ = n_samples;
			start_paint_sample_ = 0;
			end_paint_sample_ = n_samples_signal_ - 1;
			orthogonal_data_format_orientation_ = orthogonal_data_format_orientation;
			foreach (CCurve element in list_)
			{
				element.Config_ImageRange(min_amplitude_data_, max_amplitude_data_, n_samples_signal_, orthogonal_data_format_orientation_);
			}
			return 0;
		}
		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		public void SetOrthogonalDataFormatOrientation(bool data)
		{
			orthogonal_data_format_orientation_ = data;
			//foreach (CCurve element in list_)
			//{
			//	element.OrthogonalDataFormatOrientation = data;
			//}
		}
		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		public void SetStartTop(bool data)
		{
			start_top_ = data;
			foreach (CCurve element in list_) { element.StartTop = data; }
		}
		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		private Int32 Exist(String name)
		{
			bool flag_end;
			Int32 i, result = -1;

			if (list_ != null)
			{
				for (i = 0, flag_end = false; !flag_end && i < list_.Count; i++)
				{
					if (list_[i].Name == name)
					{
						flag_end = true;
						result = i;
					}
				}
			}
			return result;
		}
		// -----------------------------------------------------------------------------
		/**

        */
		// -----------------------------------------------------------------------------
		public void Render(PictureBox picture_box)
		{
			foreach (CCurve element in list_)
			{
				element.Render(picture_box);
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
			foreach (CCurve element in list_)
			{
				element.Paint(sender, e);
			}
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
				foreach (CCurve element in list_)
				{
					element.PaintRange(start_paint_sample_, end_paint_sample_);
				}
			}
			return 0;
		}
		// -----------------------------------------------------------------------------
		/**
	 
		*/
		// -----------------------------------------------------------------------------
		public bool OnMouseMove(Int32 x, Int32 y)
		{
		bool result = false;
		Int32 i;

			for (i = 0; !result && i < list_.Count; i++)
				result = list_[i].OnMouseMove(x, y);
			return result;
		}
		// -----------------------------------------------------------------------------
		/**
	 
		*/
		// -----------------------------------------------------------------------------
		public bool OnMouseDown(Int32 x, Int32 y)
		{
			bool result = false;
			Int32 i;

			for (i = 0; !result && i < list_.Count; i++)
				result = list_[i].OnMouseDown(x, y);
			return result;
		}
		// -----------------------------------------------------------------------------
		/**
	 
		*/
		// -----------------------------------------------------------------------------
		public void OnMouseUp()
		{
			foreach (CCurve item in list_) item.OnMouseUp();
		}

		#endregion Public Methods

		#region Private Methods

		#endregion Private Methods

	}
}

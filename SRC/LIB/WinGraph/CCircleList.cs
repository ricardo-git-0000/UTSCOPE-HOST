using System;
using System.Collections.Generic;
using System.Drawing;
using System.Runtime.CompilerServices;
using System.Windows.Forms;
using UTGraph.TOOLS;

namespace UTGraph
{
	public class CCircleList
	{
		#region Data Types

		#endregion Data Types

		#region Fields

		protected PointF max_ = new Point(1, 1);
		protected PointF min_ = new Point(0, 0);
		private bool start_top_ = false;
		private PictureBox picture_box_ = null;
		private Int32 offset_pixel_r_ = 0;
		private Int32 offset_pixel_l_ = 0;
		private Int32 offset_pixel_t_ = 0;
		private Int32 offset_pixel_b_ = 0;
		private List<CCircle> list_ = new List<CCircle>();

		#endregion Fields

		#region Properties

		//public PictureBox Picture_Box { set => picture_box_ = value; }

		#endregion Properties

		#region Public Methods

		// -----------------------------------------------------------------------------
		/**
 
        */
		// -----------------------------------------------------------------------------
		public CCircleList ()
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
			foreach (CCircle item in list_)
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
			foreach (CCircle item in list_) item.Picture_Box = picture_box_;
		}
		// -----------------------------------------------------------------------------
		/**

		*/
		// -----------------------------------------------------------------------------
		public void Add(CCircle data)
		{
			data.OffsetPixel_B = offset_pixel_b_;
			data.OffsetPixel_T = offset_pixel_t_;
			data.OffsetPixel_L = offset_pixel_l_;
			data.OffsetPixel_R = offset_pixel_r_;
			list_.Add(data);
			Render(picture_box_);
		}
		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		public void Clear()
		{
			if (list_ != null)
			{
				list_.Clear();
				Render(picture_box_);
			}
		}
		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		public void Delete(String name)
		{
		Int32 id;

			if (list_ != null && (id = Exist(name)) < 0)
			{
				list_.RemoveAt(id);
				Render(picture_box_);
			}
		}
		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		public void DeleteGroup(String group)
		{
			Int32 i;

			if (list_ != null)
			{
				for (i = 0; i < list_.Count; i++)
				{
					if (list_[i].Group == group)
					{
						list_.RemoveAt(i);
						i = -1;
					}
				}
				Render(picture_box_);
			}
		}
		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		public void Delete(Int32 id)
		{
			if (list_ != null && id < list_.Count)
			{
				list_.RemoveAt(id);
				Render(picture_box_);
			}
		}
		// -----------------------------------------------------------------------------
		/**
	 
		*/
		// -----------------------------------------------------------------------------
		public Int32 Config(String name, String group, Color color, Int32 pen_width, CCircle.T_Circle_Type type, Int32 radius)
		{
		Int32 id;

			if ((id = Exist(name)) < 0)
			{
				Add(new CCircle (name, group, color, pen_width, type, radius, start_top_, picture_box_));
				id = list_.Count - 1;
			}
			else list_[id].Config_Style(color, pen_width, type, radius);
			return id;
		}
		// -----------------------------------------------------------------------------
		/**
		 
		*/
		// -----------------------------------------------------------------------------
		public void Pixels(Int32 id, Point data)
		{
			if (id >= 0 && id < list_.Count && data != null)
				list_[id].SetDataPixels(data);
		}
		// -----------------------------------------------------------------------------
		/**
 
        */
		// -----------------------------------------------------------------------------
		public Int32 Value(String name, PointF data)
		{
			Int32 id;

			if ((id = Exist(name)) < 0) list_[id].SetValue(data);
			return 0;
		}
		// -----------------------------------------------------------------------------
		/**
 
        */
		// -----------------------------------------------------------------------------
		public Int32 Value(String name, Int16 x, Int16 y)
		{
			Int32 id;

			if ((id = Exist(name)) < 0) list_[id].SetData(x, y);
			return 0;
		}
		// -----------------------------------------------------------------------------
		/**
 
        */
		// -----------------------------------------------------------------------------
		public Int32 Value(Int32 id, PointF data)
		{
			if (id >= 0 && id < list_.Count) list_[id].SetValue(data);
			return 0;
		}
		// -----------------------------------------------------------------------------
		/**
 
        */
		// -----------------------------------------------------------------------------
		public Int32 Value(Int32 id, Int16 x, Int16 y)
		{
			if (id >= 0 && id < list_.Count) list_[id].SetData(x, y);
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
		public Int32 Config_Style(String name, String group, Color color, Int32 pen_width, CCircle.T_Circle_Type type, Int32 radius)
		{
		Int32 id;

			if ((id = Exist(name)) < 0)
			{
				Add(new CCircle(name, group, color, pen_width, type, radius, start_top_, picture_box_));
				id = list_.Count - 1;
			}
			else list_[id].Config_Style(color, pen_width, type, radius);
			return id;
		}
		// -----------------------------------------------------------------------------
		/**
 
        */
		// -----------------------------------------------------------------------------
		public Int32 RangeValue_X(float min, float max)
		{
			foreach (CCircle element in list_)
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
			foreach (CCircle element in list_)
			{
				element.RangeValue_Y(min, max);
			}
			return 0;
		}
		// -----------------------------------------------------------------------------
		/**
 
        */
		// -----------------------------------------------------------------------------
		public Int32 RangeData_X(float min, float max)
		{
			foreach (CCircle element in list_)
			{
				element.RangeData_X(min, max);
			}
			return 0;
		}
		// -----------------------------------------------------------------------------
		/**
 
        */
		// -----------------------------------------------------------------------------
		public Int32 RangeData_Y(float min, float max)
		{
			foreach (CCircle element in list_)
			{
				element.RangeData_Y(min, max);
			}
			return 0;
		}
		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		public void SetStartTop(bool data)
		{
			start_top_ = data;
			foreach (CCircle element in list_) { element.StartTop = data; }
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
			//if (result < 0) return E.Log(E.PARAMETER);
			//else return result;
			return result;
		}
		// -----------------------------------------------------------------------------
		/**

        */
		// -----------------------------------------------------------------------------
		public void Render(PictureBox picture_box_)
		{
			foreach (CCircle element in list_)
			{
				if (element.Visible) element.Render(picture_box_);
			}
		}
		// -----------------------------------------------------------------------------
		/**

        */
		// -----------------------------------------------------------------------------
		public void PaintRange(float start_paint, float end_paint)
		{
			foreach (CCircle element in list_)
			{
				element.PaintRange(start_paint, end_paint);
			}
		}
		// -----------------------------------------------------------------------------
		/**

        */
		// -----------------------------------------------------------------------------
		public void ZoomReset()
		{
			foreach (CCircle element in list_)
			{
				element.ZoomReset();
			}
		}
		// -----------------------------------------------------------------------------
		/**
 
        */
		// -----------------------------------------------------------------------------
		[MethodImplAttribute(MethodImplOptions.AggressiveInlining)]
		public void Paint(object sender, PaintEventArgs e)
		{
			foreach (CCircle element in list_)
			{
				if (element.Visible) element.Paint(sender, e);
			}
		}
		// -----------------------------------------------------------------------------
		/**
	 
		*/
		// -----------------------------------------------------------------------------
		//public Int32 PaintRange (Int32 start_paint_sample, Int32 end_paint_sample)
		//{
		//	if (start_paint_sample < end_paint_sample && end_paint_sample - start_paint_sample < n_samples_)
		//	{
		//		start_paint_sample_ = start_paint_sample;
		//		end_paint_sample_ = end_paint_sample;
		//		foreach (CCircle element in list_)
		//		{
		//			element.PaintRange(start_paint_sample_, end_paint_sample_);
		//		}
		//	}
		//	return 0;
		//}

		#endregion Public Methods

		#region Private Methods

		#endregion Private Methods

	}
}

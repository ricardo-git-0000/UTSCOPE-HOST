using System;
using System.Collections.Generic;
using System.ComponentModel;
using System.Drawing;
using System.Drawing.Imaging;
using System.Linq;
using System.Text;
using System.Threading;
using System.Threading.Tasks;
using System.Windows.Forms;
using System.Windows.Media;
using UTGraph.TOOLS;
using WinGraph;

namespace UTGraph
{

	public class Thread_UpdatePolygon
	{
		#region Fields

		private Int32 error_ = 0;
		private Thread handle_;
		private bool update_data_ = false;
		private Func<bool, Int32> ThreadFunction_ = null;

		#endregion Fields

		#region Properties

		public Int32 Error { get => error_; }
		public Thread Handle { get => handle_; }

		#endregion Properties

		#region Public Methods

		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		public Thread_UpdatePolygon(Func<bool, Int32> ThreadFunction, bool update_data)
		{
			update_data_ = update_data;
			ThreadFunction_ = ThreadFunction;
			handle_ = new Thread(ThreadProcess);
			handle_.Start();
		}

		#endregion Public Methods

		#region Private Methods

		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		private void ThreadProcess()
		{
			try
			{
				if (ThreadFunction_ != null) ThreadFunction_(update_data_);
			}
			catch (ThreadAbortException)
			{
			}
			catch (Exception excepcion)
			{
				TopMostMessageBox.Show(excepcion.ToString(), "UpdatePolygon() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
			}
			finally
			{
				handle_ = null;
			}
		}

		#endregion Private Methods
	}

	public class CDataPolygon
	{
		#region Data Types

		#endregion Data Types

		#region Fields

		private Point pixel_ = new Point(-1, -1);
		private Point position_ = new Point(-1, -1);
		private Int32 sample_index_ = -1;
		private Int16 data_raw_ = 0;
		private float data_value_ = 0;
		private bool error_ = true;
		private bool threshold_ = false;
		private bool[,] is_adjacent_ = new bool[3,3];
		private Int16[,] data_raw_adjacent_ = new Int16[3, 3];
		private float[,] data_value_adjacent_ = new float[3, 3];
		private Int32 id_area_ = -1;
		private Int32 id_border_ = -1;

		#endregion Fields

		#region Properties

		public Point Pixel { get => pixel_; set => pixel_ = value; }
		public Point Position { get => position_; set => position_ = value; }
		public Int32 SampleIndex { get => sample_index_; set => sample_index_ = value; }
		public Int16 DataRaw { get => data_raw_; set => data_raw_ = value; }
		public float DataValue { get => data_value_; set => data_value_ = value; }
		public bool Error { get => error_; set => error_ = value; }
		public bool Threshold { get => threshold_; set => threshold_ = value; }
		public Int32 IdArea { get => id_area_; set => id_area_ = value; }
		public Int32 IdBorder { get => id_border_; set => id_border_ = value; }

		#endregion Properties

		#region Public Methods

		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		public CDataPolygon()
		{
			Int32 i, j;

			for (i = 0; i < is_adjacent_.GetLength(0); i++)
				for (j = 0; j < is_adjacent_.GetLength(1); j++)
					is_adjacent_[i, j] = false;

			for (i = 0; i < data_raw_adjacent_.GetLength(0); i++)
				for (j = 0; j < data_raw_adjacent_.GetLength(1); j++)
					data_raw_adjacent_[i, j] = 0;

			for (i = 0; i < data_value_adjacent_.GetLength(0); i++)
				for (j = 0; j < data_value_adjacent_.GetLength(1); j++)
					data_value_adjacent_[i, j] = 0;
		}
		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		public CDataPolygon(CDataPolygon src)
		{
			Copy(src);
		}		
		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		public void Copy(CDataPolygon src)
		{
			Int32 i, j;

			if (src != null) 
			{
				pixel_ = src.Pixel;
				position_ = src.Position;
				sample_index_ = src.SampleIndex;
				data_raw_ = src.DataRaw;
				data_value_ = src.DataValue;
				error_ = src.Error;
				threshold_ = src.Threshold;
				for (i = 0; i < is_adjacent_.GetLength(0); i++)
					for (j = 0; j < is_adjacent_.GetLength(1); j++)
						is_adjacent_[i, j] = src.IsAdjacent(i, j);

				for (i = 0; i < data_raw_adjacent_.GetLength(0); i++)
					for (j = 0; j < data_raw_adjacent_.GetLength(1); j++)
						data_raw_adjacent_[i, j] = src.DataRaw_Adjacent(i, j); ;

				for (i = 0; i < data_value_adjacent_.GetLength(0); i++)
					for (j = 0; j < data_value_adjacent_.GetLength(1); j++)
						data_value_adjacent_[i, j] = src.DataValue_Adjacent(i, j);
			}
		}
		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		public bool IsAdjacent(Int32 x, Int32 y)
		{
			bool result = false;
			Int32 i, j;

			if (x == -1) i = 0;
			else if (x == 1) i = 2;
			else i = 0;

			if (y == -1) j = 0;
			else if (y == 1) j = 2;
			else j = 0;

			if (i < is_adjacent_.GetLength(0) && j < is_adjacent_.GetLength(1))
				result = is_adjacent_[i, j];
			return result;
		}
		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		public void IsAdjacent(Int32 x, Int32 y, bool data)
		{
			Int32 i, j;

			if (x == -1) i = 0;
			else if (x == 1) i = 2;
			else i = 0;

			if (y == -1) j = 0;
			else if (y == 1) j = 2;
			else j = 0;

			if (i < is_adjacent_.GetLength(0) && j < is_adjacent_.GetLength(1))
				is_adjacent_[i, j] = data;
		}
		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		public Int16 DataRaw_Adjacent(Int32 x, Int32 y)
		{
			Int16 result = 0;
			Int32 i, j;

			if (x == -1) i = 0;
			else if (x == 1) i = 2;
			else i = 0;

			if (y == -1) j = 0;
			else if (y == 1) j = 2;
			else j = 0;

			if (i < data_raw_adjacent_.GetLength(0) && j < data_raw_adjacent_.GetLength(1))
				result = data_raw_adjacent_[i, j];
			return result;
		}
		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		public void DataRaw_Adjacent(Int32 x, Int32 y, Int16 data)
		{
			Int32 i, j;

			if (x == -1) i = 0;
			else if (x == 1) i = 2;
			else i = 0;

			if (y == -1) j = 0;
			else if (y == 1) j = 2;
			else j = 0;

			if (i < data_raw_adjacent_.GetLength(0) && j < data_raw_adjacent_.GetLength(1))
				data_raw_adjacent_[i, j] = data;
		}
		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		public float DataValue_Adjacent(Int32 x, Int32 y)
		{
			float result = 0;
			Int32 i, j;

			if (x == -1) i = 0;
			else if (x == 1) i = 2;
			else i = 0;

			if (y == -1) j = 0;
			else if (y == 1) j = 2;
			else j = 0;

			if (i < data_value_adjacent_.GetLength(0) && j < data_value_adjacent_.GetLength(1))
				result = data_value_adjacent_[i, j];
			return result;
		}
		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		public void DataValue_Adjacent(Int32 x, Int32 y, float data)
		{
			Int32 i, j;

			if (x == -1) i = 0;
			else if (x == 1) i = 2;
			else i = 0;

			if (y == -1) j = 0;
			else if (y == 1) j = 2;
			else j = 0;

			if (i < data_value_adjacent_.GetLength(0) && j < data_value_adjacent_.GetLength(1))
				data_value_adjacent_[i, j] = data;
		}

		#endregion Public Methods

		#region Private Methods

		#endregion Private Methods

	}

	public class CArea
	{
		#region Data Types
		public struct T_Data
		{
			public Int32 sample_index;
			public Point position;
			public Int16 data_raw;
			public float data_value;
		}

		public struct T_Maximum
		{
			public Int32 index_outline_1;
			public Int32 index_outline_2;
			public Point point_outline_1;
			public Point point_outline_2;
			public float value;
		}

		public struct T_Outline
		{
			public List<Point> line;
			public List<Point> data;
			public T_Maximum max_distance;
		}

		#endregion Data Types

		#region Fields

		private Int32 id_;
		private List<Point> pixels_ = new List<Point>();
		private List<T_Data> data_ = new List<T_Data>();
		//private List<Point> outline_ = new List<Point>();
		private T_Outline outline_ = new T_Outline { line = new List<Point>(), data = new List<Point>() };
		private System.Drawing.Color color_outline_ = System.Drawing.Color.Black;
		private System.Drawing.Color color_area_ = System.Drawing.Color.Black;
		private bool selected_ = false;
		private T_Maximum maximum_distance_;

		#endregion Fields

		#region Properties
		public Int32 Id { get => id_; set => id_ = value; }
		public List<Point> Pixels { get => pixels_; }
		public T_Outline Outline { get => outline_; }
		public Int32 DataNumber { get => data_.Count; }

		public System.Drawing.Color ColorOutLine { get => color_outline_; set => color_outline_ = value; }
		public System.Drawing.Color ColorArea { get => color_area_; set => color_area_ = value; }
		public bool Selected { get => selected_; set => selected_ = value; }

		public T_Maximum MaximumDistance { get => maximum_distance_; }

		#endregion Properties

		#region Public Methods

		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		public CArea(Int32 id)
		{
			id_ = id;
		}
		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		public void AddData(Point position, Int32 sample_index, Int16 data_raw, float data_value)
		{
			if (!data_.Any(p => p.sample_index == sample_index))
				data_.Add(new T_Data { position = position, sample_index = sample_index, data_raw = data_raw, data_value = data_value });
		}
		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		public float GetArea(float x_resolution, float y_resolution)
		{
			float  result = 0;
			List<T_Data> data;
			List<Int32> y_data;
			var linq = new List<T_Data>();


			//public static IEnumerable<IEnumerable<T>> Consecutives<T>(this IEnumerable<T> numbers, int ranges, Func<T, bool> predicate)
			//{
			//	var ordered = numbers.OrderBy(a => a);
			//	return ordered.Where(predicate)
			//				  .Select((element, i) => ordered.Skip(i * ranges).Take(ranges))
			//				  .TakeWhile(Enumerable.Any);
			//}






			//				//new T_Data() 
			//				//{ 
			//				//	sample_index = g.Key,
			//				//	position;
			//				//	data_raw;
			//				//	data_value;
			//				//};

			//y_order = data_. OrderBy(o => o.position.Y).ToList();
			y_data = data_.Select(s => s.position.Y).Distinct().OrderBy(o => o).ToList();
			foreach (Int32 y in y_data)
			{
				data = data_.Where(s => s.position.Y == y).ToList();



				//var valores = new List<T_Data>();// { 1, 2, 3, 4, 5, 6, 7, 8, 9 };
				////var suma = valores.Sum();
				//var pares = valores.Where(x => x.sample_index % 2 == 0).ToList();
				//pares[0].


				//linq = from item in data_
				//		 where item.position.Y == y
				//		 group item by item.position.X into item_group
				//		 //where item_group.Count() > 2
				//		 orderby item_group.Key
				//		 select item_group;

			}

			//var g1 = from item in data_
			//	 group item by item.position.Y into item_group
			//	 orderby item_group.Key
			//	 select item_group;

			//foreach (var y in g1)
			//{
			//	var g2 = from item in data_
			//			 where item.position.Y == y
			//			 group item by item.position.X into item_group
			//			 //where item_group.Count() > 2
			//			 orderby item_group.Key
			//			 select item_group;


			//}

			//List<T_Data> x = new List<T_Data>();

			//x = data_.OrderBy(o => o.position.X).ToList();
			//x = data_.Select(s => s.position.X).Distinct().OrderBy(o => o).ToList();
			//y = data_.Select(s => s.position.Y).Distinct().OrderBy(o => o).ToList();

			//return (x.Max() - x.Min()) * (y.)

			//foreachif (!data_.Any(p => p.sample_index == sample_index))
			//	data_.Add(new T_Data { position = position, sample_index = sample_index, data_raw = data_raw, data_value = data_value });
			return result;
		}
		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		public void Clear()
		{
			data_.Clear();
			pixels_.Clear();
			outline_.line.Clear();
			outline_.data.Clear();
		}
		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		static void RemoveDuplicatesPoints(ref List<Point> myObjectList)
		{
			HashSet<Point> set = new HashSet<Point>();
			List<Point> cleanedList = new List<Point>(myObjectList.Count);

			foreach (Point obj in myObjectList)
			{
				if (!set.Contains(obj))
				{
					set.Add(obj);
					cleanedList.Add(obj);
				}
			}
			myObjectList = cleanedList;
		}
		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		static void RemoveDuplicatesData(ref List<T_Data> myObjectList)
		{
			HashSet<T_Data> set = new HashSet<T_Data>();
			List<T_Data> cleanedList = new List<T_Data>(myObjectList.Count);

			foreach (T_Data obj in myObjectList)
			{
				if (!set.Contains(obj))
				{
					set.Add(obj);
					cleanedList.Add(obj);
				}
			}
			myObjectList = cleanedList;
		}
		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		public void UpdateMaxDistance()
		{
			Int32 i, j;
			float data_float;

			maximum_distance_.value = 0;
			//RemoveDuplicatesData(ref data_);
			//for (i = 0; i < outline_.data.Count; i++)
			//{
			//	for (j = i + 1; j < outline_.data.Count; j++)
			//	{
			//		data_float = (float)Math.Sqrt(Math.Pow(outline_.data[j].X - outline_.data[i].X, 2) + Math.Sqrt(Math.Pow(outline_.data[j].Y - outline_.data[i].Y, 2)));
			//		if (data_float > maximum_distance_.value)
			//		{
			//			maximum_distance_.value = data_float;
			//		}
			//	}
			//}
			for (i=0; i<outline_.line.Count; i++)
			{
				for (j = i + 1; j < outline_.line.Count; j++)
				{
					data_float = (float)Math.Sqrt(Math.Pow(outline_.data[j].X - outline_.data[i].X, 2) + Math.Sqrt(Math.Pow(outline_.data[j].Y - outline_.data[i].Y, 2)));
					if (data_float > maximum_distance_.value)
					{
						maximum_distance_.value = data_float;
						maximum_distance_.index_outline_1 = i;
						maximum_distance_.index_outline_2 = j;
						maximum_distance_.point_outline_1 = outline_.line[i];
						maximum_distance_.point_outline_2 = outline_.line[j];
					}
				}
			}
		}
		//// -----------------------------------------------------------------------------
		///**

		//      */
		//// -----------------------------------------------------------------------------
		//public Int32 DataNumber()
		//{
		//	//List<T_Data> sorted = new List<T_Data>();
		//	//data_.OrderBy(o => o.sample_index);

		//	//var sorted = data_.GroupBy(t => t.sample_index).ToList();
		//	//int kk = sorted.Where(t => t.Count() != 1);

		//	foreach (T_Data data in data_)
		//	{
		//		if (!cart_list.any(p => p.sample_index == data.sample_index))
		//		{
		//			cart_list.add(data);
		//		}
		//	}


		//	//var duplicates = data_.GroupBy(s => s.sample_index).Where(g => g.Count() > 1).Select(g => g.Key);

		//	//data_.Add(new T_Data { position = position, sample_index = sample_index, data_raw = data_raw, data_value = data_value });
		//	return 0;
		//}

		#endregion Public Methods

		#region Private Methods

		#endregion Private Methods

	}

	public class CPolygon
    {
		#region Data Types

		public struct T_SquarePolygon
		{
			public Int32 idx_polygon;
			public Int32 x_data;
			public Int32 y_data;
			public Int32 id_area;
			//public List<Int32> multiple_area;
			public bool threshold;
			public Int32 id_border;
		}

		#endregion Data Types

		#region Fields

		private List<CDataPolygon> pixels_data_index_ = new List<CDataPolygon>();
		private List<CDataPolygon> polygon_points_ = new List<CDataPolygon>();
		private List<CDataPolygon> polygon_points_origin_ = new List<CDataPolygon>();
		private List<Point> polygon_pixels_ = new List<Point>();
		private List<float> constant_ = new List<float>();
		private List<float> multiple_ = new List<float>();
		private T_SquarePolygon[,] square_polygon_pixels_ = null;
		private CDataPolygon[,] square_polygon_data_ = null;
		private List<CArea> areas_pixel_ = new List<CArea>();
		private List<CArea> areas_data_ = new List<CArea>();

		private Int32 x_pixel_min_;
		private Int32 x_pixel_max_;
		private Int32 y_pixel_min_;
		private Int32 y_pixel_max_;
		private Int32 x_size_pixels_;
		private Int32 y_size_pixels_;

		private Int32 x_position_min_;
		private Int32 x_position_max_;
		private Int32 y_position_min_;
		private Int32 y_position_max_;
		private Int32 x_size_data_;
		private Int32 y_size_data_;

		//private List<List<CDataPolygon>> threshold_areas_ = new List<List<CDataPolygon>>();
		private float threshold_ = 0;

		private List<List<Int32>> similar_areas_pixel_ = new List<List<int>>();
		private List<List<Int32>> similar_areas_data_ = new List<List<int>>();

		Func<Point, CDataPolygon> PixelToDataIndex_ = null;
		Func<Point, CDataPolygon> PositionToDataIndex_ = null;
		Func<Point, bool, Point> PositionToPixel_ = null;
		Func<Point> PixelMin_ = null;
		Func<Point> PixelMax_ = null;

		System.Drawing.Color selected_color_ = System.Drawing.Color.Black;
		System.Drawing.Color unselected_color_ = System.Drawing.Color.White;

		private String status_progress_str_ = "";
		//private Int32 status_progress_ = 0;
		private Int32 status_progress_max_ = 0;
		//private Int32 status_progress_x_max_ = 0;
		//private Int32 status_progress_y_max_ = 0;
		//private Int32 status_progress_steps_max_ = 0;
		private Int32 status_progress_value_ = 0;
		//private Int32 status_progress_x_value_ = 0;
		//private Int32 status_progress_y_value_ = 0;
		//private Int32 status_progress_steps_value_ = 0;
		//FormStatusProgress_UpdatePolygon form_status_ = null;

		private bool updating_ = false;
		//private bool painting_ = false;
		private bool terminate_ = false;

		private Action stop_ = null;
		private Action start_ = null;

		Thread_UpdatePolygon thread_ = null;
		FormStatusProgress_UpdatePolygon form_ = null;

		#endregion Fields

		#region Properties

		public Int32 X_PixelMin { get => x_pixel_min_; }
		public Int32 Y_PixelMin { get => y_pixel_min_; }
		public Int32 X_PixelMax { get => x_pixel_max_; }
		public Int32 Y_PixelMax { get => y_pixel_max_; }
		public Int32 X_PositionMin { get => x_position_min_; }
		public Int32 Y_PositionMin { get => y_position_min_; }
		public Int32 X_PositionMax { get => x_position_max_; }
		public Int32 Y_PositionMax { get => y_position_max_; }

		public float Threshold { get => threshold_; set => threshold_ = value; }

		public List<CArea> AreasPixel { get => areas_pixel_; }
		public List<CArea> AreasData { get => areas_data_; }

		public bool Terminate { get => terminate_; set => terminate_ = updating_ ?  value : false; }
		public bool Updating { get => updating_; set => updating_ = value; }

		#endregion Properties

		#region Public Methods

		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		public CPolygon (	Func<Point, CDataPolygon> PixelToDataIndexFunction,
							Func<Point, CDataPolygon> PositionToDataIndexFunction,
							Func<Point, bool, Point> PositionToPixelFunction, 
							Func<Point> PixelMinFunction, 
							Func<Point> PixelMaxFunction,
							Action stop,
							Action start)
        {
			PixelToDataIndex_ = PixelToDataIndexFunction;
			PositionToDataIndex_ = PositionToDataIndexFunction;
			PositionToPixel_ = PositionToPixelFunction;
			PixelMin_ = PixelMinFunction;
			PixelMax_ = PixelMaxFunction;
			stop_ = stop;
			start_ = start;
		}
		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		public List<CDataPolygon> PixelsDataIndex()
		{
			List<CDataPolygon> result = new List<CDataPolygon>();
			Int32 x, y;

			for (x=0; x< square_polygon_data_.GetLength(0); x++)
			{
				for (y = 0; y < square_polygon_data_.GetLength(1); y++)
				{
					if (square_polygon_data_[x, y] != null) result.Add(square_polygon_data_[x, y]);
				}
			}
			return result;
		}
		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		public void Add(Point pixel)
		{
			CDataPolygon pixel_data_index = new CDataPolygon();

			polygon_pixels_.Add(pixel);
			pixel_data_index = PixelToDataIndex_(pixel);
			polygon_points_.Add(pixel_data_index);
			polygon_points_origin_.Add(pixel_data_index);
		}
		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		public CArea.T_Maximum GetAreaMaximumDistancePixel(Int32 id_area)
		{
			CArea.T_Maximum result = new CArea.T_Maximum { value = 0, index_outline_1 = 0, index_outline_2 = 0 };

			if (id_area < areas_pixel_.Count) result = areas_pixel_[id_area].MaximumDistance;
			return result;
		}
		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		public CArea.T_Maximum GetAreaMaximumDistanceData(Int32 id_area)
		{
			CArea.T_Maximum result = new CArea.T_Maximum { value = 0, index_outline_1 = 0, index_outline_2 = 0 };

			if (id_area < areas_data_.Count) result = areas_data_[id_area].MaximumDistance;
			return result;
		}
		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		public void SetAreaColorPixel(System.Drawing.Color color, Int32 id_area)
		{
			if (id_area < areas_pixel_.Count)
			{
				areas_pixel_[id_area].ColorArea = color;
				areas_pixel_[id_area].ColorOutLine = color;
			}
		}
		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		public void ResetSelectedArea()
		{
			foreach (CArea item in areas_pixel_)
			{
				item.Selected = false;
				item.ColorArea = unselected_color_;
				item.ColorOutLine = unselected_color_;
			}
		}
		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		public void SelectedAreaPixel(bool data, Int32 id_area)
		{
			if (id_area < areas_pixel_.Count)
			{
				areas_pixel_[id_area].Selected = data;
				areas_pixel_[id_area].ColorArea = selected_color_;
				areas_pixel_[id_area].ColorOutLine = selected_color_;
			}

		}
		// -----------------------------------------------------------------------------
		/**
			 
		*/
		// -----------------------------------------------------------------------------
		public void Paint(Graphics graph, Bitmap image)
		{
			if (Updating) return;
			//painting_ = true;
			if (polygon_pixels_.Count > 1) graph.DrawPolygon(Pens.Blue, polygon_pixels_.ToArray());

			Random r = new Random();
			foreach (CArea area in areas_pixel_)
			{
				if (area.Selected)
				{
					if (area.ColorArea == selected_color_) area.ColorOutLine = area.ColorArea = unselected_color_;
					else area.ColorOutLine = area.ColorArea = selected_color_;
				}
				else area.ColorOutLine = area.ColorArea = unselected_color_;
				foreach (Point point in area.Pixels)
				{
					if (point.X > 0 && point.X <= image.Width && point.Y > 0 && point.Y <= image.Height)
						image.SetPixel(point.X, point.Y, area.ColorArea);
				}
				foreach (Point point in area.Outline.line)
				{
					if (point.X > 0 && point.X <= image.Width && point.Y > 0 && point.Y <= image.Height)
						image.SetPixel(point.X, point.Y, area.ColorOutLine);
				}

				//color = System.Drawing.Color.FromArgb(r.Next(0, 255), r.Next(0, 255), r.Next(0, 255));
				//foreach (Point point in area.Pixels)
				//	image.SetPixel(point.X, point.Y, color);

				//color = System.Drawing.Color.FromArgb(r.Next(0, 255), r.Next(0, 255), r.Next(0, 255));
				//foreach (Point point in area.Outline)
				//	image.SetPixel(point.X, point.Y, color);
			}

			//foreach (List<Point> area in areas_border_)
			//{
			//	color = System.Drawing.Color.FromArgb(r.Next(0, 255), r.Next(0, 255), r.Next(0, 255));
			//	foreach (Point point in area)
			//		image.SetPixel(point.X, point.Y, color);
			//}
			//foreach (CDataPolygon item in pixels_data_index_) 
			//	image.SetPixel(item.Pixel.X, item.Pixel.Y, System.Drawing.Color.Red);

			//x_size = square_polygon_pixels_.GetLength(0);
			//y_size = square_polygon_pixels_.GetLength(1);
			//for (x = 0; x < x_size; x++)
			//{
			//	for (y = 0; y < y_size; y++)
			//	{
			//		if (square_polygon_pixels_[x, y].threshold)
			//			image.SetPixel(pixels_data_index_[square_polygon_pixels_[x, y].idx_polygon].Pixel.X, pixels_data_index_[square_polygon_pixels_[x, y].idx_polygon].Pixel.Y, System.Drawing.Color.Red);
			//	}
			//}
			//painting_ = false;
		}
		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		public void PaintLines(Graphics graph, Int32 new_point_x = -1, Int32 new_point_y = -1)
		{
			if (polygon_pixels_.Count > 1)
			{
				graph.DrawLines(Pens.Blue, polygon_pixels_.ToArray());
				if (areas_pixel_.Count > 0)
				{
					foreach (CArea item in areas_pixel_)
					{
						if (item.MaximumDistance.value > 0)
							graph.DrawLine(Pens.Blue, item.MaximumDistance.point_outline_1, item.MaximumDistance.point_outline_2);
					}
				}
			}
			if (polygon_pixels_.Count > 0 && new_point_x >= 0 && new_point_y >= 0)
			{
				using (System.Drawing.Pen dashed_pen = new System.Drawing.Pen(System.Drawing.Color.Green))
				{
					dashed_pen.DashPattern = new float[] { 3, 3 };
					graph.DrawLine(dashed_pen, polygon_pixels_[polygon_pixels_.Count - 1], new Point(new_point_x, new_point_y));
				}
			}
		}
		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		public void Resize()
		{
			Point pixel_min, pixel_max;

			if (PositionToPixel_ != null)
			{
				foreach (CDataPolygon item in polygon_points_)
				{
					item.Pixel = PositionToPixel_(item.Position, false);
					if (PixelMin_ != null && PixelMax_ != null)
					{
						pixel_min = PixelMin_();
						pixel_max = PixelMax_();
						if (item.Pixel.X < pixel_min.X) item.Pixel = new Point(pixel_min.X, item.Pixel.Y);
						if (item.Pixel.Y < pixel_min.Y) item.Pixel = new Point(item.Pixel.X, pixel_min.Y);
						if (item.Pixel.X > pixel_max.X) item.Pixel = new Point(pixel_max.X, item.Pixel.Y);
						if (item.Pixel.Y > pixel_max.Y) item.Pixel = new Point(item.Pixel.X, pixel_max.Y);
						//if (item.Pixel.X == 0) item.Pixel = new Point(PixelMin_().X, item.Pixel.Y);					
						//if (item.Pixel.Y == 0) item.Pixel = new Point(item.Pixel.X, PixelMin_().Y);
					}
				}
				polygon_pixels_.Clear();
				foreach (CDataPolygon item in polygon_points_) polygon_pixels_.Add(item.Pixel);
				//UpdatePixelsPolygon();// false);
				UpdatePolygon();
			}
		}
		// -----------------------------------------------------------------------------
		/**
	 
		*/
		// -----------------------------------------------------------------------------
		public Int32 PointsNumber()
		{
			Int32 result = 0;

			if (polygon_pixels_ != null) result = polygon_pixels_.Count;
			return result;
		}
		// -----------------------------------------------------------------------------
		/**

		 */
		// -----------------------------------------------------------------------------
		public void UpdatePolygon(bool update_data = true)
		{
			Int32 result = 0;
			IAsyncResult async_result;
			//Action action = () => { while ((thread_ != null && thread_.Handle != null && thread_.Handle != null) ? thread_.Handle.IsAlive : false) ; };
			Action action = () => { while (thread_ != null && thread_.Handle != null && thread_.Handle != null) ; };

			if (stop_ != null) stop_();

			Terminate = true;
			async_result = action.BeginInvoke(null, null);
			if (!async_result.AsyncWaitHandle.WaitOne(100000))
			{
				MessageBox.Show("Error Timoeut", "Updating Polygon", MessageBoxButtons.OK, MessageBoxIcon.Error);
				return;
			}
			Terminate = false;

			try
			{
				Updating = true;
				//using (FormStatusProgress_LoadFileAcquisition form = new FormStatusProgress_LoadFileAcquisition(100))
				//using (Thread_LoadFileAcquisition thread = new Thread_LoadFileAcquisition(file))
				{
					if (form_ != null && !form_.IsDisposed) form_.Close(); 
					form_ = new FormStatusProgress_UpdatePolygon();
					form_.SetMessage("Updating Polygon...");
					form_.Show();
					thread_ = new Thread_UpdatePolygon(UpdatePixelsPolygon, update_data);

					while (thread_ != null && thread_.Handle != null && thread_.Handle.IsAlive)
					{
						form_.SetProgress(status_progress_value_, status_progress_max_);
						form_.SetMessage(status_progress_str_);
						if (!Terminate) Application.DoEvents();
						if (form_.IsDisposed) return;
					}
				}
			}
			catch (Exception excepcion)
			{
				TopMostMessageBox.Show(excepcion.ToString(), "UpdatePolygon() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
			}
			finally
			{
				form_.Close();
				if (thread_ != null)
				{
					if (thread_.Handle != null && thread_.Handle.IsAlive)
					{
						thread_.Handle.Abort();
						thread_.Handle.Join();
					}
					result = thread_.Error;
				}
				Updating = false;
			}
			if (start_ != null) start_();

			//return result;
		}
		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		public Int32 UpdatePixelsPolygon(bool update_data = true)
		{
			Int32 x, y, x_pixel, y_pixel, x_data, y_data;
			CDataPolygon pixel_data_index = new CDataPolygon();
			Point point;

			x_pixel_min_ = Int32.MaxValue;
			x_pixel_max_ = 0;
			y_pixel_min_ = Int32.MaxValue;
			y_pixel_max_ = 0;
			foreach (Point item in polygon_pixels_)
			{
				x_pixel_min_ = x_pixel_min_ < (Int32)item.X ? x_pixel_min_ : (Int32)item.X;
				y_pixel_min_ = y_pixel_min_ < (Int32)item.Y ? y_pixel_min_ : (Int32)item.Y;
				x_pixel_max_ = x_pixel_max_ > (Int32)item.X ? x_pixel_max_ : (Int32)item.X;
				y_pixel_max_ = y_pixel_max_ > (Int32)item.Y ? y_pixel_max_ : (Int32)item.Y;
			}
			pixel_data_index = PixelToDataIndex_(new Point(x_pixel_min_, y_pixel_min_));
			x_position_min_ = pixel_data_index.Position.X;
			y_position_min_ = pixel_data_index.Position.Y;

			pixel_data_index = PixelToDataIndex_(new Point(x_pixel_max_, y_pixel_max_));
			x_position_max_ = pixel_data_index.Position.X;
			y_position_max_ = pixel_data_index.Position.Y;

			x_size_pixels_ = X_PixelMax - X_PixelMin;
			y_size_pixels_ = Y_PixelMax - Y_PixelMin;
			x_size_data_ = X_PositionMax - X_PositionMin;
			y_size_data_ = Y_PositionMax - Y_PositionMin;

			square_polygon_pixels_ = new T_SquarePolygon[x_size_pixels_, y_size_pixels_];

			if (update_data)
			{
				square_polygon_data_ = new CDataPolygon[x_size_data_, y_size_data_];

				// Inicializa el rectángulo de datos
				for (x = 0; x < x_size_data_; x++)
				{
					for (y = 0; y < y_size_data_; y++) square_polygon_data_[x, y] = null;
				}
			}

			// Inicializa el rectángulo de pixels
			for (x = 0; x < x_size_pixels_; x++)
			{
				for (y = 0; y < y_size_pixels_; y++)
				{
					square_polygon_pixels_[x, y].idx_polygon = -1;
					square_polygon_pixels_[x, y].x_data = -1;
					square_polygon_pixels_[x, y].y_data = -1;
					square_polygon_pixels_[x, y].id_area = -1;
					square_polygon_pixels_[x, y].threshold = false;
					square_polygon_pixels_[x, y].id_border = -1;
					//square_polygon_pixels_[x, y].multiple_area = new List<Int32>();
				}
			}

			if (PixelToDataIndex_ != null && PixelToDataIndex_ != null)
			{
				//precalc_values();
				for (x = x_pixel_min_; x < x_pixel_max_; x++)
				{
					for (y = y_pixel_min_; y < y_pixel_max_; y++)
					{
						if (pointInPolygon(x, y))
						{
							pixel_data_index = PixelToDataIndex_(new Point(x, y));
							if (!pixel_data_index.Error)
							{
								x_pixel = x - X_PixelMin;
								y_pixel = y - Y_PixelMin;
								x_data = pixel_data_index.Position.X - X_PositionMin;
								y_data = pixel_data_index.Position.Y - Y_PositionMin;
								if (x_data >= 0 && x_data < x_size_data_ && y_data >= 0 && y_data < y_size_data_ &&
									x_pixel >= 0 && x_pixel < x_size_pixels_ && y_pixel >= 0 && y_pixel < y_size_pixels_)
								{
									//square_polygon_data_[x_data, y_data] = new CDataPolygon(pixel_data_index);
									square_polygon_pixels_[x_pixel, y_pixel].x_data = x_data;
									square_polygon_pixels_[x_pixel, y_pixel].y_data = y_data;
								}
							}
						}
					}
				}
			}

			if (update_data && PositionToDataIndex_ != null && PositionToPixel_ != null)
			{
				//status_progress_x_max_ = x_position_max_;
				//status_progress_y_max_ = y_position_max_;
				status_progress_max_ = (y_position_max_ - y_position_min_) * (x_position_max_ - x_position_min_);
				for (status_progress_value_ = 0, x = x_position_min_; x < x_position_max_; x++)
				{
					//status_progress_x_value_ = x;
					for (y = y_position_min_; y < y_position_max_; y++, status_progress_value_++)
					{
						//status_progress_y_value_ = y;
						status_progress_str_ = String.Format("Getting Polygon Data ({0},{1}/{2},{3})...", x, y, x_position_max_, y_position_max_);
						point = PositionToPixel_(new Point(x, y), false);
						if (pointInPolygon(point.X, point.Y))
						{
							pixel_data_index = PositionToDataIndex_(new Point(x, y));
							if (!pixel_data_index.Error)
							{
								x_pixel = point.X - X_PixelMin;
								y_pixel = point.Y - Y_PixelMin;
								x_data = x - X_PositionMin;
								y_data = y - Y_PositionMin;
								if (x_data >= 0 && x_data < x_size_data_ && y_data >= 0 && y_data < y_size_data_ &&
									x_pixel >= 0 && x_pixel < x_size_pixels_ && y_pixel >= 0 && y_pixel < y_size_pixels_)
								{
									square_polygon_data_[x_data, y_data] = new CDataPolygon(pixel_data_index);
								}
							}
						}
					}
				}
			}

			UpdateThresholdAreas(update_data);

			return 0;
		}
		// -----------------------------------------------------------------------------
		/**

		*/
		// -----------------------------------------------------------------------------
		public void SetThreshold(float data)
		{
			threshold_ = data;
			//UpdatePixelsPolygon();
			UpdatePolygon();
			//UpdateThresholdAreas();
		}
		// -----------------------------------------------------------------------------
		/**

		*/
		// -----------------------------------------------------------------------------
		public void UpdateThresholdAreas(bool updata_data=true)
		{
			Int32 i, x, y, x_pixel, y_pixel, x_data, y_data, id_area, id_border, n_areas;
			List<CDataPolygon> threshold_area = new List<CDataPolygon>();
			List<Int32> areas_size = new List<Int32>();
			List<T_SquarePolygon> border = new List<T_SquarePolygon>();
			List<T_SquarePolygon> sorted_border = new List<T_SquarePolygon>();
			List<Int32> list_int = new List<Int32>();
			CArea area_pixel = null;
			bool new_area;

			//threshold_areas_.Clear();
			similar_areas_pixel_.Clear();
			areas_pixel_.Clear();
			if (updata_data)
			{
				similar_areas_data_.Clear();
				areas_data_.Clear();

				if (x_size_pixels_ > 0 && y_size_pixels_ > 0 && x_size_data_ > 0 && y_size_data_ > 0)
				{
					// Actualiza los datos que superan el umbral en los datos
					//status_progress_x_max_ = x_size_data_;
					//status_progress_y_max_ = y_size_data_;
					status_progress_max_ = y_size_data_ * x_size_data_;
					for (status_progress_value_ = 0, x_data = 0; !Terminate && x_data < x_size_data_; x_data++)
					{
						//status_progress_x_value_ = x_data;
						for (y_data = 0; !Terminate && y_data < y_size_data_; y_data++, status_progress_value_++)
						{
							//status_progress_y_value_ = y_data;
							status_progress_str_ = String.Format("Checking Threshold Polygon Data ({0},{1}/{2},{3})...",x_data, y_data, x_size_data_, y_size_data_);
							if (square_polygon_data_[x_data, y_data] != null)
								square_polygon_data_[x_data, y_data].Threshold = square_polygon_data_[x_data, y_data].DataValue <= threshold_ ? true : false;
						}
					}
					if (Terminate) return;

					// Y Open
					//status_progress_x_max_ = x_size_data_;
					//status_progress_y_max_ = y_size_data_;
					status_progress_max_ = y_size_data_ * x_size_data_;
					for (status_progress_value_ = 0, x_data = 0; !Terminate && x_data < x_size_data_; x_data++)
					{
						//status_progress_x_value_ = x_data;
						for (y_data = 1; !Terminate && y_data < y_size_data_ - 1; y_data++, status_progress_value_++)
						{
							//status_progress_y_value_ = y_data;
							status_progress_str_ = String.Format("Y Open Processing Polygon Data ({0},{1}/{2},{3})...", x_data, y_data, x_size_data_, y_size_data_);
							if (square_polygon_data_[x_data, y_data] != null && !square_polygon_data_[x_data, y_data].Threshold)
							{
								if (square_polygon_data_[x_data, y_data - 1] != null && square_polygon_data_[x_data, y_data - 1].Threshold)
								{
									square_polygon_data_[x_data, y_data].Threshold = true;
									y_data++;
								}
								else if (square_polygon_data_[x_data, y_data + 1] != null && square_polygon_data_[x_data, y_data + 1].Threshold)
									square_polygon_data_[x_data, y_data].Threshold = true;
							}
						}
					}
					if (Terminate) return;

					// X Open
					//status_progress_x_max_ = x_size_data_;
					//status_progress_y_max_ = y_size_data_;
					status_progress_max_ = y_size_data_ * x_size_data_;
					for (status_progress_value_ = 0, y_data = 0; !Terminate && y_data < y_size_data_; y_data++)
					{
						//status_progress_y_value_ = y_data;
						for (x_data = 1; !Terminate && x_data < x_size_data_ - 1; x_data++, status_progress_value_++)
						{
							//status_progress_x_value_ = x_data;
							status_progress_str_ = String.Format("X Open Processing Polygon Data ({0},{1}/{2},{3})...", x_data, y_data, x_size_data_, y_size_data_);
							if (square_polygon_data_[x_data, y_data] != null && !square_polygon_data_[x_data, y_data].Threshold)
							{
								if (square_polygon_data_[x_data - 1, y_data] != null && square_polygon_data_[x_data - 1, y_data].Threshold)
								{
									square_polygon_data_[x_data, y_data].Threshold = true;
									x_data++;
								}
								else if (square_polygon_data_[x_data + 1, y_data] != null && square_polygon_data_[x_data + 1, y_data].Threshold)
									square_polygon_data_[x_data, y_data].Threshold = true;
							}
						}
					}
					if (Terminate) return;

					// Y Close
					//status_progress_x_max_ = x_size_data_;
					//status_progress_y_max_ = y_size_data_;
					status_progress_max_ = y_size_data_ * x_size_data_;
					for (x_data = 0; !Terminate && x_data < x_size_data_; x_data++)
					{
						//status_progress_x_value_ = x_data;
						for (status_progress_value_ = 0, y_data = 1; !Terminate && y_data < y_size_data_ - 1; y_data++, status_progress_value_++)
						{
							//status_progress_y_value_ = y_data;
							status_progress_str_ = String.Format("Y Close Processing Polygon Data ({0},{1}/{2},{3})...", x_data, y_data, x_size_data_, y_size_data_);
							if (square_polygon_data_[x_data, y_data] != null && square_polygon_data_[x_data, y_data].Threshold)
							{
								if (square_polygon_data_[x_data, y_data - 1] != null && !square_polygon_data_[x_data, y_data - 1].Threshold)
								{
									square_polygon_data_[x_data, y_data].Threshold = false;
									y_data++;
								}
								else if (square_polygon_data_[x_data, y_data + 1] != null && !square_polygon_data_[x_data, y_data + 1].Threshold)
									square_polygon_data_[x_data, y_data].Threshold = false;
							}
						}
					}
					if (Terminate) return;

					// X Close
					//status_progress_x_max_ = x_size_data_;
					//status_progress_y_max_ = y_size_data_;
					status_progress_max_ = y_size_data_ * x_size_data_;
					for (status_progress_value_ = 0, y_data = 0; !Terminate && y_data < y_size_data_; y_data++)
					{
						//status_progress_y_value_ = y_data;
						for (x_data = 1; !Terminate && x_data < x_size_data_ - 1; x_data++, status_progress_value_++)
						{
							//status_progress_x_value_ = x_data;
							status_progress_str_ = String.Format("X Close Processing Polygon Data ({0},{1}/{2},{3})...", x_data, y_data, x_size_data_, y_size_data_);
							if (square_polygon_data_[x_data, y_data] != null && square_polygon_data_[x_data, y_data].Threshold)
							{
								if (square_polygon_data_[x_data - 1, y_data] != null && !square_polygon_data_[x_data - 1, y_data].Threshold)
								{
									square_polygon_data_[x_data, y_data].Threshold = false;
									x_data++;
								}
								else if (square_polygon_data_[x_data + 1, y_data] != null && !square_polygon_data_[x_data + 1, y_data].Threshold)
									square_polygon_data_[x_data, y_data].Threshold = false;
							}
						}
					}
					if (Terminate) return;
				}
			}

			// Actualiza los datos que superan el umbral en los pixels
			//status_progress_x_max_ = x_size_pixels_;
			//status_progress_y_max_ = y_size_pixels_;
			status_progress_max_ = x_size_pixels_ * y_size_pixels_;
			for (status_progress_value_ = 0, x_pixel = 0; !Terminate && x_pixel < x_size_pixels_; x_pixel++)
			{
				//status_progress_x_value_ = x_pixel;
				for (y_pixel = 0; !Terminate && y_pixel < y_size_pixels_; y_pixel++, status_progress_value_++)
				{
					//status_progress_y_value_ = y_pixel;
					status_progress_str_ = String.Format("Getting Threshold Pixels ({0},{1}/{2},{3})...", x_pixel, y_pixel, x_size_pixels_, y_size_pixels_);
					x = square_polygon_pixels_[x_pixel, y_pixel].x_data;
					y = square_polygon_pixels_[x_pixel, y_pixel].y_data;
					if (	x >= 0 &&	
							x < x_size_data_&& 
							y >= 0 && 
							y < y_size_data_ && 
							x < square_polygon_data_.GetLength(0) && 
							y < square_polygon_data_.GetLength(1) && 
							square_polygon_data_[x, y] != null)
						square_polygon_pixels_[x_pixel, y_pixel].threshold = square_polygon_data_[x, y].Threshold;		
				}
			}
			if (Terminate) return;

			// Marca áreas con datos contiguos en los pixeles
			//status_progress_x_max_ = x_size_pixels_;
			//status_progress_y_max_ = y_size_pixels_;
			status_progress_max_ = x_size_pixels_ * y_size_pixels_;
			for (status_progress_value_ = 0, id_area = -1, y = 1; !Terminate && y < y_size_pixels_ - 1; y++)
			{
				//status_progress_y_value_ = y;
				for (x = 1; !Terminate && x < x_size_pixels_ - 1; x++, status_progress_value_++)
				{
					//status_progress_x_value_ = x;
					status_progress_str_ = String.Format("Getting Contiguous Areas of Pixels ({0},{1}/{2},{3})...", x, y, x_size_pixels_, y_size_pixels_);
					if (square_polygon_pixels_[x, y].threshold && square_polygon_pixels_[x, y].id_area < 0)
					{
						if (square_polygon_pixels_[x - 1, y].id_area >= 0)
						{
							square_polygon_pixels_[x, y].id_area = square_polygon_pixels_[x - 1, y].id_area;
						}
						if (square_polygon_pixels_[x + 1, y].id_area >= 0)
						{
							if (square_polygon_pixels_[x, y].id_area >= 0 && square_polygon_pixels_[x, y].id_area != square_polygon_pixels_[x + 1, y].id_area)
								AddSimilarAreasPixel(square_polygon_pixels_[x, y].id_area, square_polygon_pixels_[x + 1, y].id_area);							
							square_polygon_pixels_[x, y].id_area = square_polygon_pixels_[x + 1, y].id_area;
						}
						if (square_polygon_pixels_[x, y - 1].id_area >= 0)
						{
							if (square_polygon_pixels_[x, y].id_area >= 0 && square_polygon_pixels_[x, y].id_area != square_polygon_pixels_[x, y - 1].id_area)
								AddSimilarAreasPixel(square_polygon_pixels_[x, y].id_area, square_polygon_pixels_[x, y - 1].id_area);
							square_polygon_pixels_[x, y].id_area = square_polygon_pixels_[x, y - 1].id_area;
						}
						if (square_polygon_pixels_[x, y + 1].id_area >= 0)
						{
							if (square_polygon_pixels_[x, y].id_area >= 0 && square_polygon_pixels_[x, y].id_area != square_polygon_pixels_[x, y + 1].id_area)
								AddSimilarAreasPixel(square_polygon_pixels_[x, y].id_area, square_polygon_pixels_[x, y + 1].id_area);
							square_polygon_pixels_[x, y].id_area = square_polygon_pixels_[x, y + 1].id_area;
						}
						if (square_polygon_pixels_[x, y].id_area < 0)
						{
							id_area++;
							square_polygon_pixels_[x, y].id_area = id_area;
						}
					}
				}
			}
			if (Terminate) return;
			n_areas = id_area + 1;

			// Agrupa areas y detecta los bordes en los pixeles
			for (new_area = false, id_border = i = 0; !Terminate && i < n_areas; i++)
			{
				list_int = GetSimilarAreasPixel(i);
				if (list_int.Count > 0 && areas_pixel_.Any(area => area.Id == list_int.Min()))
				{
					new_area = false;
					area_pixel = areas_pixel_.Where(area => area.Id == list_int.Min()).FirstOrDefault();
				}
				else
				{
					new_area = true;
					area_pixel = new CArea(i);
					id_border = 0;
				}

				//status_progress_x_max_ = x_size_pixels_;
				//status_progress_y_max_ = y_size_pixels_;
				status_progress_max_ = x_size_pixels_ * y_size_pixels_;
				for (status_progress_value_ = 0, x = 1; !Terminate && x < x_size_pixels_ - 1; x++)
				{
					//status_progress_x_value_ = x;
					for (y = 1; !Terminate && y < y_size_pixels_ - 1; y++, status_progress_value_++)
					{
						//status_progress_y_value_ = y;
						status_progress_str_ = String.Format("Getting Edges of the Pixels Area {0} ({1},{2}/{3},{4})...", i, x, y, x_size_pixels_, y_size_pixels_);
						if (square_polygon_pixels_[x, y].id_area == i)
						{
							x_data = square_polygon_pixels_[x, y].x_data;
							y_data = square_polygon_pixels_[x, y].y_data;
							if (x_data >= 0 && x_data < x_size_data_ && y_data >= 0 && y_data < y_size_data_ && square_polygon_data_[x_data, y_data] != null)
							{
								area_pixel.Pixels.Add(square_polygon_data_[x_data, y_data].Pixel);
								area_pixel.Pixels.Add(new Point(x + X_PixelMin, y + Y_PixelMin));
								area_pixel.AddData(square_polygon_data_[x_data, y_data].Position,
													square_polygon_data_[x_data, y_data].SampleIndex,
													square_polygon_data_[x_data, y_data].DataRaw,
													square_polygon_data_[x_data, y_data].DataValue);
							}
							//area_pixel.Pixels.Add(pixels_data_index_[square_polygon_pixels_[x, y].idx_polygon].Pixel);
							//area_pixel.AddData(pixels_data_index_[square_polygon_pixels_[x, y].idx_polygon].Position,
							//						pixels_data_index_[square_polygon_pixels_[x, y].idx_polygon].SampleIndex,
							//						pixels_data_index_[square_polygon_pixels_[x, y].idx_polygon].DataRaw,
							//						pixels_data_index_[square_polygon_pixels_[x, y].idx_polygon].DataValue);
							if (square_polygon_pixels_[x, y].threshold)
							{
								if (!(square_polygon_pixels_[x + 1, y].threshold && square_polygon_pixels_[x, y + 1].threshold && square_polygon_pixels_[x + 1, y + 1].threshold))
								{
									square_polygon_pixels_[x, y].id_border = id_border;
									id_border++; ;
									area_pixel.Outline.line.Add(new Point(x + X_PixelMin, y + Y_PixelMin));
									area_pixel.Outline.data.Add(new Point(square_polygon_data_[x_data, y_data].Position.X, square_polygon_data_[x_data, y_data].Position.Y));
								}
								else if (!(square_polygon_pixels_[x - 1, y].threshold && square_polygon_pixels_[x, y - 1].threshold && square_polygon_pixels_[x - 1, y - 1].threshold))
								{
									square_polygon_pixels_[x, y].id_border = id_border;
									id_border++;
									area_pixel.Outline.line.Add(new Point(x + X_PixelMin, y + Y_PixelMin));
									area_pixel.Outline.data.Add(new Point(square_polygon_data_[x_data, y_data].Position.X, square_polygon_data_[x_data, y_data].Position.Y));
								}
							}
						}
					}
				}

				if (new_area) areas_pixel_.Add(area_pixel);
			}
			if (Terminate) return;

			if (updata_data)
			{
				// Marca áreas con datos contiguos en los datos
				//status_progress_x_max_ = x_size_data_;
				//status_progress_y_max_ = y_size_data_;
				status_progress_max_ = x_size_data_ * y_size_data_;
				for (status_progress_value_ = 0, id_area = -1, y = 1; !Terminate && y < y_size_data_ - 1; y++)
				{
					//status_progress_y_value_ = y;
					for (x = 1; !Terminate && x < x_size_data_ - 1; x++, status_progress_value_++)
					{
						//status_progress_x_value_ = x;
						status_progress_str_ = String.Format("Getting Contiguous Areas of Pixels ({0},{1}/{2},{3})...", x, y, x_size_data_, y_size_data_);
						if (square_polygon_data_[x, y] != null && square_polygon_data_[x, y].Threshold && square_polygon_data_[x, y].IdArea < 0)
						{
							if (square_polygon_data_[x - 1, y] != null && square_polygon_data_[x - 1, y].IdArea >= 0)
							{
								square_polygon_data_[x, y].IdArea = square_polygon_data_[x - 1, y].IdArea;
							}
							if (square_polygon_data_[x + 1, y] != null && square_polygon_data_[x + 1, y].IdArea >= 0)
							{
								if (square_polygon_data_[x, y].IdArea >= 0 && square_polygon_data_[x, y].IdArea != square_polygon_data_[x + 1, y].IdArea)
									AddSimilarAreasData(square_polygon_data_[x, y].IdArea, square_polygon_data_[x + 1, y].IdArea);
								square_polygon_data_[x, y].IdArea = square_polygon_data_[x + 1, y].IdArea;
							}
							if (square_polygon_data_[x, y - 1] != null && square_polygon_data_[x, y - 1].IdArea >= 0)
							{
								if (square_polygon_data_[x, y].IdArea >= 0 && square_polygon_data_[x, y].IdArea != square_polygon_data_[x, y - 1].IdArea)
									AddSimilarAreasData(square_polygon_data_[x, y].IdArea, square_polygon_data_[x, y - 1].IdArea);
								square_polygon_data_[x, y].IdArea = square_polygon_data_[x, y - 1].IdArea;
							}
							if (square_polygon_data_[x, y + 1] != null && square_polygon_data_[x, y + 1].IdArea >= 0)
							{
								if (square_polygon_data_[x, y].IdArea >= 0 && square_polygon_data_[x, y].IdArea != square_polygon_data_[x, y + 1].IdArea)
									AddSimilarAreasData(square_polygon_data_[x, y].IdArea, square_polygon_data_[x, y + 1].IdArea);
								square_polygon_data_[x, y].IdArea = square_polygon_data_[x, y + 1].IdArea;
							}
							if (square_polygon_data_[x, y].IdArea < 0)
							{
								id_area++;
								square_polygon_data_[x, y].IdArea = id_area;
							}
						}
					}
				}
				if (Terminate) return;

				n_areas = id_area + 1;

				// Agrupa areas y detecta los bordes en los datos
				for (new_area = false, id_border = i = 0; !Terminate && i < n_areas; i++)
				{
					list_int = GetSimilarAreasData(i);
					if (list_int.Count > 0 && areas_data_.Any(area => area.Id == list_int.Min()))
					{
						new_area = false;
						area_pixel = areas_data_.Where(area => area.Id == list_int.Min()).FirstOrDefault();
					}
					else
					{
						new_area = true;
						area_pixel = new CArea(i);
						id_border = 0;
					}

					//status_progress_x_max_ = x_size_data_;
					//status_progress_y_max_ = y_size_data_;
					status_progress_max_ = x_size_data_ * y_size_data_;
					for (status_progress_value_ = 0, x = 1; !Terminate && x < x_size_data_ - 1; x++)
					{
						//status_progress_x_value_ = x;
						for (y = 1; !Terminate && y < y_size_data_ - 1; y++, status_progress_value_++)
						{
							//status_progress_y_value_ = y;
							status_progress_str_ = String.Format("Getting Edges of the Data Area {0} ({1},{2}/{3},{4})...", i, x, y, x_size_data_, y_size_data_);
							if (square_polygon_data_[x, y] != null && square_polygon_data_[x, y].IdArea == i)
							{
								x_data = x;// square_polygon_pixels_[x, y].x_data;
								y_data = y;// square_polygon_pixels_[x, y].y_data;
											//if (x_data >= 0 && x_data < x_size_data_ && y_data >= 0 && y_data < y_size_data_ && square_polygon_data_[x_data, y_data] != null)
								if (square_polygon_data_[x_data, y_data] != null)
								{
									area_pixel.Pixels.Add(square_polygon_data_[x_data, y_data].Pixel);
									area_pixel.Pixels.Add(new Point(x + X_PixelMin, y + Y_PixelMin));
									area_pixel.AddData(square_polygon_data_[x_data, y_data].Position,
														square_polygon_data_[x_data, y_data].SampleIndex,
														square_polygon_data_[x_data, y_data].DataRaw,
														square_polygon_data_[x_data, y_data].DataValue);
								}
								if (square_polygon_data_[x, y].Threshold)
								{
									if (square_polygon_data_[x + 1, y] != null && square_polygon_data_[x, y + 1] != null && square_polygon_data_[x + 1, y + 1] != null)
									{
										if (!(square_polygon_data_[x + 1, y].Threshold && square_polygon_data_[x, y + 1].Threshold && square_polygon_data_[x + 1, y + 1].Threshold))
										{
											square_polygon_data_[x, y].IdBorder = id_border;
											id_border++; ;
											area_pixel.Outline.line.Add(new Point(x + X_PixelMin, y + Y_PixelMin));
											area_pixel.Outline.data.Add(new Point(square_polygon_data_[x_data, y_data].Position.X, square_polygon_data_[x_data, y_data].Position.Y));
										}
									}
									else if (square_polygon_data_[x - 1, y] != null && square_polygon_data_[x, y - 1] != null && square_polygon_data_[x - 1, y - 1] != null)
									{
										if (!(square_polygon_data_[x - 1, y].Threshold && square_polygon_data_[x, y - 1].Threshold && square_polygon_data_[x - 1, y - 1].Threshold))
										{
											square_polygon_data_[x, y].IdBorder = id_border;
											id_border++;
											area_pixel.Outline.line.Add(new Point(x + X_PixelMin, y + Y_PixelMin));
											area_pixel.Outline.data.Add(new Point(square_polygon_data_[x_data, y_data].Position.X, square_polygon_data_[x_data, y_data].Position.Y));
										}
									}
								}
							}
						}
					}

					if (new_area) areas_data_.Add(area_pixel);
				}
				if (Terminate) return;

				// Elimina áreas de datos pequeñas
				for (i = 0; !Terminate && i < areas_data_.Count; i++)
				{
					if (areas_data_[i].DataNumber == 1)
					{
						areas_data_.RemoveAt(i);
						i--;
					}
				}
				if (Terminate) return;

				foreach (CArea area in areas_data_) area.UpdateMaxDistance();
				if (Terminate) return;
			}
			if (Terminate) return;

			// Elimina áreas de pixeles pequeñas
			for (i = 0; !Terminate && i < areas_pixel_.Count; i++)
			{
				if (areas_pixel_[i].DataNumber == 1)
				{
					areas_pixel_.RemoveAt(i);
					i--;
				}
			}
			if (Terminate) return;

			foreach (CArea area in areas_pixel_) area.UpdateMaxDistance();
			
		}

		#endregion Public Methods

		#region Private Methods

		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		private void AddSimilarAreasPixel(Int32 id_area_1, Int32 id_area_2)
		{
			List<Int32> list_int = null;
			bool flag;

			if (similar_areas_pixel_.Count > 0)
			{
				flag = false;
				foreach (List<Int32> item in similar_areas_pixel_)
				{
					if (item.Contains(id_area_1) && item.Contains(id_area_2)) flag = true;
					else if (item.Contains(id_area_1) && !item.Contains(id_area_2))
					{
						flag = true;
						item.Add(id_area_2);
					}
					else if (!item.Contains(id_area_1) && item.Contains(id_area_2))
					{
						flag = true;
						item.Add(id_area_1);
					}
				}
				if (!flag)
				{
					list_int = new List<Int32>();
					list_int.Add(id_area_1);
					list_int.Add(id_area_2);
					similar_areas_pixel_.Add(list_int);
				}
			}
			else
			{
				list_int = new List<Int32>();
				list_int.Add(id_area_1);
				list_int.Add(id_area_2);
				similar_areas_pixel_.Add(list_int);
			}
		}
		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		private List<Int32> GetSimilarAreasPixel(Int32 id_area)
		{
			List<Int32> result = new List<Int32>();

			foreach (List<Int32> item in similar_areas_pixel_)
			{
				if (item.Contains(id_area))
				{
					foreach (Int32 d in item) result.Add(d);
				}
			}
			return result;
		}
		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		private void AddSimilarAreasData(Int32 id_area_1, Int32 id_area_2)
		{
			List<Int32> list_int = null;
			bool flag;

			if (similar_areas_data_.Count > 0)
			{
				flag = false;
				foreach (List<Int32> item in similar_areas_data_)
				{
					if (item.Contains(id_area_1) && item.Contains(id_area_2)) flag = true;
					else if (item.Contains(id_area_1) && !item.Contains(id_area_2))
					{
						flag = true;
						item.Add(id_area_2);
					}
					else if (!item.Contains(id_area_1) && item.Contains(id_area_2))
					{
						flag = true;
						item.Add(id_area_1);
					}
				}
				if (!flag)
				{
					list_int = new List<Int32>();
					list_int.Add(id_area_1);
					list_int.Add(id_area_2);
					similar_areas_data_.Add(list_int);
				}
			}
			else
			{
				list_int = new List<Int32>();
				list_int.Add(id_area_1);
				list_int.Add(id_area_2);
				similar_areas_data_.Add(list_int);
			}
		}
		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		private List<Int32> GetSimilarAreasData(Int32 id_area)
		{
			List<Int32> result = new List<Int32>();

			foreach (List<Int32> item in similar_areas_data_)
			{
				if (item.Contains(id_area))
				{
					foreach (Int32 d in item) result.Add(d);
				}
			}
			return result;
		}
		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		private void NewArea(Int32 x, Int32 y, Int32 id_area)
		{
			//NewArea_Xpos(x, y, id_area);
			//NewArea_Xneg(x, y, id_area);
			//NewArea_Ypos(x, y, id_area);
			//NewArea_Yneg(x, y, id_area);
		}
		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		private void NewArea_Xpos(Int32 x, Int32 y, Int32 id_area)
		{
			if (id_area < 0) return;
			if (x < 0 || y < 0 || x >= square_polygon_pixels_.GetLength(0) || y >= square_polygon_pixels_.GetLength(1)) return;
			if (!square_polygon_pixels_[x, y].threshold) return;
			if (square_polygon_pixels_[x, y].id_area >= 0) return;

			square_polygon_pixels_[x, y].id_area = id_area;
			NewArea_Xpos(x + 1, y, id_area);
			NewArea_Xneg(x - 1, y, id_area);
			NewArea_Ypos(x, y + 1, id_area);
			NewArea_Yneg(x, y - 1, id_area);
		}
		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		private void NewArea_Xneg(Int32 x, Int32 y, Int32 id_area)
		{
			if (id_area < 0) return;
			if (x < 0 || y < 0 || x >= square_polygon_pixels_.GetLength(0) || y >= square_polygon_pixels_.GetLength(1)) return;
			if (!square_polygon_pixels_[x, y].threshold) return;
			if (square_polygon_pixels_[x, y].id_area >= 0) return;

			square_polygon_pixels_[x, y].id_area = id_area;
			NewArea_Xpos(x + 1, y, id_area);
			NewArea_Xneg(x - 1, y, id_area);
			NewArea_Ypos(x, y + 1, id_area);
			NewArea_Yneg(x, y - 1, id_area);
		}
		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		private void NewArea_Ypos(Int32 x, Int32 y, Int32 id_area)
		{
			if (id_area < 0) return;
			if (x < 0 || y < 0 || x >= square_polygon_pixels_.GetLength(0) || y >= square_polygon_pixels_.GetLength(1)) return;
			if (!square_polygon_pixels_[x, y].threshold) return;
			if (square_polygon_pixels_[x, y].id_area >= 0) return;

			square_polygon_pixels_[x, y].id_area = id_area;
			NewArea_Xpos(x + 1, y, id_area);
			NewArea_Xneg(x - 1, y, id_area);
			NewArea_Ypos(x, y + 1, id_area);
			NewArea_Yneg(x, y - 1, id_area);
		}
		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		private void NewArea_Yneg(Int32 x, Int32 y, Int32 id_area)
		{
			if (id_area < 0) return;
			if (x < 0 || y < 0 || x >= square_polygon_pixels_.GetLength(0) || y >= square_polygon_pixels_.GetLength(1)) return;
			if (!square_polygon_pixels_[x, y].threshold) return;
			if (square_polygon_pixels_[x, y].id_area >= 0) return;

			square_polygon_pixels_[x, y].id_area = id_area;
			NewArea_Xpos(x + 1, y, id_area);
			NewArea_Xneg(x - 1, y, id_area);
			NewArea_Ypos(x, y + 1, id_area);
			NewArea_Yneg(x, y - 1, id_area);
		}
		// -----------------------------------------------------------------------------
		/**
		Globals which should be set before calling these functions:
		
		int    poly_corners_  =  how many corners the polygon has (no repeats)
		float  polyX[]      =  horizontal coordinates of corners
		float  polyY[]      =  vertical coordinates of corners
		float  x, y         =  point to be tested
		
		The following global arrays should be allocated before calling these functions:
		
		float  constant[] = storage for precalculated constants (same size as polyX)
		float  multiple[] = storage for precalculated multipliers (same size as polyX)
		
		(Globals are used in this example for purposes of speed.  Change as
		desired.)
		
		USAGE:
		Call precalc_values() to initialize the constant[] and multiple[] arrays,
		then call pointInPolygon(x, y) to determine if the point is in the polygon.
		
		The function will return YES if the point x,y is inside the polygon, or
		NO if it is not.  If the point is exactly on the edge of the polygon,
		then the function may return YES or NO.
		
		Note that division by zero is avoided because the division is protected
		by the "if" clause which surrounds it.         
        */
		// -----------------------------------------------------------------------------
		private void precalc_values()
		{
			int i, j = polygon_pixels_.Count - 1;

			constant_.Clear();
			for (i = 0; i < polygon_pixels_.Count; i++)
			{
				if (polygon_pixels_[j].Y == polygon_pixels_[i].Y)
				{
					constant_.Add((float)polygon_pixels_[i].X);
					multiple_.Add(0);
				}
				else
				{
					constant_.Add((float)(polygon_pixels_[i].X - (polygon_pixels_[i].Y * polygon_pixels_[j].X) / (polygon_pixels_[j].Y - polygon_pixels_[i].Y) + (polygon_pixels_[i].Y * polygon_pixels_[i].X) / (polygon_pixels_[j].Y - polygon_pixels_[i].Y)));
					multiple_.Add((float)((polygon_pixels_[j].X - polygon_pixels_[i].X) / (polygon_pixels_[j].Y - polygon_pixels_[i].Y)));
				}
				j = i;
			}
		}
		// -----------------------------------------------------------------------------
		/**
		  Globals which should be set before calling this function:
		
		  int    polyCorners  =  how many corners the polygon has
		  float  polyX[]      =  horizontal coordinates of corners
		  float  polyY[]      =  vertical coordinates of corners
		  float  x, y         =  point to be tested
		
		  (Globals are used in this example for purposes of speed.  Change as
		  desired.)
		
		  The function will return YES if the point x,y is inside the polygon, or
		  NO if it is not.  If the point is exactly on the edge of the polygon,
		  then the function may return YES or NO.
		
		  Note that division by zero is avoided because the division is protected
		  by the "if" clause which surrounds it.         
        */
		// -----------------------------------------------------------------------------
		//bool pointInPolygon(Int32 x, Int32 y)
		//{
		//	int i, j, data_int;
		//	bool inside = false, result = false;
		//	List<Int32> x_edges = new List<Int32>();

		//	for (i = 0, j = 1; i < polygon_pixels_.Count - 1; i++, j++)
		//	{
		//		inside = false;
		//		if (polygon_pixels_[i].Y < polygon_pixels_[j].Y)
		//		{
		//			if (y < polygon_pixels_[j].Y && y > polygon_pixels_[i].Y) inside = true;
		//		}
		//		else if (y < polygon_pixels_[i].Y && y > polygon_pixels_[j].Y) inside = true;
		//		if (inside)
		//		{
		//			data_int = Convert.ToInt32(((float)polygon_pixels_[j].X - (float)polygon_pixels_[i].X) / ((float)polygon_pixels_[j].Y - (float)polygon_pixels_[i].Y) * ((float)y - (float)polygon_pixels_[i].Y) + (float)polygon_pixels_[i].X);
		//			x_edges.Add(data_int);
		//		}
		//	}
		//	i = 0;
		//	j = polygon_pixels_.Count - 1;
		//	inside = false;
		//	if (polygon_pixels_[i].Y < polygon_pixels_[j].Y)
		//	{
		//		if (y < polygon_pixels_[j].Y && y > polygon_pixels_[i].Y) inside = true;
		//	}
		//	else if (y < polygon_pixels_[i].Y && y > polygon_pixels_[j].Y) inside = true;
		//	if (inside)
		//	{
		//		data_int = Convert.ToInt32(((float)polygon_pixels_[j].X - (float)polygon_pixels_[i].X) / ((float)polygon_pixels_[j].Y - (float)polygon_pixels_[i].Y) * ((float)y - (float)polygon_pixels_[i].Y) + (float)polygon_pixels_[i].X);
		//		x_edges.Add(data_int);
		//	}

		//	x_edges.Sort();
		//	foreach (Int32 x_edge in x_edges)
		//	{
		//		if (x > x_edge) result = !result;
		//	}

		//	return result;
		//}
		//bool pointInPolygon(Int32 x, Int32 y)
		//{

		//	int i, j = polygon_pixels_.Count - 1;
		//	bool oddNodes = false;

		//	for (i = 0; i < polygon_pixels_.Count; i++)
		//	{
		//		if (polygon_pixels_[i].Y < y && polygon_pixels_[j].Y >= y
		//		|| polygon_pixels_[j].Y < y && polygon_pixels_[i].Y >= y)
		//		{
		//			if (polygon_pixels_[i].X + (y - polygon_pixels_[i].Y) / (polygon_pixels_[j].Y - polygon_pixels_[i].Y) * (polygon_pixels_[j].X - polygon_pixels_[i].X) < x)
		//			{
		//				oddNodes = !oddNodes;
		//			}
		//		}
		//		j = i;
		//	}

		//	return oddNodes;
		//}
		bool pointInPolygon(Int32 x, Int32 y)
		{

			int i, j = polygon_pixels_.Count - 1;
			bool result = false;

			for (i = 0; i < polygon_pixels_.Count; i++)
			{

				if ((polygon_pixels_[i].Y < y && polygon_pixels_[j].Y >= y
				|| polygon_pixels_[j].Y < y && polygon_pixels_[i].Y >= y)
				&& (polygon_pixels_[i].X <= x || polygon_pixels_[j].X <= x))
				{
					if ((float)polygon_pixels_[i].X + ((float)y - (float)polygon_pixels_[i].Y) / ((float)polygon_pixels_[j].Y - (float)polygon_pixels_[i].Y) * ((float)polygon_pixels_[j].X - (float)polygon_pixels_[i].X) < (float)x)
						result = !result;
				}
				j = i;
			}
			return result;
		}

		#endregion Private Methods

	}
}

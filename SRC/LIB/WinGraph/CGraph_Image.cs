#define ANGULAR_INTERPOLATOR

using INTERP_Wrapper;
using System;
using System.Collections.Generic;
using System.ComponentModel;
using System.Drawing;
using System.Drawing.Drawing2D;
using System.Drawing.Imaging;
using System.IO;
using System.Runtime.CompilerServices;
using System.Runtime.InteropServices;
using System.Threading;
using System.Windows.Forms;
using UTGraph.TOOLS;

namespace UTGraph
{
    public class CGraph_Image : CPalette
	{
		#region Data Types

		public struct T_PolygonPoint
		{
			public Point point;
			public Point pixel;
		}
		public struct T_Polygon
		{
			public List<Point> points;
			public List<Point> pixels;
		}

		#endregion Data Types

		#region Fields

		Int32 id_vch_ = -1;

		FormImageConfig form_config_ = null;
		FormHistogram form_histogram_ = null;
		FormFiltering form_filtering_ = null;

		private Panel panel_main_ = null;
		private bool interpolator_enabled_ = true;
		private Int32 interpolator_type_ = Constants.INTERPOLATOR_NearestNeighbor;//Constants.INTERPOLATOR_Bilinear;
		private Int32 scan_type_ = Constants.SCAN_Square;
		public PictureBox picture_box_ = null;

		public Byte[] pixels_ = null;
		private BitmapData bitmap_data_ = null;
		private IntPtr ptr_image_ = IntPtr.Zero;

		private bool data_format_rows_ = false;

		private Int32 x_grid_ = 5;
		private Int32 y_grid_ = 5;

		private CAxis axis_x_ = null;
		private CAxis axis_y_ = null;

		private Button button_config_ = null;
		private Panel panel_image_ = null;
		private Panel panel_axis_x_ = null;
		private Panel panel_axis_y_ = null;
		private Panel panel_title_ = null;
		private Panel panel_measures_ = null;
		private ContextMenuStrip menu_measures_ = null;
		private Panel panel_measures_cursor_1_ = null;
		private ContextMenuStrip menu_measures_cursor_1_ = null;
		private Panel panel_measures_cursor_2_ = null;
		private ContextMenuStrip menu_measures_cursor_2_ = null;
		private Panel panel_measures_diff_cursors_ = null;
		private ContextMenuStrip menu_measures_diff_cursors_ = null;
		private Label label_title_ = null;
		private Panel panel_palette_ = null;

		private TrackBar track_bar_x_ = null;
		private TrackBar track_bar_y_ = null;

		private Font title_font_ = new Font("Arial", 14, FontStyle.Bold, GraphicsUnit.Pixel);

		private bool orthogonal_data_format_orientation_ = false;
		private bool size_ratio_ = true;

		private Int32 x_pixel_min_;
		private Int32 x_pixel_max_;
		private Int32 y_pixel_min_;
		private Int32 y_pixel_max_;
		private Int32 x_canvas_size_;
		private Int32 y_canvas_size_;

		private Int32 x_data_min_;
		private Int32 x_data_max_;
		private Int32 y_data_min_;
		private Int32 y_data_max_;

        private Int32 x_image_size_;
		private Int32 y_image_size_;

		private float x_axis_min_ = 0;
		private float x_axis_max_ = 0;
		private float y_axis_min_ = 0;
		private float y_axis_max_ = 0;

		private float data_value_min_ = 0;
		private float data_value_max_ = 0;
		private float data_raw_min_ = 0;
		private float data_raw_max_ = 0;

		private CCursor measure_cursor_1_ = null;
		private CCursor measure_cursor_2_ = null;
		private CCursor selector_cursor_ = null;
		private CDiffCursor measure_cursor_diff_ = null;

		protected float sw_gain_ = 1;

		private Int32 id_interpolator_ = -1;

		private float max_amplitude_fsh_ = 0;
		private float min_amplitude_fsh_ = 0;

		private CSignal signal_associated_horizontal_ = null;
		private CSignal signal_associated_vertical_ = null;
		private List<CGraph_Image> image_associated_xx_ = new List<CGraph_Image>();
		private List<CGraph_Image> image_associated_yy_ = new List<CGraph_Image>();
        private List<CGraph_Image> image_associated_xy_ = new List<CGraph_Image>();
        private List<CGraph_Image> image_associated_yx_ = new List<CGraph_Image>();
        private List<CGraph_Image> image_associated_ = new List<CGraph_Image>();

		private Int32 idx_menu_horizontal_mirror_ = 0;
		private Int32 idx_menu_vertical_mirror_ = 1;
		private Int32 idx_menu_aspect_ratio_ = 2;
		private Int32 idx_menu_orthogonal_orientation_ = 3;
		private Int32 idx_menu_image_filter_ = 4;
		private Int32 idx_menu_histogram_ = 5;
		private Int32 idx_menu_palette_visible_ = 7;

		private List<Label> measure_label_ = new List<Label>();

		private Font measure_font_ = new Font("Arial", 10, FontStyle.Regular, GraphicsUnit.Pixel);

		private Func<Int16, Int32, float> PositionToValueData_int16 = null;
		//private Func<Byte, float> PositionToValueData_int8 = null;
		private Func<Int32, float> DataValueMinimum = null;
		private Func<Int32, float> DataValueMaximum = null;
		private Func<Int32, Int32> DataRawMinimum = null;
		private Func<Int32, Int32> DataRawMaximum = null;

		private bool update_app_paint_function_enabled_ = true;
		private Func<Int32> UpdateAppPaintFunction = null;
		private Func<Int32> SelectImageFunction = null;

		private Func<Int32> canvas_resize_external_function_ = null;
        private Func<Byte[], Int32, Int32, Byte[], Int32> render_function_ = null;
        private Func<Bitmap, Int32> paint_function_ = null;

        private readonly object lock_bits_ = new Object();
		private readonly TimeSpan lock_bits_timeout_ = TimeSpan.FromMilliseconds(100);

		private Int16[] data_ = null;
		private Int32 n_signals_ = 0;
		private Int32 n_samples_ = 0;

		private bool image_move_ = false;
		private bool image_moving_ = false;
		private Point image_move_position_ = new Point(0, 0);
		private bool polygon_enabled_ = false;
		private bool polygon_paint_ = false;

		ContextMenu context_menu_ = null;

		private Bitmap image_polygon_ = null;

		private CPolygon new_polygon_;

		// The current mouse position while drawing a new polygon.
		private T_PolygonPoint new_point_;

		// Each polygon is represented by a List.
		private List<CPolygon> polygons_ = new List<CPolygon>();

		private float polygon_threshold_ = 0;

		private bool set_enabled_ = true;

		private float resolution_samples_axis_ = 1;
		private float resolution_lines_axis_ = 1;

		private bool histogram_enabled_ = true;
		private bool image_filter_enabled_ = true;

		private Action stop_ = null;// = () => Console.WriteLine("hello world");
		private Action start_ = null;

		private Int32 n_parallel_lines_block_ = 1;
		private Int16[] selected_signal_ = new Int16[1];
		private UInt16[] line_to_position_ = null;

		private CCircleList circles_ = new CCircleList();			
		private CLineList lines_ = new CLineList();
		private CCurveList curves_ = new CCurveList();
		public CView view_ = null;
        private bool disabled_paint_ = false;
		private Int32 offset_line_ = 0;

        #endregion Fields

        #region Properties

        public bool DisabledPaint { set => disabled_paint_ = value; }
        public Action Stop {set => stop_ = value;}
		public Action Start { set => start_ = value; }

		public bool InterpolatorEnabled { get => interpolator_enabled_; }
		public Int32 InterpolatorType { get => interpolator_type_; set => interpolator_type_ = value; }
		public Int32 ScanType { get => scan_type_; set => scan_type_ = value; }
		public String Title { set => label_title_.Text = value; }
		public Label LabelTitle { get => label_title_; }

		public CCursor MeasureCursor_1 { get => measure_cursor_1_; }
		public CCursor MeasureCursor_2 { get => measure_cursor_2_; }
		public CDiffCursor MeasureCursor_Diff { get => measure_cursor_diff_; }
		public CCursor SelectorCursor { get => selector_cursor_; }

		public Panel PanelTittle { get => panel_title_; }
		public Panel PanelImage { get => panel_image_; }

		public Int32 X_DataMin { get => x_data_min_; }
		public Int32 X_DataMax { get => x_data_max_; }
		public Int32 Y_DataMin { get => y_data_min_; }
		public Int32 Y_DataMax { get => y_data_max_; }
        public float X_AxisMin { get => x_data_min_; }
        public float X_AxisMax { get => x_axis_max_; }
        public float Y_AxisMin { get => y_axis_min_; }
        public float Y_AxisMax { get => y_axis_max_; }
        public Int32 X_ImageSize { get => x_image_size_; }
		public Int32 Y_ImageSize { get => y_image_size_; }
		public Int32 X_PixelMin { get => x_pixel_min_; }
		public Int32 X_PixelMax { get => x_pixel_max_; }
		public Int32 Y_PixelMin { get => y_pixel_min_; }
		public Int32 Y_PixelMax { get => y_pixel_max_; }
		public Int32 X_CanvasSize { get => x_canvas_size_; }
		public Int32 Y_CanvasSize { get => y_canvas_size_; }

		public bool PolygonEnabled { get => polygon_enabled_; }
		public bool PolygonPaint { get => polygon_paint_; set => polygon_paint_ = value; }

		public float ResolutionSamplesAxis { get => resolution_samples_axis_; }

		public float ResolutionLinesAxis { get => resolution_lines_axis_; }

		public CView View { get => view_; set => view_ = value; }

		public bool OrthogonalDataFormatOrientation { get => orthogonal_data_format_orientation_; }

		public Func<Int32> CanvasResizeExternalFunction { get => canvas_resize_external_function_;  set => canvas_resize_external_function_ = value; }

        public Func<Byte[], Int32, Int32, Byte[], Int32> RenderFunction { set => render_function_ = value; }
        public Func<Bitmap, Int32> PaintFunction { set => paint_function_ = value; }

        public Int32 OffsetLine { get => offset_line_; set => offset_line_ = value; }

        #endregion Properties

        #region Public Methods

        // -----------------------------------------------------------------------------
        /**
         
        */
        // -----------------------------------------------------------------------------
        public CGraph_Image(Panel panel_main, Int32 id_vch, bool orthogonal_data_format_orientation, bool palette_vertical = true, bool create_title = true)
        {
			//if (panel_main == null) return;
			id_vch_ = id_vch;
			//print_.PrintPage += new PrintPageEventHandler(Event_PrintPage);

			id_interpolator_ = INTERP.Create(size_ratio_, orthogonal_data_format_orientation, data_format_rows_);
			//interpolator_enabled_ = INTERP.GetInterpolate(id_interpolator_);
			INTERP. SetAspectRatio(true, id_interpolator_);
			base.IdInterpolator = id_interpolator_;

			panel_axis_x_ = new Panel
            {
                Dock = DockStyle.Bottom,
                Name = "panel_axis_x_",
				Height = 50,
                TabIndex = 0,
                TabStop = false
            };

            panel_axis_y_ = new Panel
            {
                Dock = DockStyle.Left,
                Name = "panel_axis_y_",
				Width = 50,
                TabIndex = 0,
                TabStop = false
            };

            panel_image_ = new Panel
            {
                Dock = DockStyle.Fill,
                Name = "panel_image_",
                TabIndex = 0,
                TabStop = false
            };

			//panel_top_ = new Panel
			//{
			//	Dock = DockStyle.Top,
			//	Name = "panel_top_",
			//	//BackColor = Color.AliceBlue,
			//	Height = title_font_.Height + 4,
			//	TabIndex = 0,
			//	BorderStyle = BorderStyle.None,
			//	TabStop = false
			//};

			//panel_title_ = new Panel
   //         {
   //             Dock = DockStyle.Fill,
   //             Name = "panel_title_",
   //             BackColor = Color.AliceBlue,
   //             Height = title_font_.Height + 4,
   //             TabIndex = 0,
   //             BorderStyle = BorderStyle.None,
   //             TabStop = false
   //         };
			//panel_top_.Controls.Add(panel_title_);

			//button_config_ = new Button
			//{
			//	Dock = DockStyle.Right,
			//	Name = "button_config_",
			//	//BackColor = Color.AliceBlue,
			//	//Height = title_font_.Height + 4,
			//	TabIndex = 0,
			//	Text = "...",
			//	Width = 30,
			//	//BorderStyle = BorderStyle.Fixed3D,
			//	TabStop = false
			//};
			//button_config_.Click += new EventHandler(buttonConfig_Click);
			//panel_top_.Controls.Add(button_config_);

			panel_measures_ = new Panel
			{
				Dock = DockStyle.Top,
				Name = "panel_measures_",
				//BackColor = Color.AliceBlue,
				Height = title_font_.Height + 4,
				TabIndex = 0,
				BorderStyle = BorderStyle.None,
				TabStop = false
			};

			button_config_ = new Button
			{
				Dock = DockStyle.Right,
				Name = "button_config_",
				Font = new Font("Arial", 8, FontStyle.Bold),
				//BackColor = Color.AliceBlue,
				//Height = title_font_.Height + 4,
				TabIndex = 0,
				Text = "...",
				Width = 25,
				//BorderStyle = BorderStyle.Fixed3D,
				TabStop = false
			};
			button_config_.Click += new EventHandler(buttonConfig_Click);
			panel_measures_.Controls.Add(button_config_);

			panel_measures_cursor_1_ = new Panel
			{
				Dock = DockStyle.None,
				Name = "panel_measures_cursor_1_",
				//BackColor = Color.AliceBlue,
				Height = title_font_.Height + 4,
				TabIndex = 0,
				BorderStyle = BorderStyle.Fixed3D,
				TabStop = false
			};

			menu_measures_cursor_1_ = CreateMeasuresCursorContextMenu();
			menu_measures_cursor_1_.Name = Constants.MEASURE_Cursor_1;
			panel_measures_cursor_1_.ContextMenuStrip = menu_measures_cursor_1_;
			panel_measures_.Controls.Add(panel_measures_cursor_1_);

			panel_measures_cursor_2_ = new Panel
			{
				Dock = DockStyle.None,
				Name = "panel_measures_cursor_2_",
				//BackColor = Color.AliceBlue,
				Height = title_font_.Height + 4,
				TabIndex = 0,
				BorderStyle = BorderStyle.Fixed3D,
				TabStop = false
			};

			menu_measures_cursor_2_ = CreateMeasuresCursorContextMenu();
			menu_measures_cursor_2_.Name = Constants.MEASURE_Cursor_2;
			panel_measures_cursor_2_.ContextMenuStrip = menu_measures_cursor_2_;
			panel_measures_.Controls.Add(panel_measures_cursor_2_);

			panel_measures_diff_cursors_ = new Panel
			{
				Dock = DockStyle.None,
				Name = "panel_measures_diff_cursors_",
				//BackColor = Color.AliceBlue,
				Height = title_font_.Height + 4,
				TabIndex = 0,
				BorderStyle = BorderStyle.Fixed3D,
				TabStop = false
			};

			menu_measures_diff_cursors_ = CreateMeasuresDiffCursorsContextMenu();
			menu_measures_diff_cursors_.Name = Constants.MEASURE_Diff_Cursors;
			panel_measures_diff_cursors_.ContextMenuStrip = menu_measures_diff_cursors_;
			panel_measures_.Controls.Add(panel_measures_diff_cursors_);

			menu_measures_ = CreateMeasuresContextMenu();
			panel_measures_.ContextMenuStrip = menu_measures_;

			panel_palette_ = new Panel
			{
				Dock = palette_vertical ? DockStyle.Right : DockStyle.Bottom,
				Name = "panel_palette_",
				//BackColor = Color.AliceBlue,
				//Width = 100,
				TabIndex = 0,
				BorderStyle = BorderStyle.Fixed3D,
				TabStop = false,
				//Visible = false,
			};
			base.Create(panel_palette_, @"PALETTE\");

			//combobox_interpolator_ = new ComboBox
			//{
			//	Dock = comboBox_LoadPalette.Dock,// DockStyle.Top,
			//	Name = "combobox_Interpolator_",
			//	AutoSize = false,
			//	Size = new Size(comboBox_LoadPalette.Width, comboBox_LoadPalette.Height),
			//	TabIndex = 0,
			//	Text = "Not Interp",
			//	Font = new Font("Arial", 10, FontStyle.Regular, GraphicsUnit.Pixel),
			//	TabStop = false,
			//	Location = new Point(comboBox_LoadPalette.Left, 0),
			//};
			//combobox_interpolator_.Items.Add("Not Interp");
			//combobox_interpolator_.Items.Add("Interp");
			////combobox_interpolator_.Items.Add("Low Interpolated");
			////combobox_interpolator_.Items.Add("High Interpolated");
			////combobox_interpolator_.Items.Add("Bilinear Interpolated");
			////combobox_interpolator_.Items.Add("Bicubic Interpolated");
			////combobox_interpolator_.Items.Add("Nearest Neighbour Interpolated");
			////combobox_interpolator_.Items.Add("High Quality Bilinear Interpolated");
			////combobox_interpolator_.Items.Add("High Quality Bicubic Interpolated");
			combobox_interpolator_.SelectedIndexChanged += new EventHandler(comboBox_interpolator_SelectedIndexChanged);
			//panel_palette_.Controls.Add(combobox_interpolator_);
			//panel_top_.Controls.Add(combobox_interpolator_);

			//label_title_ = new Label
			//{
   //             Dock = DockStyle.Fill,
   //             Name = "label_title_",
   //             Font = title_font_,
   //             AutoSize = false,
   //             Margin = new Padding(0, 0, 0, 0),
   //             Padding = new Padding(0, 0, 0, 0),
   //             TextAlign = ContentAlignment.MiddleCenter,
   //             BackColor = Color.Transparent,
   //             BorderStyle = BorderStyle.Fixed3D,
   //             TabIndex = 0,
   //             TabStop = false,
			//};
			//panel_title_.Controls.Add(label_title_);

            track_bar_x_ = new TrackBar
            {
                Dock = DockStyle.Bottom,
                Name = "track_bar_x_",
                AutoSize = false,
                TickStyle = TickStyle.None,
				Orientation = Orientation.Horizontal,
				LargeChange = 1,
				Height = 20,
                TabIndex = 0,
				Minimum = 0,
                TabStop = false
            };

			track_bar_y_ = new TrackBar
			{
				Dock = DockStyle.Left,
				Name = "track_bar_y_",
				AutoSize = false,
				TickStyle = TickStyle.None,
				Orientation = Orientation.Vertical,
				LargeChange = 1,
				Width = 20,
				TabIndex = 0,
				Minimum = 0,
				TabStop = false
			};

			picture_box_ = new PictureBox
            {
                SizeMode = PictureBoxSizeMode.AutoSize,
                Dock = DockStyle.Fill,
                Name = "picture_box_",
                BackColor = Color.White,
                TabIndex = 0,
                TabStop = false,
            };
            picture_box_.VisibleChanged += new EventHandler(PictureBox_VisibleChanged);

            context_menu_ = new ContextMenu();
			//context_menu_.MenuItems.Add("Zoom In");
			//context_menu_.MenuItems[context_menu_.MenuItems.Count - 1].Click += new EventHandler(PictureBox_MenuZoomIn);
			context_menu_.MenuItems.Add("Zoom Reset");
			context_menu_.MenuItems[context_menu_.MenuItems.Count-1].Click += new EventHandler(PictureBox_MenuZoomReset);
			context_menu_.MenuItems.Add("Horizontal Mirror");
			context_menu_.MenuItems[context_menu_.MenuItems.Count - 1].Click += new EventHandler(PictureBox_MenuHorizontalMirror);
			idx_menu_horizontal_mirror_ = context_menu_.MenuItems.Count - 1;
			context_menu_.MenuItems.Add("Vertical Mirror");
			context_menu_.MenuItems[context_menu_.MenuItems.Count - 1].Click += new EventHandler(PictureBox_MenuVerticalMirror);
			idx_menu_vertical_mirror_ = context_menu_.MenuItems.Count - 1;
			context_menu_.MenuItems.Add("Aspect Ratio");
			context_menu_.MenuItems[context_menu_.MenuItems.Count - 1].Click += new EventHandler(PictureBox_MenuAspectRatio);
			idx_menu_aspect_ratio_ = context_menu_.MenuItems.Count - 1;
			context_menu_.MenuItems.Add("Orthogonal Orientation");
			context_menu_.MenuItems[context_menu_.MenuItems.Count - 1].Click += new EventHandler(PictureBox_MenuOrthogonalDataOrientation);
			idx_menu_orthogonal_orientation_ = context_menu_.MenuItems.Count - 1;
			context_menu_.MenuItems.Add("Image Filtering");
			context_menu_.MenuItems[context_menu_.MenuItems.Count - 1].Click += new EventHandler(PictureBox_MenuImageFilter);
			idx_menu_image_filter_ = context_menu_.MenuItems.Count - 1;
			context_menu_.MenuItems.Add("Histogram");
			context_menu_.MenuItems[context_menu_.MenuItems.Count - 1].Click += new EventHandler(PictureBox_MenuHistogram);
			idx_menu_histogram_ = context_menu_.MenuItems.Count - 1;
			context_menu_.MenuItems.Add("Save");
			context_menu_.MenuItems[context_menu_.MenuItems.Count - 1].Click += new EventHandler(PictureBox_MenuSave);
			context_menu_.MenuItems.Add("Palette Visible");
			context_menu_.MenuItems[context_menu_.MenuItems.Count - 1].Click += new EventHandler(PictureBox_MenuPaletteVisible);
			idx_menu_palette_visible_ = context_menu_.MenuItems.Count - 1;


			//ToolStripMenuItem menu_item = new ToolStripMenuItem("Measure View");
			//menu_item.DropDownItems.Add(new ToolStripMenuItem(Constants.MEASURE_Cursor_1));
			//(menu_item.DropDownItems[menu_item.DropDownItems.Count - 1] as ToolStripMenuItem).DropDownItems.Add(new ToolStripMenuItem(Constants.MEASURE_X, (Image)null, ToolStrip_OnCheckedChanged));
			//(menu_item.DropDownItems[menu_item.DropDownItems.Count - 1] as ToolStripMenuItem).DropDownItems.Add(new ToolStripMenuItem(Constants.MEASURE_Y, (Image)null, ToolStrip_OnCheckedChanged));
			//(menu_item.DropDownItems[menu_item.DropDownItems.Count - 1] as ToolStripMenuItem).DropDownItems.Add(new ToolStripMenuItem(Constants.MEASURE_BothCoordinates, (Image)null, ToolStrip_OnCheckedChanged));
			//foreach (ToolStripMenuItem item in (menu_item.DropDownItems[menu_item.DropDownItems.Count - 1] as ToolStripMenuItem).DropDownItems)
			//	item.CheckOnClick = true;

			//cursor.DropDownItems.Add(Constants.MEASURE_BothCoordinates, (Image)null, ToolStrip_OnCheckedChanged);
			//(cursor.DropDownItems[cursor.DropDownItems.Count - 1] as ToolStripMenuItem).Name = Constants.MEASURE_Cursor_1;
			//(cursor.DropDownItems[cursor.DropDownItems.Count - 1] as ToolStripMenuItem).CheckOnClick = true;
			//cursor.DropDownItems.Add(Constants.MEASURE_DataValue, (Image)null, ToolStrip_OnCheckedChanged);
			//(cursor.DropDownItems[cursor.DropDownItems.Count - 1] as ToolStripMenuItem).Name = Constants.MEASURE_Cursor_1;
			//(cursor.DropDownItems[cursor.DropDownItems.Count - 1] as ToolStripMenuItem).CheckOnClick = true;
			//(cursor.DropDownItems[cursor.DropDownItems.Count - 1] as ToolStripMenuItem).Visible = PositionToValueData != null;
			//cursor.DropDownItems.Add(Constants.MEASURE_Path, (Image)null, ToolStrip_OnCheckedChanged);
			//(cursor.DropDownItems[cursor.DropDownItems.Count - 1] as ToolStripMenuItem).Name = Constants.MEASURE_Cursor_1;
			//(cursor.DropDownItems[cursor.DropDownItems.Count - 1] as ToolStripMenuItem).CheckOnClick = true;
			//context_menu_.MenuItems.Add(menu_item);

			picture_box_.ContextMenu = context_menu_;

			panel_image_.Controls.Add(picture_box_);

			if (panel_main != null)
			{
				//panel_main.Controls.Add(picture_box_);
				panel_main.Controls.Add(panel_image_);
				panel_main.Controls.Add(panel_axis_y_);
				panel_main.Controls.Add(panel_axis_x_);
				panel_main.Controls.Add(panel_palette_);
				panel_main.Controls.Add(track_bar_x_);
				panel_main.Controls.Add(track_bar_y_);
				panel_main.Controls.Add(panel_measures_);
			}
			panel_main_ = panel_main;	

			axis_x_ = new CAxis(panel_axis_x_, UTGraph.Constants.AXIS_HORIZONTAL);
			axis_x_.SetDecimalPlaces(1);
			axis_x_.SetUnit("mm");

			axis_y_ = new CAxis(panel_axis_y_, UTGraph.Constants.AXIS_VERTICAL);
			axis_y_.SetDecimalPlaces(1);
			axis_y_.SetUnit("mm");
			axis_y_.LegendStartUp = true;


			measure_cursor_1_ = new CCursor(Constants.LINE_2D, Constants.GRAPH_ANGULAR_IMAGE, orthogonal_data_format_orientation_, PixelToPosition, PositionToPixel, PositionToValue, XYLinePositionToPixel, YXLinePositionToPixel);//, id_interpolator_);
			SetCursorColor(measure_cursor_1_, menu_measures_cursor_1_, Color.Blue);
			measure_cursor_1_.EnableMeasure_X = false;
			measure_cursor_1_.EnableMeasure_Y = false;
			measure_cursor_1_.EnableMeasure_DataValue = false;
			measure_cursor_1_.EnableMeasure_DataSample = false;
			measure_cursor_1_.EnableMeasure_DataLine = false;
			measure_cursor_1_.EnableMeasure_PathRange = false;
			measure_cursor_1_.UpdateMeasureDifferenceFunction(UpdateMeasureDifference);
			measure_cursor_1_.EventCursorMove += EventUpdateCursors;
			//measure_cursor_1_.EventUpdateAppPaint += EventUpdateAppPaint;

			measure_cursor_2_ = new CCursor(Constants.LINE_2D, Constants.GRAPH_ANGULAR_IMAGE, orthogonal_data_format_orientation_, PixelToPosition, PositionToPixel, PositionToValue, XYLinePositionToPixel, YXLinePositionToPixel);//, id_interpolator_);
			SetCursorColor(measure_cursor_2_, menu_measures_cursor_2_, Color.Red);
			measure_cursor_2_.EnableMeasure_X = false;
			measure_cursor_2_.EnableMeasure_Y = false;
			measure_cursor_2_.EnableMeasure_DataValue = false;
			measure_cursor_2_.EnableMeasure_DataSample = false;
			measure_cursor_2_.EnableMeasure_DataLine = false;
			measure_cursor_2_.EnableMeasure_PathRange = false;
			measure_cursor_2_.UpdateMeasureDifferenceFunction(UpdateMeasureDifference);
			measure_cursor_2_.EventCursorMove += EventUpdateCursors;
			//measure_cursor_2_.EventUpdateAppPaint += EventUpdateAppPaint;

			measure_cursor_diff_ = new CDiffCursor(measure_cursor_1_, measure_cursor_2_);
			measure_cursor_diff_.EnableMeasure_X = false;
			measure_cursor_diff_.EnableMeasure_Y = false;
			measure_cursor_diff_.EnableMeasure_DataValue = false;
			measure_cursor_diff_.EnableMeasure_DataSample = false;
			measure_cursor_diff_.EnableMeasure_DataLine = false;
			measure_cursor_diff_.EnableMeasure_PathRange = false;

			selector_cursor_ = new CCursor(Constants.LINE_VERTICAL, Constants.GRAPH_ANGULAR_IMAGE, orthogonal_data_format_orientation_, PixelToPosition, PositionToPixel, PositionToValue, XYLinePositionToPixel, YXLinePositionToPixel, track_bar_x_, track_bar_y_, false);
			selector_cursor_.SetColor(Color.Black);
			selector_cursor_.EventCursorMove += EventUpdateCursors;
			//selector_cursor_.EventUpdateAppPaint += EventUpdateAppPaint;

			orthogonal_data_format_orientation_ = orthogonal_data_format_orientation;
			curves_.SetOrthogonalDataFormatOrientation(orthogonal_data_format_orientation_);
			lines_.SetOrthogonalDataFormatOrientation(orthogonal_data_format_orientation_);
			circles_.SetStartTop(true);
			curves_.SetStartTop(true);

			LoadPalette("arco iris.pal");

			if (create_title) Create_Title();

			UpdateCursors();

			context_menu_.MenuItems[idx_menu_aspect_ratio_].Checked = INTERP.GetAspectRatio(id_interpolator_);
			context_menu_.MenuItems[idx_menu_horizontal_mirror_].Checked = INTERP.GetHorizontalMirror(id_interpolator_);
			context_menu_.MenuItems[idx_menu_vertical_mirror_].Checked = INTERP.GetVerticalMirror(id_interpolator_);
			context_menu_.MenuItems[idx_menu_orthogonal_orientation_].Checked = INTERP.GetOrthogonalDataOrientation(id_interpolator_);
			context_menu_.MenuItems[idx_menu_histogram_].Checked = false;
			context_menu_.MenuItems[idx_menu_palette_visible_].Checked = PaletteVisible();

			CreateMeasures();

			form_config_ = new FormImageConfig(this);
			form_histogram_ = new FormHistogram(this);
			form_filtering_ = new FormFiltering(this);

			INTERP.GetCanvasLimits(ref x_pixel_min_, ref x_pixel_max_, ref y_pixel_min_, ref y_pixel_max_, ref x_canvas_size_, ref y_canvas_size_, id_interpolator_);
			INTERP.GetImageLimits(ref x_data_min_, ref x_data_max_, ref y_data_min_, ref y_data_max_, ref x_image_size_, ref y_image_size_, id_interpolator_);

			curves_.SetPictureBox(picture_box_);
			lines_.SetPictureBox(picture_box_);
			circles_.SetPictureBox(picture_box_);
			circles_.SetOffsetPixel(x_pixel_min_, x_canvas_size_ - x_pixel_max_, y_pixel_min_, y_canvas_size_ - y_pixel_max_);
			curves_.SetOffsetPixel(x_pixel_min_, x_canvas_size_ - x_pixel_max_, y_pixel_min_, y_canvas_size_ - y_pixel_max_);

			((ISupportInitialize)(picture_box_)).BeginInit();
			((ISupportInitialize)(picture_box_)).EndInit();
			picture_box_.Paint += new PaintEventHandler(PictureBox_Paint);
			picture_box_.SizeChanged += new EventHandler(PictureBox_SizeChanged);
			picture_box_.MouseMove += new MouseEventHandler(PictureBox_MouseMove);
			picture_box_.MouseDown += new MouseEventHandler(PictureBox_MouseDown);
			picture_box_.MouseUp += new MouseEventHandler(PictureBox_MouseUp);
			picture_box_.MouseWheel += new MouseEventHandler(PictureBox_MouseWheel);
			picture_box_.MouseClick += new MouseEventHandler(PictureBox_MouseClick);

			base.EventUpdatePalette += UpdatePalette;
			CanvasSizeChanged();
		}
		// -----------------------------------------------------------------------------
		/**

		*/
		// -----------------------------------------------------------------------------
		public void GateLinesEnabledFunction(Func<bool, Int32> set_function, Func<bool> get_function)
		{
			if (form_config_ != null) form_config_.GateLinesEnabledFunction(set_function, get_function);
		}
		// -----------------------------------------------------------------------------
		/**

		*/
		// -----------------------------------------------------------------------------
		public void GatePointsEnabledFunction(Func<bool, Int32> set_function, Func<bool> get_function)
		{ 
			if (form_config_ != null) form_config_.GatePointsEnabledFunction(set_function, get_function);
		}
        // -----------------------------------------------------------------------------
        /**

		*/
        // -----------------------------------------------------------------------------
        public void UpdatePaint()
        {
            Render_int16(data_, n_signals_, n_samples_);
            UpdateAxis();
            UpdateCursors();
            UpdatePolygons();
            Paint();
        }
		// -----------------------------------------------------------------------------
		/**
 
		*/
		// -----------------------------------------------------------------------------
		public void SetUpdateAppPaintFunction(Func<Int32> event_function)
		{
			UpdateAppPaintFunction = event_function;
			if (UpdateAppPaintFunction != null) selector_cursor_.EventUpdateAppPaint += EventUpdateAppPaint;
			else selector_cursor_.EventUpdateAppPaint -= EventUpdateAppPaint;
		}
		// -----------------------------------------------------------------------------
		/**
 
		*/
		// -----------------------------------------------------------------------------
		public void SetUpdateAppPaintFunctionEnabled(bool data)
		{
			update_app_paint_function_enabled_ = data;
		}
		// -----------------------------------------------------------------------------
		/**
 
		*/
		// -----------------------------------------------------------------------------
		public void SetSelectImageFunction(Func<Int32> event_function)
		{
			SelectImageFunction = event_function;
		}
		// -----------------------------------------------------------------------------
		/**
 
		*/
		// -----------------------------------------------------------------------------
		public void SetPolygonEnabled(bool data)
		{
			polygon_enabled_ = data;
			//if (data)
			{
				polygons_.Clear(); // Sólo se puede hacer un polígono
				new_polygon_ = null;
			}
		}
		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		public void KeyPress(char key_char)
		{
			if (key_char == Convert.ToChar(Keys.Escape))
			{
				SetPolygonEnabled(false);
			}
		}
		// -----------------------------------------------------------------------------
		/**
 
		*/
		// -----------------------------------------------------------------------------
		public void SetPolygonThreshold(float data)
		{
			polygon_threshold_ = data;
			if (new_polygon_ != null) new_polygon_.SetThreshold(polygon_threshold_);
		}
		// -----------------------------------------------------------------------------
		/**
 
		*/
		// -----------------------------------------------------------------------------
		public void RawDataMeasureEnabled(bool data)
		{
			if (measure_cursor_2_ != null) measure_cursor_2_.SetRawDataMeasureEnabled(data);
			if (measure_cursor_1_ != null) measure_cursor_1_.SetRawDataMeasureEnabled(data);
			if (measure_cursor_diff_ != null) measure_cursor_diff_.RawDataMeasureEnabled(data);
			if (form_config_ != null) form_config_.UpdateRawDataMeasureEnabled();
		}
		// -----------------------------------------------------------------------------
		/**
 
        */
		// -----------------------------------------------------------------------------
		public Rectangle GetImageRectangle()
		{
			Int32 left = 0, right = 0, top = 0, bottom = 0;
			if (panel_main_ != null)
			{
				left = panel_main_.Left;
				right = panel_main_.Right;
				top = panel_main_.Top;
				bottom = panel_main_.Bottom;
				if (panel_axis_y_ != null && panel_axis_y_.Visible) left += panel_axis_y_.Right;
				if (panel_palette_ != null && panel_palette_.Visible) right -= panel_palette_.Width;
				if (panel_measures_ != null && panel_measures_.Visible) top += panel_measures_.Bottom;
			}
			return new Rectangle(left, top, right - left, bottom - top);
		}
		// -----------------------------------------------------------------------------
		/**
 
        */
		// -----------------------------------------------------------------------------
		public void ResizeEnabled(bool data, bool resize = true)
		{
			if (data)
			{
				if (resize) CanvasSizeChanged();
				picture_box_.SizeChanged += new EventHandler(PictureBox_SizeChanged);
			}
			else picture_box_.SizeChanged -= PictureBox_SizeChanged;
		}
		// -----------------------------------------------------------------------------
		/**
 
        */
		// -----------------------------------------------------------------------------
		public void SetSignedData(bool data)
		{
			INTERP.SetSignedData(data, id_interpolator_);
		}
		// -----------------------------------------------------------------------------
		/**
 
        */
		// -----------------------------------------------------------------------------
		public void AddSignalAssociated_YY (CSignal signal)
		{
			signal_associated_vertical_ = signal;
			if (signal != null)
			{
				if (measure_cursor_1_ != null) measure_cursor_1_.AddAssociatedCursor_YY(signal.MeasureCursor_1);
				if (measure_cursor_2_ != null) measure_cursor_2_.AddAssociatedCursor_YY(signal.MeasureCursor_2);
			}				
		}
		// -----------------------------------------------------------------------------
		/**
 
        */
		// -----------------------------------------------------------------------------
		public void ClearSignalAssociated_YY()
		{
			signal_associated_vertical_ = null;
			if (measure_cursor_1_ != null) measure_cursor_1_.ClearAssociatedCursor_YY();
			if (measure_cursor_2_ != null) measure_cursor_2_.ClearAssociatedCursor_YY();
		}
		// -----------------------------------------------------------------------------
		/**
 
        */
		// -----------------------------------------------------------------------------
		public void AddSignalAssociated_XX(CSignal signal)
		{
			signal_associated_horizontal_ = signal;
			if (signal != null)
			{
				if (measure_cursor_1_ != null) measure_cursor_1_.AddAssociatedCursor_YY(signal.MeasureCursor_1);
				if (measure_cursor_2_ != null) measure_cursor_2_.AddAssociatedCursor_YY(signal.MeasureCursor_2);
			}
		}
		// -----------------------------------------------------------------------------
		/**
 
        */
		// -----------------------------------------------------------------------------
		public void ClearSignalAssociated_XX()
		{
			signal_associated_horizontal_ = null;
			if (measure_cursor_1_ != null) measure_cursor_1_.ClearAssociatedCursor_XX();
			if (measure_cursor_2_ != null) measure_cursor_2_.ClearAssociatedCursor_XX();
		}
        // -----------------------------------------------------------------------------
        /**
 
        */
        // -----------------------------------------------------------------------------
        //public void ClearSignalAssociated_YY()
        //{
        //    signal_associated_horizontal_ = null;
        //    if (measure_cursor_1_ != null) measure_cursor_1_.ClearAssociatedCursor_YY();
        //    if (measure_cursor_2_ != null) measure_cursor_2_.ClearAssociatedCursor_YY();
        //}
        // -----------------------------------------------------------------------------
        /**
 
        */
        // -----------------------------------------------------------------------------
        public void ClearImageAssociated_XX()
        {
            image_associated_xx_.Clear();
            if (measure_cursor_1_ != null) measure_cursor_1_.ClearAssociatedCursor_XX();
            if (measure_cursor_2_ != null) measure_cursor_2_.ClearAssociatedCursor_XX();
            if (selector_cursor_ != null) selector_cursor_.ClearAssociatedCursor_XX();
        }
        // -----------------------------------------------------------------------------
        /**
 
        */
        // -----------------------------------------------------------------------------
        public void ClearImageAssociated_YY()
        {
            image_associated_yy_.Clear();
            if (measure_cursor_1_ != null) measure_cursor_1_.ClearAssociatedCursor_YY();
            if (measure_cursor_2_ != null) measure_cursor_2_.ClearAssociatedCursor_YY();
            if (selector_cursor_ != null) selector_cursor_.ClearAssociatedCursor_YY();
        }
        // -----------------------------------------------------------------------------
        /**
 
        */
        // -----------------------------------------------------------------------------
        public void ClearImageAssociated_XY()
        {
            image_associated_xy_.Clear();
            if (measure_cursor_1_ != null) measure_cursor_1_.ClearAssociatedCursor_XY();
            if (measure_cursor_2_ != null) measure_cursor_2_.ClearAssociatedCursor_XY();
            if (selector_cursor_ != null) selector_cursor_.ClearAssociatedCursor_XY();
        }
        // -----------------------------------------------------------------------------
        /**
 
        */
        // -----------------------------------------------------------------------------
        public void ClearImageAssociated_YX()
        {
            image_associated_yx_.Clear();
            if (measure_cursor_1_ != null) measure_cursor_1_.ClearAssociatedCursor_YX();
            if (measure_cursor_2_ != null) measure_cursor_2_.ClearAssociatedCursor_YX();
            if (selector_cursor_ != null) selector_cursor_.ClearAssociatedCursor_YX();
        }
        // -----------------------------------------------------------------------------
        /**
 
        */
        // -----------------------------------------------------------------------------
        public void RemoveImageAssociated_XX(CGraph_Image image, bool event_enabled = false)
        {
            image_associated_xx_.Remove(image);
            if (image != null)
            {
                if (measure_cursor_1_ != null) measure_cursor_1_.RemoveAssociatedCursor_XX(image.MeasureCursor_1, event_enabled);
                if (measure_cursor_2_ != null) measure_cursor_2_.RemoveAssociatedCursor_XX(image.MeasureCursor_2, event_enabled);
                if (selector_cursor_ != null) selector_cursor_.RemoveAssociatedCursor_XX(image.SelectorCursor, event_enabled);
            }
        }
        // -----------------------------------------------------------------------------
        /**
 
        */
        // -----------------------------------------------------------------------------
        public void RemoveImageAssociated_YY(CGraph_Image image, bool event_enabled = false)
        {
            image_associated_xx_.Remove(image);
            if (image != null)
            {
                if (measure_cursor_1_ != null) measure_cursor_1_.RemoveAssociatedCursor_YY(image.MeasureCursor_1, event_enabled);
                if (measure_cursor_2_ != null) measure_cursor_2_.RemoveAssociatedCursor_YY(image.MeasureCursor_2, event_enabled);
                if (selector_cursor_ != null) selector_cursor_.RemoveAssociatedCursor_YY(image.SelectorCursor, event_enabled);
            }
        }
        // -----------------------------------------------------------------------------
        /**
 
        */
        // -----------------------------------------------------------------------------
        public void RemoveImageAssociated_XY(CGraph_Image image, bool event_enabled = false)
        {
            image_associated_xx_.Remove(image);
            if (image != null)
            {
                if (measure_cursor_1_ != null) measure_cursor_1_.RemoveAssociatedCursor_XY(image.MeasureCursor_1, event_enabled);
                if (measure_cursor_2_ != null) measure_cursor_2_.RemoveAssociatedCursor_XY(image.MeasureCursor_2, event_enabled);
                if (selector_cursor_ != null) selector_cursor_.RemoveAssociatedCursor_XY(image.SelectorCursor, event_enabled);
            }
        }
        // -----------------------------------------------------------------------------
        /**
 
        */
        // -----------------------------------------------------------------------------
        public void RemoveImageAssociated_YX(CGraph_Image image, bool event_enabled = false)
        {
            image_associated_xx_.Remove(image);
            if (image != null)
            {
                if (measure_cursor_1_ != null) measure_cursor_1_.RemoveAssociatedCursor_YX(image.MeasureCursor_1, event_enabled);
                if (measure_cursor_2_ != null) measure_cursor_2_.RemoveAssociatedCursor_YX(image.MeasureCursor_2, event_enabled);
                if (selector_cursor_ != null) selector_cursor_.RemoveAssociatedCursor_YX(image.SelectorCursor, event_enabled);
            }
        }
        // -----------------------------------------------------------------------------
        /**
 
        */
        // -----------------------------------------------------------------------------
        public void AddImageAssociated_XX(CGraph_Image image, bool event_enabled = false)
        {
            Int32 i;
            bool image_exists;

            for (i = 0, image_exists = false; !image_exists && i < image_associated_xx_.Count; i++)
            {
                if (image_associated_xx_[i] == image) image_exists = true;
            }
            if (!image_exists)
            {
                image_associated_xx_.Add(image);
                if (image != null)
                {
                    if (measure_cursor_1_ != null) measure_cursor_1_.AddAssociatedCursor_XX(image.MeasureCursor_1, event_enabled);
                    if (measure_cursor_2_ != null) measure_cursor_2_.AddAssociatedCursor_XX(image.MeasureCursor_2, event_enabled);
                    if (selector_cursor_ != null) selector_cursor_.AddAssociatedCursor_XX(image.SelectorCursor, event_enabled);
                }
            }
        }
        // -----------------------------------------------------------------------------
        /**
 
        */
        // -----------------------------------------------------------------------------
        public void AddImageAssociated_YY(CGraph_Image image, bool event_enabled = false)
		{
			Int32 i;
			bool image_exists;

			for (i = 0, image_exists = false; !image_exists && i < image_associated_yy_.Count; i++)
			{
				if (image_associated_yy_[i] == image) image_exists = true;
			}
			if (!image_exists)
			{
                image_associated_yy_.Add(image);
				if (image != null)
				{
					if (measure_cursor_1_ != null) measure_cursor_1_.AddAssociatedCursor_YY(image.MeasureCursor_1, event_enabled);
					if (measure_cursor_2_ != null) measure_cursor_2_.AddAssociatedCursor_YY(image.MeasureCursor_2, event_enabled);
					if (selector_cursor_ != null) selector_cursor_.AddAssociatedCursor_YY(image.SelectorCursor, event_enabled);
				}
			}
		}
		// -----------------------------------------------------------------------------
		/**
 
        */
		// -----------------------------------------------------------------------------
		public void AddImageAssociated_YX(CGraph_Image image)
		{
			Int32 i;
			bool image_exists;

			for (i = 0, image_exists = false; !image_exists && i < image_associated_xx_.Count; i++)
			{
				if (image_associated_xx_[i] == image) image_exists = true;
			}
			if (!image_exists)
			{
                image_associated_yy_.Add(image);
				if (image != null)
				{
					if (measure_cursor_1_ != null) measure_cursor_1_.AddAssociatedCursor_YX(image.MeasureCursor_1);
					if (measure_cursor_2_ != null) measure_cursor_2_.AddAssociatedCursor_YX(image.MeasureCursor_2);
					if (selector_cursor_ != null) selector_cursor_.AddAssociatedCursor_YX(image.SelectorCursor);
				}
			}
		}
		// -----------------------------------------------------------------------------
		/**
 
        */
		// -----------------------------------------------------------------------------
		public void AddImageAssociated_XY(CGraph_Image image, bool event_enabled = false)
		{
			Int32 i;
			bool image_exists;

            for (i = 0, image_exists = false; !image_exists && i < image_associated_xy_.Count; i++)
            {
                if (image_associated_xy_[i] == image) image_exists = true;
            }
            if (!image_exists)
			{
                image_associated_xy_.Add(image);
				if (image != null)
				{
					if (measure_cursor_1_ != null) measure_cursor_1_.AddAssociatedCursor_XY(image.MeasureCursor_1, event_enabled);
					if (measure_cursor_2_ != null) measure_cursor_2_.AddAssociatedCursor_XY(image.MeasureCursor_2 , event_enabled);
					if (selector_cursor_ != null) selector_cursor_.AddAssociatedCursor_XY(image.SelectorCursor, event_enabled);
				}
			}
		}
		// -----------------------------------------------------------------------------
		/**
 
        */
		// -----------------------------------------------------------------------------
		public void AddImageAssociated(CGraph_Image image)
		{
			Int32 i;
			bool image_exists;

			for (i = 0, image_exists = false; !image_exists && i < image_associated_xx_.Count; i++)
			{
				if (image_associated_xx_[i] == image) image_exists = true;
			}
			if (!image_exists)
			{
				image_associated_.Add(image);
				if (image != null)
				{
					if (measure_cursor_1_ != null)
					{
						measure_cursor_1_.AddAssociatedCursor_XX(image.MeasureCursor_1);
						measure_cursor_1_.AddAssociatedCursor_YY(image.MeasureCursor_1);
					}
					if (measure_cursor_2_ != null)
					{
						measure_cursor_2_.AddAssociatedCursor_XX(image.MeasureCursor_2);
						measure_cursor_2_.AddAssociatedCursor_YY(image.MeasureCursor_2);
					}
					if (selector_cursor_ != null)
					{
						selector_cursor_.AddAssociatedCursor_XX(image.SelectorCursor);
						selector_cursor_.AddAssociatedCursor_YY(image.SelectorCursor);
					}
				}
			}
		}
		// -----------------------------------------------------------------------------
		/**
 
        */
		// -----------------------------------------------------------------------------
		public Int32 PositionToValueDataFunction(Func<Int16, Int32, float> DataValuefunction, Func<Int32, float> DataValueMinFunction, Func<Int32, float> DataValueMaxFunction,
			Func<Int32, Int32> DataRawMinFunction, Func<Int32, Int32> DataRawMaxFunction)
		{
			PositionToValueData_int16 = DataValuefunction;
			DataValueMinimum = DataValueMinFunction;
			DataValueMaximum = DataValueMaxFunction;
			if (DataValueMinimum != null) data_value_min_ = DataValueMinimum(id_vch_);
			if (DataValueMaximum != null) data_value_max_ = DataValueMaximum(id_vch_);

			DataRawMinimum = DataRawMinFunction;
			DataRawMaximum = DataRawMaxFunction;
			if (DataRawMinimum != null) data_raw_min_ = DataRawMinimum(id_vch_);
			if (DataRawMaximum != null) data_raw_max_ = DataRawMaximum(id_vch_);

			SetContextMenuVisible(Constants.MEASURE_DataValue, PositionToValueData_int16 != null);
			SetContextMenuVisible(Constants.MEASURE_DataRaw, PositionToValueData_int16 != null);
			measure_cursor_1_.EnableMeasure_DataValue = true;
			measure_cursor_1_.EnableMeasure_DataRaw = true;
			measure_cursor_2_.EnableMeasure_DataValue = true;
			measure_cursor_2_.EnableMeasure_DataRaw = true;
			//measure_diff_data_value_.enabled = true;
			//measure_diff_data_raw_.enabled = true;
			//measure_diff_data_sample_.enabled = true;
			//measure_diff_data_line_.enabled = true;
			UpdateMeasurePosition();
			UpdateCursorMeasureMenu();
			return 0;
		}
		// -----------------------------------------------------------------------------
		/**
 
        */
		// -----------------------------------------------------------------------------
		public Int32 Stride()
		{
			return bitmap_data_ == null ? 0 : bitmap_data_.Stride;
		}
		// -----------------------------------------------------------------------------
		/**
 
        */
		// -----------------------------------------------------------------------------
		public Int32 SetBeamformer(Int32 n_parallel_lines, Int32 n_beamformers)
		{
			INTERP.SetBeamformer(n_parallel_lines, n_beamformers, id_interpolator_);
			return 0;
		}
		// -----------------------------------------------------------------------------
		/**
 
        */
		// -----------------------------------------------------------------------------
		public void SetParallelLinesBlock(Int32 data)
		{
			INTERP.SetParallelLinesBlock(data, id_interpolator_);
			n_parallel_lines_block_ = data;
		}
		// -----------------------------------------------------------------------------
		/**
 
        */
		// -----------------------------------------------------------------------------
		public void SetLineToPosition(UInt16[] data)
		{
			if (data.Length > 0)
			{
				INTERP.SetLineToPosition(data, id_interpolator_);
				line_to_position_ = data.Clone() as UInt16[];
			}
		}
		// -----------------------------------------------------------------------------
		/**
 
        */
		// -----------------------------------------------------------------------------
		public new Int32 SetPaletteRangeValue(float min_amplitude_fsh, float max_amplitude_fsh)
		{
			min_amplitude_fsh_ = min_amplitude_fsh;
			max_amplitude_fsh_ = max_amplitude_fsh;
			base.SetPaletteRangeValue(min_amplitude_fsh_, max_amplitude_fsh_);
			return 0;
		}
		// -----------------------------------------------------------------------------
		/**

		*/
		// -----------------------------------------------------------------------------
		public new void SetPaletteSignalAmplitude(float range_min, float range_max)
		{
			base.SetPaletteSignalAmplitude(range_min, range_max);
		}
		// -----------------------------------------------------------------------------
		/**
	 
		*/
		// -----------------------------------------------------------------------------
		public void SetDataFormatRows (bool data)
		{
			data_format_rows_ = data;
			INTERP.Config(size_ratio_, orthogonal_data_format_orientation_, data_format_rows_, id_interpolator_);
			INTERP.GetCanvasLimits(ref x_pixel_min_, ref x_pixel_max_, ref y_pixel_min_, ref y_pixel_max_, ref x_canvas_size_, ref y_canvas_size_, id_interpolator_);
			INTERP.GetImageLimits(ref x_data_min_, ref x_data_max_, ref y_data_min_, ref y_data_max_, ref x_image_size_, ref y_image_size_, id_interpolator_);
			UpdateAxis();
			circles_.SetOffsetPixel(x_pixel_min_, x_canvas_size_ - x_pixel_max_, y_pixel_min_, y_canvas_size_ - y_pixel_max_);
			curves_.SetOffsetPixel(x_pixel_min_, x_canvas_size_ - x_pixel_max_, y_pixel_min_, y_canvas_size_ - y_pixel_max_);
		}
		// -----------------------------------------------------------------------------
		/**

		*/
		// -----------------------------------------------------------------------------
		public void SetAspectRatio(bool data)
		{
			if (!set_enabled_) return;
			set_enabled_ = false;
			INTERP.SetAspectRatio(data, id_interpolator_);
			INTERP.GetCanvasLimits(ref x_pixel_min_, ref x_pixel_max_, ref y_pixel_min_, ref y_pixel_max_, ref x_canvas_size_, ref y_canvas_size_, id_interpolator_);
			UpdateCursors();
			UpdateAxis();
			if (picture_box_.ContextMenu != null)
				picture_box_.ContextMenu.MenuItems[idx_menu_aspect_ratio_].Checked = INTERP.GetAspectRatio(id_interpolator_);

			if (image_associated_ != null)
			{
				foreach (CGraph_Image item in image_associated_)
					item.SetAspectRatio(data);
			}
			Render_int16(data_, n_signals_, n_samples_);
			UpdateCursors();
			UpdateAxis();
			UpdatePolygons();
			Paint();
			circles_.SetOffsetPixel(x_pixel_min_, x_canvas_size_ - x_pixel_max_, y_pixel_min_, y_canvas_size_ - y_pixel_max_);
			curves_.SetOffsetPixel(x_pixel_min_, x_canvas_size_ - x_pixel_max_, y_pixel_min_, y_canvas_size_ - y_pixel_max_);
			set_enabled_ = true;
		}
		// -----------------------------------------------------------------------------
		/**

		*/
		// -----------------------------------------------------------------------------
		public void SetPaletteVisible(bool data)
		{
			if (!set_enabled_) return;
			set_enabled_ = false;
			PaletteVisible(data);
			if (picture_box_.ContextMenu != null)
				picture_box_.ContextMenu.MenuItems[idx_menu_palette_visible_].Checked = PaletteVisible();
			set_enabled_ = true;
		}
		// -----------------------------------------------------------------------------
		/**
	 
		*/
		// -----------------------------------------------------------------------------
		public Int32 ResizeData ( float[] x_coordinate_entry_point_line,
							float[] z_coordinate_entry_point_line,
							float[] angle_entry_point_line,
							float[] coordinate_samples_line,
							float x_start_range,
							float x_end_range,
							float y_start_range,
							float y_end_range,
							int scan_type)
		{
			if (coordinate_samples_line.Length == 0) return E.Log(E.PARAMETER);
			if (x_coordinate_entry_point_line.Length == 0) return E.Log(E.PARAMETER);
			if (z_coordinate_entry_point_line.Length != x_coordinate_entry_point_line.Length) return E.Log(E.PARAMETER);
			if (angle_entry_point_line.Length != x_coordinate_entry_point_line.Length) return E.Log(E.PARAMETER);

            ClearImage();
			ScanType = scan_type;

			INTERP.ResizeData(y_start_range, x_coordinate_entry_point_line, z_coordinate_entry_point_line, angle_entry_point_line, coordinate_samples_line, id_interpolator_);
			//INTERP.GetCanvasLimits(ref x_pixel_min_, ref x_pixel_max_, ref y_pixel_min_, ref y_pixel_max_, ref x_canvas_size_, ref y_canvas_size_, id_interpolator_);
			INTERP.GetImageLimits(ref x_data_min_, ref x_data_max_, ref y_data_min_, ref y_data_max_, ref x_image_size_, ref y_image_size_, id_interpolator_);
			CanvasSizeChanged();
            UpdateCursors();
			Grid(5, 4);
			//UpdateMeasurePosition();
			UpdateAxis();
			curves_.RangeValue_X(x_data_min_, x_data_max_);
			curves_.RangeValue_Y(y_data_min_, y_data_max_);
            //curves_.RangeValue_X(y_data_min_, y_data_max_);
            //curves_.RangeValue_Y(x_data_min_, x_data_max_);
            return 0;
		}
		// -----------------------------------------------------------------------------
		/**
	 
		*/
		// -----------------------------------------------------------------------------
		public Int32 ResizeData(Int32 n_samples, Int32 n_lines, float start_samples_axis, float resolution_samples_axis, float start_lines_axis, float resolution_lines_axis)
		{
			ClearImage();
			ScanType = UTGraph.Constants.SCAN_Square;

			INTERP.ResizeDataSquare(n_samples, n_lines, start_samples_axis, resolution_samples_axis, start_lines_axis, resolution_lines_axis, id_interpolator_);
			//INTERP.GetCanvasLimits(ref x_pixel_min_, ref x_pixel_max_, ref y_pixel_min_, ref y_pixel_max_, ref x_canvas_size_, ref y_canvas_size_, id_interpolator_);
			INTERP.GetImageLimits(ref x_data_min_, ref x_data_max_, ref y_data_min_, ref y_data_max_, ref x_image_size_, ref y_image_size_, id_interpolator_);
			CanvasSizeChanged();
			UpdateCursors();
			Grid(5, 4);
			//UpdateMeasurePosition();
			UpdateAxis();
			resolution_samples_axis_ = resolution_samples_axis;
			resolution_lines_axis_ = resolution_lines_axis;
			curves_.RangeValue_X(x_data_min_, x_data_max_);
			curves_.RangeValue_Y(y_data_min_, y_data_max_);
			//curves_.RangeValue_X(y_data_min_, y_data_max_);
			//curves_.RangeValue_Y(x_data_min_, x_data_max_);
			return 0;
		}
		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		public void Create_Title()
		{
			panel_title_ = new Panel
			{
				Dock = DockStyle.Top,
				Name = "panel_title_",
				BackColor = Color.AliceBlue,
				Height = title_font_.Height + 4,
				TabIndex = 0,
				BorderStyle = BorderStyle.None,
				TabStop = false,				
			};
            panel_title_.Resize += new EventHandler(PanelTitleResized);

            //combobox_interpolator_ = new ComboBox
            //{
            //	Dock = DockStyle.Right,
            //	Name = "combobox_Interpolator_",
            //	//Text = "Hola",
            //	//Font = title_font_,
            //	AutoSize = false,
            //	//Margin = new Padding(0, 0, 0, 0),
            //	//Padding = new Padding(0, 0, 0, 0),
            //	//TextAlign = ContentAlignment.MiddleCenter,
            //	//BackColor = Color.Transparent,
            //	//BorderStyle = BorderStyle.Fixed3D,
            //	Size = new Size(90, 20),
            //	TabIndex = 0,
            //	Text = "Not Interp",
            //	TabStop = false
            //};
            //combobox_interpolator_.Items.Add("Not Interp");
            //combobox_interpolator_.Items.Add("Interp");
            ////combobox_interpolator_.Items.Add("Low Interpolated");
            ////combobox_interpolator_.Items.Add("High Interpolated");
            ////combobox_interpolator_.Items.Add("Bilinear Interpolated");
            ////combobox_interpolator_.Items.Add("Bicubic Interpolated");
            ////combobox_interpolator_.Items.Add("Nearest Neighbour Interpolated");
            ////combobox_interpolator_.Items.Add("High Quality Bilinear Interpolated");
            ////combobox_interpolator_.Items.Add("High Quality Bicubic Interpolated");
            //combobox_interpolator_.SelectedIndexChanged += new EventHandler(comboBox_interpolator_SelectedIndexChanged);
            //panel_title_.Controls.Add(combobox_interpolator_);

            label_title_ = new Label
			{
				Dock = DockStyle.None,
				Name = "panel_title_",
				Font = title_font_,
				AutoSize = false,
				Margin = new Padding(0, 0, 0, 0),
				Padding = new Padding(0, 0, 0, 0),
				TextAlign = ContentAlignment.TopCenter,
				BackColor = Color.Transparent,
				BorderStyle = BorderStyle.None,
				TabIndex = 0,
				TabStop = false,
                Location = new Point(0, 0),
            };
			label_title_.Click += new EventHandler(EventSelectImage);
			panel_title_.Controls.Add(label_title_);
			//panel_top_.Controls.Add(panel_title_);
			if (panel_main_ != null) panel_main_.Controls.Add(panel_title_);
		}
		// -----------------------------------------------------------------------------
		/**
	 
		*/
		// -----------------------------------------------------------------------------
		public Int32 Config (	float min_amplitude_fsh,
							float max_amplitude_fsh,
							float[] x_coordinate_entry_point_line, 
							float[] z_coordinate_entry_point_line, 
							float[] angle_entry_point_line,
							float[] coordinate_samples_line,
							int scan_type,
							bool update = true)
		{
			if (coordinate_samples_line.Length == 0) return E.Log(E.PARAMETER);
			if (x_coordinate_entry_point_line.Length == 0) return E.Log(E.PARAMETER);
			if (z_coordinate_entry_point_line.Length != x_coordinate_entry_point_line.Length) return E.Log(E.PARAMETER);
			if (angle_entry_point_line.Length != x_coordinate_entry_point_line.Length) return E.Log(E.PARAMETER);

			ClearImage();
			min_amplitude_fsh_ = min_amplitude_fsh;
			max_amplitude_fsh_ = max_amplitude_fsh;
			ScanType = scan_type;

			Grid(5, 4);
			UpdateAxis();
			SetPaletteRangeValue(min_amplitude_fsh_, max_amplitude_fsh_);

			curves_.RangeValue_X(x_data_min_, x_data_max_);
			curves_.RangeValue_Y(y_data_min_, y_data_max_);
			return 0;
		}
		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		public bool Visible()
		{
			bool result = false;

			if (picture_box_ != null && panel_main_ != null) result = picture_box_.Visible && panel_main_.Visible;
			return result;
		}
		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		public void Visible(bool data)
		{
			if (picture_box_ != null) picture_box_.Visible = data;
		}
		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		public void InterpolatorSelectVisible(bool data)
		{
			if (combobox_interpolator_ != null) combobox_interpolator_.Visible = data;
		}
		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		public Int32 UpdateAxis()
		{
			if (UpdateLimitsAxis() == 0)
			{
				if (axis_y_ != null)
				{
					axis_y_.Config(y_axis_min_, y_axis_max_);
				}
				if (axis_x_ != null)
				{
					axis_x_.Config(x_axis_min_, x_axis_max_);
					if (axis_y_ != null) axis_x_.SetOffsetStart(axis_y_.Width);
				}
				if (INTERP.GetOrthogonalDataOrientation(id_interpolator_))
				{
					if (track_bar_x_ != null && x_image_size_ > 0) track_bar_x_.Maximum = y_image_size_ - 1;
					if (track_bar_y_ != null && y_image_size_ > 0) track_bar_y_.Maximum = x_image_size_ - 1;
				}
				else
				{
					if (track_bar_x_ != null && x_image_size_ > 0) track_bar_x_.Maximum = x_image_size_ - 1;
					if (track_bar_y_ != null && y_image_size_ > 0) track_bar_y_.Maximum = y_image_size_ - 1;
				}
				UpdateMeasurePosition();
				//UpdatePanelMeasurePosition();
				//UpdateMeasurePosition();
			}
			return 0;
		}
		// -----------------------------------------------------------------------------
		/**
 
        */
		// -----------------------------------------------------------------------------
		public void RangeConfig(float min_range_value, float max_range_value, String unit)
		{
			y_axis_min_ = min_range_value;
			y_axis_max_ = max_range_value;
			//UpdateAxis();
			if (!orthogonal_data_format_orientation_)
			{
				axis_y_.Config(min_range_value, max_range_value);
				axis_y_.SetUnit(unit);
			}
			else
			{
				axis_x_.Config(min_range_value, max_range_value);
				axis_x_.SetUnit(unit);
			}
		}
		// -----------------------------------------------------------------------------
		/**

		*/
		// -----------------------------------------------------------------------------
		private void UpdatePolygons()
		{
			if (!PolygonPaint) return;
			foreach (CPolygon item in polygons_) item.Resize();
			PaintPolygons();
		}
		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		public Int32 GetPositionSelected_X()
		{
			Int32 result = 0;

			if (track_bar_x_.Orientation == Orientation.Vertical) result = track_bar_x_.Maximum - track_bar_x_.Value;
			else result = track_bar_x_.Value;
			return result + x_data_min_;
		}
		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		public Int32 GetPositionSelected_Y()
		{
			Int32 result = 0;

			if (track_bar_y_.Orientation == Orientation.Vertical)
			{
				if (track_bar_y_.RightToLeft == RightToLeft.Yes) result = track_bar_y_.Value;
				else result = track_bar_y_.Maximum - track_bar_y_.Value;
			}
			else result = track_bar_y_.Value;
			return result + y_data_min_;
		}
		// -----------------------------------------------------------------------------
		/**

		*/
		// -----------------------------------------------------------------------------
		[MethodImplAttribute(MethodImplOptions.AggressiveInlining)]
		public bool LockBits(Int32 width, Int32 height)
		{
			Int32 size_mem;

			if (LocksBitmap())
			{
				// Lock bitmap and return bitmap data
				bitmap_data_ = image_.LockBits(new Rectangle(0, 0, width, height),
													ImageLockMode.ReadWrite,
													image_.PixelFormat);

				// Create byte array to copy pixel values
				size_mem = bitmap_data_.Stride * height;
				if (pixels_ == null || size_mem != pixels_.Length) pixels_ = new byte[size_mem];
				ptr_image_ = bitmap_data_.Scan0;
				return true;
			}
			else return false;
		}
		// -----------------------------------------------------------------------------
		/**

*/
		// -----------------------------------------------------------------------------
		[MethodImplAttribute(MethodImplOptions.AggressiveInlining)]
		public bool LockBits()
        {
        Int32 size_mem;

			if (image_ != null && LocksBitmap())
			{
				// Lock bitmap and return bitmap data
				bitmap_data_ = image_.LockBits(new Rectangle(0, 0, image_.Width, image_.Height), ImageLockMode.ReadWrite, image_.PixelFormat);

				// Create byte array to copy pixel values
				size_mem = bitmap_data_.Stride * picture_box_.Height;
				if (pixels_ == null || size_mem != pixels_.Length) pixels_ = new byte[size_mem];
				ptr_image_ = bitmap_data_.Scan0;
				return true;
			}
			else return false;
        }
		// -----------------------------------------------------------------------------
		/**

		*/
		// -----------------------------------------------------------------------------
		[MethodImplAttribute(MethodImplOptions.AggressiveInlining)]
		public void ClearImage()
		{
			if (pixels_ != null) Array.Clear(pixels_, 0, pixels_.Length);
			if (data_!= null) Array.Resize(ref data_, 0);
		}
		// -----------------------------------------------------------------------------
		/**

		*/
		// -----------------------------------------------------------------------------
		[MethodImplAttribute(MethodImplOptions.AggressiveInlining)]
        public void UnLockBits()
        {
            // Copy data from byte array to pointer
			if (bitmap_data_.Stride * bitmap_data_.Height == pixels_.Length)
				Marshal.Copy(pixels_, 0, ptr_image_, pixels_.Length);

            // Unlock bitmap data
            image_.UnlockBits(bitmap_data_);
			UnLocksBitmap();
		}
		// -----------------------------------------------------------------------------
		/**

		*/
		// -----------------------------------------------------------------------------
		public void CanvasSizeChanged()
		{
			if (picture_box_ == null) return;

            ResizePanelMain();
			if (axis_x_ != null) axis_x_.Resize();
			if (axis_y_ != null) axis_y_.Resize();
			if (interpolator_enabled_)
			{
				if (picture_box_.Height > 0 && picture_box_.Width > 0)
				{
					if (LocksBitmap())
					{
						image_ = new Bitmap(picture_box_.Width, picture_box_.Height, PixelFormat.Format8bppIndexed);
						image_polygon_ = new Bitmap(image_);
						image_canvas_ = new Bitmap(image_);
						bitmap_data_ = image_.LockBits(new Rectangle(0, 0, image_.Width, image_.Height), ImageLockMode.ReadWrite, image_.PixelFormat);
						image_.UnlockBits(bitmap_data_);
						if ((picture_box_ != null && picture_box_.Visible) && (panel_main_ != null && panel_main_.Visible))
						{
							base.UpdatePalette();
							INTERP.ResizeCanvas(bitmap_data_.Stride, bitmap_data_.Height, id_interpolator_);
							INTERP.GetCanvasLimits(ref x_pixel_min_, ref x_pixel_max_, ref y_pixel_min_, ref y_pixel_max_, ref x_canvas_size_, ref y_canvas_size_, id_interpolator_);
							INTERP.GetImageLimits(ref x_data_min_, ref x_data_max_, ref y_data_min_, ref y_data_max_, ref x_image_size_, ref y_image_size_, id_interpolator_);
							UpdateCursors();
							//UpdateAxis();
							UnLocksBitmap();
							UpdatePolygons();
							circles_.SetOffsetPixel(x_pixel_min_, x_canvas_size_ - x_pixel_max_, y_pixel_min_, y_canvas_size_ - y_pixel_max_);
							curves_.SetOffsetPixel(x_pixel_min_, x_canvas_size_ - x_pixel_max_, y_pixel_min_, y_canvas_size_ - y_pixel_max_);
							Render_int16(data_, n_signals_, n_samples_);
						}
					}
				}
			}
			if ((picture_box_ != null && picture_box_.Visible) && (panel_main_ != null && panel_main_.Visible)) Paint();
			if (CanvasResizeExternalFunction != null) CanvasResizeExternalFunction();
        }
        // -----------------------------------------------------------------------------
        /**
         
        */
        // -----------------------------------------------------------------------------u
        public void Grid(Int32 x_grid, Int32 y_grid)
        {
            x_grid_ = x_grid;
            y_grid_ = y_grid;
        }
        // -----------------------------------------------------------------------------
        /**
         
        */
        // -----------------------------------------------------------------------------
        public new void Paint()
        {
			Graphics graph = null;

			if (disabled_paint_) return;

			// Selector Cursor
			if (selector_cursor_ != null && selector_cursor_.Enabled)
			{
				if (signal_associated_vertical_ != null || signal_associated_horizontal_ != null)
				{
					GetSignalSelected_X(ref selected_signal_);
					if (signal_associated_vertical_ != null) signal_associated_vertical_.Render_int16(selected_signal_);
					if (signal_associated_horizontal_ != null) signal_associated_horizontal_.Render_int16(selected_signal_);
				}
			}

			if (picture_box_ != null && !picture_box_.Visible) return;
			if (panel_main_ != null && !panel_main_.Visible) return;

			if (image_ != null && image_canvas_ != null)
			{
				using (graph = Graphics.FromImage(image_canvas_))
				{
					graph.Clip = new Region(new Rectangle(0, 0, image_canvas_.Width, image_canvas_.Height));
					graph.DrawImage(image_, 0, 0);

					if (PolygonPaint && (polygon_enabled_ || polygons_.Count > 0))
					{
						image_polygon_.MakeTransparent();
						graph.DrawImage(image_polygon_, 0, 0);
					}

					// Selector Cursor
					if (selector_cursor_ != null & selector_cursor_.Enabled)
					{
						selector_cursor_.Paint(graph, new Rectangle(x_pixel_min_, y_pixel_min_, x_pixel_max_ - x_pixel_min_, y_pixel_max_ - y_pixel_min_));
					}

					// Measure Cursor
					if (measure_cursor_1_ != null) measure_cursor_1_.Paint(graph, new Rectangle(x_pixel_min_, y_pixel_min_, x_pixel_max_ - x_pixel_min_, y_pixel_max_ - y_pixel_min_));
					if (measure_cursor_2_ != null) measure_cursor_2_.Paint(graph, new Rectangle(x_pixel_min_, y_pixel_min_, x_pixel_max_ - x_pixel_min_, y_pixel_max_ - y_pixel_min_));
					if (measure_cursor_diff_ != null) measure_cursor_diff_.Paint(graph, new Rectangle(x_pixel_min_, y_pixel_min_, x_pixel_max_ - x_pixel_min_, y_pixel_max_ - y_pixel_min_));			
                }
			}
            picture_box_.Invalidate();

            if (axis_x_ != null) axis_x_.Paint();
			if (axis_y_ != null) axis_y_.Paint();

			if (PaletteChanged && form_histogram_ != null) form_histogram_.UpdateHistogram();
			PaintPolygons();

			PaletteChanged = false;
		}
		// -----------------------------------------------------------------------------
		/**

        */
		// -----------------------------------------------------------------------------
		[MethodImplAttribute(MethodImplOptions.AggressiveInlining)]
		public Int32 Render_int16(Int16[] data, Int32 n_signals, Int32 n_samples)
		{
			if (disabled_paint_) return 0;
			//if (picture_box_.Height <= 0 || picture_box_.Width <= 0) return 0;
			if (data == null || data.Length == 0) return 0;
			if (Visible() && picture_box_.Height > 0 && picture_box_.Width > 0 && LockBits())
			{
				//INTERP.Paint_int16(pixels_, (UInt32)pixels_.Length, data, (UInt32)(n_signals * n_samples), id_interpolator_);
				INTERP.Paint_int16(pixels_, (UInt32)pixels_.Length, data, (UInt32)data.Length, id_interpolator_);
				UnLockBits();
				if (render_function_ != null) render_function_(pixels_, bitmap_data_.Stride, picture_box_.Height, pallette_bytes_.ToArray());
			}
			data_ = data.Clone() as Int16[];
			n_signals_ = n_signals;
			n_samples_ = n_samples;
			return 0;
		}
		// -----------------------------------------------------------------------------
		/**

        */
		// -----------------------------------------------------------------------------
		[MethodImplAttribute(MethodImplOptions.AggressiveInlining)]
		public Int32 Render_int8(SByte[] data, Int32 n_ascan, Int32 n_samples)
		{
			float data_1, data_2;

			if (picture_box_.Height <= 0 || picture_box_.Width <= 0) return 0;
			if (data == null || data.Length == 0) return 0;

			if (LockBits())
			{
				INTERP.Paint_int8(pixels_, (UInt32)pixels_.Length, data, (UInt32)(n_ascan * n_samples), id_interpolator_);
				UnLockBits();

				if (PositionToValueData_int16 != null)
				{
					data_1 = data_2 = 0;
					if (measure_cursor_1_ != null && measure_cursor_1_.EnableMeasure_DataValue)// || measure_diff_data_value_.enabled))
					{
						if (measure_cursor_1_.SampleIndex >= 0 && measure_cursor_1_.SampleIndex < data.Length)
						{
							data_1 = PositionToValueData_int16(data[measure_cursor_1_.SampleIndex], -1);
							if (measure_cursor_1_ != null && measure_cursor_1_.EnableMeasure_DataValue) measure_cursor_1_.SetMeasure_DataValue(data_1);
						}
					}
					if (measure_cursor_2_ != null && measure_cursor_2_.EnableMeasure_DataValue)// || measure_diff_data_value_.enabled))
					{
						if (measure_cursor_2_.SampleIndex >= 0 && measure_cursor_2_.SampleIndex < data.Length)
						{
							data_2 = PositionToValueData_int16(data[measure_cursor_2_.SampleIndex], -1);
							if (measure_cursor_2_ != null && measure_cursor_2_.EnableMeasure_DataValue) measure_cursor_2_.SetMeasure_DataValue(data_2);
						}
					}
					//LabelMeasureDiff_DataValue(Math.Abs(data_1 - data_2));
				}
				data_1 = data_2 = 0;
				if (measure_cursor_1_ != null && measure_cursor_1_.EnableMeasure_DataRaw)// || measure_diff_data_raw_.enabled))
				{
					if (measure_cursor_1_.SampleIndex >= 0 && measure_cursor_1_.SampleIndex < data.Length)
					{
						data_1 = data[measure_cursor_1_.SampleIndex];
						if (measure_cursor_1_ != null && measure_cursor_1_.EnableMeasure_DataRaw) measure_cursor_1_.SetMeasure_DataRaw(data_1);
					}
				}
				if (measure_cursor_2_ != null && measure_cursor_2_.EnableMeasure_DataRaw)// || measure_diff_data_raw_.enabled))
				{
					if (measure_cursor_2_.SampleIndex >= 0 && measure_cursor_2_.SampleIndex < data.Length)
					{
						data_2 = data[measure_cursor_2_.SampleIndex];
						if (measure_cursor_2_ != null && measure_cursor_2_.EnableMeasure_DataRaw) measure_cursor_2_.SetMeasure_DataRaw(data_2);
					}
				}
				//LabelMeasureDiff_DataRaw(Math.Abs(data_1 - data_2));
			}
			return 0;
		}
		// -----------------------------------------------------------------------------
		/**

		*/
		// -----------------------------------------------------------------------------
		public Int32 GetLine(Int16[] image, Int16[] line, Int32 id_line)
		{
			Int32 result = -1;

			if ((result = INTERP.GetLine(image, line, id_line, id_interpolator_)) < 0)
				return E.Log(result);
			return result;
		}
		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		//public void LabelMeasureDiff_X(float data)
		//{
		//	if (measure_diff_x_.label != null)
		//	{
		//		if (measure_diff_x_.name != "")
		//			measure_diff_x_.label.Text = measure_diff_x_.name + ": " + data.ToString(measure_diff_x_.format) + " " + measure_diff_x_.unit;
		//		else
		//			measure_diff_x_.label.Text = data.ToString(measure_diff_x_.format) + " " + measure_diff_x_.unit;
		//	}
		//}
		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		//public void LabelMeasureDiff_Y(float data)
		//{
		//	if (measure_diff_y_.label != null)
		//	{
		//		if (measure_diff_y_.name != "")
		//			measure_diff_y_.label.Text = measure_diff_y_.name + ": " + data.ToString(measure_diff_y_.format) + " " + measure_diff_y_.unit;
		//		else
		//			measure_diff_y_.label.Text = data.ToString(measure_diff_y_.format) + " " + measure_diff_y_.unit;
		//	}
		//}
		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		//public void LabelMeasureDiff_CoordinatesValue(float x, float y)
		//{
		//	if (measure_diff_coordinates_value_.label != null)
		//	{
		//		measure_diff_coordinates_value_.label.Text = "(" + x.ToString(measure_diff_x_.format) + " " + measure_diff_x_.unit + " / " +
		//			y.ToString(measure_diff_y_.format) + " " + measure_diff_y_.unit + ")";
		//	}
		//}
		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		//public void LabelMeasureDiff_CoordinatesPosition(float x, float y)
		//{
		//	if (measure_diff_coordinates_position_.label != null)
		//	{
		//		measure_diff_coordinates_position_.label.Text = "(" + x.ToString(measure_diff_data_sample_.format) + " " + measure_diff_data_sample_.unit + " / " +
		//			y.ToString(measure_diff_data_line_.format) + " " + measure_diff_data_line_.unit + ")";
		//	}
		//}
		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		//public void LabelMeasureDiff_Path(float data)
		//{
		//	if (measure_diff_path_range_.label != null)
		//	{
		//		if (measure_diff_path_range_.name != "")
		//			measure_diff_path_range_.label.Text = measure_diff_path_range_.name + ": " + data.ToString(measure_diff_path_range_.format) + " " + measure_diff_path_range_.unit;
		//		else
		//			measure_diff_path_range_.label.Text = data.ToString(measure_diff_path_range_.format) + " " + measure_diff_path_range_.unit;
		//	}
		//}
		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		//public void LabelMeasureDiff_DataValue(float data)
		//{
		//	if (measure_diff_data_value_.label != null)
		//	{
		//		if (measure_diff_data_value_.name != "")
		//			measure_diff_data_value_.label.Text = measure_diff_data_value_.name + ": " + data.ToString(measure_diff_data_value_.format) + " " + measure_diff_data_value_.unit;
		//		else
		//			measure_diff_data_value_.label.Text = data.ToString(measure_diff_data_value_.format) + " " + measure_diff_data_value_.unit;
		//	}
		//}
		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		//public void LabelMeasureDiff_DataRaw(float data)
		//{
		//	if (measure_diff_data_raw_.label != null)
		//	{
		//		if (measure_diff_data_raw_.name != "")
		//			measure_diff_data_raw_.label.Text = measure_diff_data_raw_.name + ": " + data.ToString(measure_diff_data_raw_.format) + " " + measure_diff_data_raw_.unit;
		//		else
		//			measure_diff_data_raw_.label.Text = data.ToString(measure_diff_data_raw_.format) + " " + measure_diff_data_raw_.unit;
		//	}
		//}
		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		//public void LabelMeasureDiff_DataSample(float data)
		//{
		//	if (measure_diff_data_sample_.label != null)
		//	{
		//		if (measure_diff_data_sample_.name != "")
		//			measure_diff_data_sample_.label.Text = measure_diff_data_sample_.name + ": " + data.ToString(measure_diff_data_sample_.format) + " " + measure_diff_data_sample_.unit;
		//		else
		//			measure_diff_data_sample_.label.Text = data.ToString(measure_diff_data_sample_.format) + " " + measure_diff_data_sample_.unit;
		//	}
		//}
		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		//public void LabelMeasureDiff_DataLine(float data)
		//{
		//	if (measure_diff_data_line_.label != null)
		//	{
		//		if (measure_diff_data_line_.name != "")
		//			measure_diff_data_line_.label.Text = measure_diff_data_line_.name + ": " + data.ToString(measure_diff_data_line_.format) + " " + measure_diff_data_line_.unit;
		//		else
		//			measure_diff_data_line_.label.Text = data.ToString(measure_diff_data_line_.format) + " " + measure_diff_data_line_.unit;
		//	}
		//}
		// -----------------------------------------------------------------------------
		/**
 
		*/
		// -----------------------------------------------------------------------------
		public void UpdateCursorsConfig()
		{
			UpdateMeasurePosition();
		}
		// -----------------------------------------------------------------------------
		/**
 
		*/
		// -----------------------------------------------------------------------------
		public void SetInterpolate(bool data)
		{
			INTERP.SetInterpolate(data, id_interpolator_);
			combobox_interpolator_.SelectedIndex = data ? 1 : 0;
			combobox_interpolator_.Text = combobox_interpolator_.SelectedItem.ToString();
		}
		// -----------------------------------------------------------------------------
		/**
	 
		*/
		// -----------------------------------------------------------------------------
		public void SetInterpolatorEnabled(bool data)
		{
			if (INTERP.GetInterpolatorEnabled(id_interpolator_) == data) return;
			INTERP.SetInterpolatorEnabled(data, id_interpolator_);
			if (data)
			{
				INTERP.GetCanvasLimits(ref x_pixel_min_, ref x_pixel_max_, ref y_pixel_min_, ref y_pixel_max_, ref x_canvas_size_, ref y_canvas_size_, id_interpolator_);
				INTERP.GetImageLimits(ref x_data_min_, ref x_data_max_, ref y_data_min_, ref y_data_max_, ref x_image_size_, ref y_image_size_, id_interpolator_);
				//UpdateCursors();
				UpdateAxis();
				circles_.SetOffsetPixel(x_pixel_min_, x_canvas_size_ - x_pixel_max_, y_pixel_min_, y_canvas_size_ - y_pixel_max_);
				curves_.SetOffsetPixel(x_pixel_min_, x_canvas_size_ - x_pixel_max_, y_pixel_min_, y_canvas_size_ - y_pixel_max_);
			}
		}
		// -----------------------------------------------------------------------------
		/**
 
		*/
		// -----------------------------------------------------------------------------
		public void SetImageFilterMean(bool enabled, Int32 kernel_x, Int32 kernel_y)
		{
			INTERP.SetImageFilterMean(enabled, kernel_x, kernel_y, IdInterpolator);
			form_filtering_.UpdateValue();
		}
		// -----------------------------------------------------------------------------
		/**
 
		*/
		// -----------------------------------------------------------------------------
		public void SetImageFilterMedian(bool enabled, Int32 kernel_x, Int32 kernel_y)
		{
			INTERP.SetImageFilterMedian(enabled, kernel_x, kernel_y, IdInterpolator);
			form_filtering_.UpdateValue();
		}
		// -----------------------------------------------------------------------------
		/**
 
		*/
		// -----------------------------------------------------------------------------
		public bool GetImageFilterMean(ref Int32 kernel_x, ref Int32 kernel_y)
		{
			bool result = INTERP.GetImageFilterMedian(IdInterpolator);
			INTERP.GetImageFilterMeanKernel(ref kernel_x, ref kernel_y, IdInterpolator);
			return result;
		}
		// -----------------------------------------------------------------------------
		/**
 
		*/
		// -----------------------------------------------------------------------------
		public bool GetImageFilterMedian(ref Int32 kernel_x, ref Int32 kernel_y)
		{
			bool result = INTERP.GetImageFilterMedian(IdInterpolator);
			INTERP.GetImageFilterMedianKernel(ref kernel_x, ref kernel_y, IdInterpolator);
			return result;
		}
		// -----------------------------------------------------------------------------
		/**
			 
		*/
		// -----------------------------------------------------------------------------
		public void TrackBar_Visible(bool data)
		{
			if (track_bar_y_ != null) track_bar_y_.Visible = data;
			if (track_bar_x_ != null) track_bar_x_.Visible = data;
		}
		// -----------------------------------------------------------------------------
		/**
			 
		*/
		// -----------------------------------------------------------------------------
		public void TrackBar_X_Visible(bool data)
		{
			if (track_bar_x_ != null)
			{
				track_bar_x_.Visible = data;
			}
		}
		// -----------------------------------------------------------------------------
		/**
			 
		*/
		// -----------------------------------------------------------------------------
		public bool TrackBar_X_Focused()
		{
			if (track_bar_x_ != null) return track_bar_x_.Focused;
			return false;
		}
		// -----------------------------------------------------------------------------
		/**
			 
		*/
		// -----------------------------------------------------------------------------
		public bool TrackBar_Y_Focused()
		{
			if (track_bar_y_ != null) return track_bar_y_.Focused;
			return false;
		}
		// -----------------------------------------------------------------------------
		/**
			 
		*/
		// -----------------------------------------------------------------------------
		//public void TrackBar_X_Value(Int32 data)
		//{
		//	if (track_bar_x_ != null && data >= track_bar_x_.Minimum && data <= track_bar_x_.Maximum)
		//	{
  //              if (track_bar_x_.Orientation == Orientation.Vertical) track_bar_x_.Value = track_bar_x_.Maximum - data;
		//		else track_bar_x_.Value = data;
		//	}
		//}
		// -----------------------------------------------------------------------------
		/**
			 
		*/
		// -----------------------------------------------------------------------------
		public void TrackBar_Y_Value(Int32 data)
		{
			if (track_bar_y_ != null && data >= track_bar_y_.Minimum && data <= track_bar_y_.Maximum)
			{
				if (track_bar_y_.Orientation == Orientation.Vertical)
				{
					if (track_bar_y_.RightToLeft == RightToLeft.Yes) track_bar_y_.Value = data;
					else track_bar_y_.Value = track_bar_y_.Maximum - data;
				}
				else track_bar_y_.Value = data;
			}
		}
		// -----------------------------------------------------------------------------
		/**
			 
		*/
		// -----------------------------------------------------------------------------
		public void TrackBar_Y_Visible(bool data)
		{
			if (track_bar_y_ != null)
			{
				track_bar_y_.Visible = data;
			}
		}
		// -----------------------------------------------------------------------------
		/**
			 
		*/
		// -----------------------------------------------------------------------------
		new public Int32 GetType()
		{
			return INTERP.GetType(IdInterpolator);
		}
		// -----------------------------------------------------------------------------
		/**
			 
		*/
		// -----------------------------------------------------------------------------
		public bool GetInterpolate()
		{
			return INTERP.GetInterpolate(id_interpolator_);
		}
		// -----------------------------------------------------------------------------
		/**
			 
		*/
		// -----------------------------------------------------------------------------
		public bool GetImageFilterMeanKernel(ref Int32 kernel_x, ref Int32 kernel_y)
		{
			return INTERP.GetImageFilterMeanKernel(ref kernel_x, ref kernel_y, IdInterpolator) == 1;
		}
		// -----------------------------------------------------------------------------
		/**
			 
		*/
		// -----------------------------------------------------------------------------
		public bool GetImageFilterMedianKernel(ref Int32 kernel_x, ref Int32 kernel_y)
		{
			return INTERP.GetImageFilterMedianKernel(ref kernel_x, ref kernel_y, IdInterpolator) == 1;
		}
		// -----------------------------------------------------------------------------
		/**
			 
		*/
		// -----------------------------------------------------------------------------
		public bool GetAspectRatio()
		{
			return INTERP.GetAspectRatio(IdInterpolator);
		}
		// -----------------------------------------------------------------------------
		/**
			 
		*/
		// -----------------------------------------------------------------------------
		public bool GetHorizontalMirror()
		{
			return INTERP.GetHorizontalMirror(IdInterpolator);
		}
		// -----------------------------------------------------------------------------
		/**
			 
		*/
		// -----------------------------------------------------------------------------
		public bool GetVerticalMirror()
		{
			return INTERP.GetVerticalMirror(IdInterpolator);
		}
		// -----------------------------------------------------------------------------
		/**
			 
		*/
		// -----------------------------------------------------------------------------
		public bool GetOrthogonalDataOrientation()
		{
			return INTERP.GetOrthogonalDataOrientation(IdInterpolator);
		}
		// -----------------------------------------------------------------------------
		/**
			 
		*/
		// -----------------------------------------------------------------------------
		public void SetHorizontalMirror(bool data)
		{
			if (!set_enabled_) return;
			set_enabled_ = false;
			INTERP.SetHorizontalMirror(data, IdInterpolator);
			if (picture_box_.ContextMenu != null)
				picture_box_.ContextMenu.MenuItems[idx_menu_horizontal_mirror_].Checked = INTERP.GetHorizontalMirror(id_interpolator_);
			if (track_bar_x_ != null) track_bar_x_.RightToLeft = data ? RightToLeft.Yes : RightToLeft.No;
			UpdateCursors_X();
			//UpdateAxis();
			UpdatePaint();

			if (image_associated_ != null)
			{
				foreach (CGraph_Image item in image_associated_)
					item.SetHorizontalMirror(data);
			}
			if (image_associated_xx_ != null)
			{
				foreach (CGraph_Image item in image_associated_xx_)
					item.SetHorizontalMirror(data);
			}

			set_enabled_ = true;
		}
		// -----------------------------------------------------------------------------
		/**
			 
		*/
		// -----------------------------------------------------------------------------
		public void SetVerticalMirror(bool data)
		{
			if (!set_enabled_) return;
			set_enabled_ = false;
			INTERP.SetVerticalMirror(data, IdInterpolator);
			if (picture_box_.ContextMenu != null)
				picture_box_.ContextMenu.MenuItems[idx_menu_vertical_mirror_].Checked = INTERP.GetVerticalMirror(id_interpolator_);
			if (track_bar_y_ != null) track_bar_y_.RightToLeft = data ? RightToLeft.Yes : RightToLeft.No;
			UpdateCursors_Y(false, false);
			//UpdateAxis();
			UpdatePaint();

			if (image_associated_ != null)
			{
				foreach (CGraph_Image item in image_associated_)
					item.SetVerticalMirror(data);
			}
			set_enabled_ = true;
		}
		// -----------------------------------------------------------------------------
		/**
			 
		*/
		// -----------------------------------------------------------------------------
		public void SetOrthogonalDataOrientation(bool data)
		{
			List<CGraph_Image> image_associated;

			if (!set_enabled_) return;
			if (INTERP.GetOrthogonalDataOrientation(IdInterpolator) == data) return;

			set_enabled_ = false;
			INTERP.SetOrthogonalDataOrientation(data, IdInterpolator);
			if (picture_box_.ContextMenu != null)
				picture_box_.ContextMenu.MenuItems[idx_menu_orthogonal_orientation_].Checked = INTERP.GetOrthogonalDataOrientation(id_interpolator_);

			OrthogonalCursors();
			UpdatePaint();

			image_associated = new List<CGraph_Image>(image_associated_xx_);
            image_associated_xx_ = image_associated_yy_;
            image_associated_yy_ = image_associated;
			if (measure_cursor_1_ != null)
			{
				measure_cursor_1_.ClearAssociatedCursor_XX();
				measure_cursor_1_.ClearAssociatedCursor_YY();
				measure_cursor_1_.ClearAssociatedCursor_XY();
				measure_cursor_1_.ClearAssociatedCursor_YX();
			}
			if (measure_cursor_2_ != null)
			{
				measure_cursor_2_.ClearAssociatedCursor_XX();
				measure_cursor_2_.ClearAssociatedCursor_YY();
				measure_cursor_2_.ClearAssociatedCursor_XY();
				measure_cursor_2_.ClearAssociatedCursor_YX();
			}
			if (selector_cursor_ != null)
			{
				selector_cursor_.ClearAssociatedCursor_XX();
				selector_cursor_.ClearAssociatedCursor_YY();
				selector_cursor_.ClearAssociatedCursor_XY();
				selector_cursor_.ClearAssociatedCursor_YX();
			}
			foreach (CGraph_Image item in image_associated_xx_)
			{
				if (item != null)
				{
					if (measure_cursor_1_ != null)
					{
						measure_cursor_1_.AddAssociatedCursor_XX(item.MeasureCursor_1);
						measure_cursor_1_.AddAssociatedCursor_XY(item.SelectorCursor);
					}
					if (measure_cursor_2_ != null)
					{
						measure_cursor_2_.AddAssociatedCursor_XX(item.MeasureCursor_2);
						measure_cursor_2_.AddAssociatedCursor_XY(item.SelectorCursor);
					}
					if (selector_cursor_ != null)
					{
						selector_cursor_.AddAssociatedCursor_XX(item.SelectorCursor);
						selector_cursor_.AddAssociatedCursor_XY(item.SelectorCursor);
					}
				}
			}
			foreach (CGraph_Image item in image_associated_yy_)
			{
				if (item != null)
				{
					if (measure_cursor_1_ != null)
					{
						measure_cursor_1_.AddAssociatedCursor_YY(item.MeasureCursor_1);
						measure_cursor_1_.AddAssociatedCursor_YX(item.SelectorCursor);
					}
					if (measure_cursor_2_ != null)
					{
						measure_cursor_2_.AddAssociatedCursor_YY(item.MeasureCursor_2);
						measure_cursor_2_.AddAssociatedCursor_YX(item.SelectorCursor);
					}
					if (selector_cursor_ != null)
					{
						selector_cursor_.AddAssociatedCursor_YY(item.SelectorCursor);
						selector_cursor_.AddAssociatedCursor_YX(item.SelectorCursor);
					}
				}
			}
			orthogonal_data_format_orientation_ = data;
			curves_.SetOrthogonalDataFormatOrientation(orthogonal_data_format_orientation_);
			lines_.SetOrthogonalDataFormatOrientation(orthogonal_data_format_orientation_);
			//circles_.SetOrthogonalDataFormatOrientation(orthogonal_data_format_orientation_);
			set_enabled_ = true;
		}
		// -----------------------------------------------------------------------------
		/**
			 
		*/
		// -----------------------------------------------------------------------------
		public Int32 Zoom_X(Int32 x_data_min, Int32 x_data_max)
		{
			Int32 result;

			if (bitmap_data_ == null) return 0;
			if ((result = INTERP.Zoom_X(x_data_min, x_data_max, IdInterpolator)) < 0) return E.Log(result);
			bitmap_data_ = image_.LockBits(new Rectangle(0, 0, image_.Width, image_.Height), ImageLockMode.ReadWrite, image_.PixelFormat);
			image_.UnlockBits(bitmap_data_);
			base.UpdatePalette();
			INTERP.ResizeCanvas(bitmap_data_.Stride, bitmap_data_.Height, id_interpolator_);
			INTERP.GetCanvasLimits(ref x_pixel_min_, ref x_pixel_max_, ref y_pixel_min_, ref y_pixel_max_, ref x_canvas_size_, ref y_canvas_size_, id_interpolator_);
			INTERP.GetImageLimits(ref x_data_min_, ref x_data_max_, ref y_data_min_, ref y_data_max_, ref x_image_size_, ref y_image_size_, id_interpolator_);
			UpdatePaint();
			//Render_int16(data_, n_signals_, n_samples_);
			//UpdateCursors();
			//UpdateAxis();
			//UpdatePolygons();
			//Paint();
			circles_.SetOffsetPixel(x_pixel_min_, x_canvas_size_ - x_pixel_max_, y_pixel_min_, y_canvas_size_ - y_pixel_max_);
			curves_.SetOffsetPixel(x_pixel_min_, x_canvas_size_ - x_pixel_max_, y_pixel_min_, y_canvas_size_ - y_pixel_max_);
			return 0;
		}
		// -----------------------------------------------------------------------------
		/**
			 
		*/
		// -----------------------------------------------------------------------------
		public Int32 Zoom_Y(Int32 y_data_min, Int32 y_data_max)
		{
			Int32 result;

			if (bitmap_data_ == null) return 0;
			if ((result = INTERP.Zoom_Y(y_data_min, y_data_max, IdInterpolator)) < 0) return result;
			bitmap_data_ = image_.LockBits(new Rectangle(0, 0, image_.Width, image_.Height), ImageLockMode.ReadWrite, image_.PixelFormat);
			image_.UnlockBits(bitmap_data_);
			base.UpdatePalette();
			INTERP.ResizeCanvas(bitmap_data_.Stride, bitmap_data_.Height, id_interpolator_);
			INTERP.GetCanvasLimits(ref x_pixel_min_, ref x_pixel_max_, ref y_pixel_min_, ref y_pixel_max_, ref x_canvas_size_, ref y_canvas_size_, id_interpolator_);
			INTERP.GetImageLimits(ref x_data_min_, ref x_data_max_, ref y_data_min_, ref y_data_max_, ref x_image_size_, ref y_image_size_, id_interpolator_);
			UpdatePaint();

			//Render_int16(data_, n_signals_, n_samples_);
			//UpdateCursors();
			//UpdateAxis();
			//UpdatePolygons();
			//Paint();
			circles_.SetOffsetPixel(x_pixel_min_, x_canvas_size_ - x_pixel_max_, y_pixel_min_, y_canvas_size_ - y_pixel_max_);
			curves_.SetOffsetPixel(x_pixel_min_, x_canvas_size_ - x_pixel_max_, y_pixel_min_, y_canvas_size_ - y_pixel_max_);
			return 0;
		}
		// -----------------------------------------------------------------------------
		/**
			 
		*/
		// -----------------------------------------------------------------------------
		public Int32 Zoom_XY(Int32 x_data_min, Int32 x_data_max, Int32 y_data_min, Int32 y_data_max)
		{
			Int32 result;

			if (bitmap_data_ == null) return 0;
			if ((result = INTERP.Zoom_XY(x_data_min, x_data_max, y_data_min, y_data_max, IdInterpolator)) < 0) return result;
			bitmap_data_ = image_.LockBits(new Rectangle(0, 0, image_.Width, image_.Height), ImageLockMode.ReadWrite, image_.PixelFormat);
			image_.UnlockBits(bitmap_data_);
			base.UpdatePalette();
			INTERP.ResizeCanvas(bitmap_data_.Stride, bitmap_data_.Height, id_interpolator_);
			INTERP.GetCanvasLimits(ref x_pixel_min_, ref x_pixel_max_, ref y_pixel_min_, ref y_pixel_max_, ref x_canvas_size_, ref y_canvas_size_, id_interpolator_);
			INTERP.GetImageLimits(ref x_data_min_, ref x_data_max_, ref y_data_min_, ref y_data_max_, ref x_image_size_, ref y_image_size_, id_interpolator_);
			UpdatePaint();
			//Render_int16(data_, n_signals_, n_samples_);
			//UpdateCursors();
			//UpdateAxis();
			//UpdatePolygons();
			//Paint();
			circles_.SetOffsetPixel(x_pixel_min_, x_canvas_size_ - x_pixel_max_, y_pixel_min_, y_canvas_size_ - y_pixel_max_);
			curves_.SetOffsetPixel(x_pixel_min_, x_canvas_size_ - x_pixel_max_, y_pixel_min_, y_canvas_size_ - y_pixel_max_);
			return 0;
		}
		// -----------------------------------------------------------------------------
		/**
			 
		*/
		// -----------------------------------------------------------------------------
		public void Zoom_MouseWheel(MouseEventArgs e)
		{
			int change_zoom = 0; 
			
			if (bitmap_data_ == null)  return;
			if (e.Delta < 0)
			{
				if (INTERP.ZoomIn(e.X, e.Y, id_interpolator_) == 1) BackCursors();
			}
			else if (INTERP.ZoomOut(e.X, e.Y, id_interpolator_) == 1)
			{
				RestoreCursors();
				return;
			}

            //if (e.Delta < 0)
            //{
            //	if ((change_zoom = INTERP.ZoomIn(e.X, e.Y, id_interpolator_)) == 1) BackCursors();
            //}
            //else if ((change_zoom = INTERP.ZoomOut(e.X, e.Y, id_interpolator_)) == 1) RestoreCursors();

            //if (change_zoom == 1)
            {
                bitmap_data_ = image_.LockBits(new Rectangle(0, 0, image_.Width, image_.Height), ImageLockMode.ReadWrite, image_.PixelFormat);
                image_.UnlockBits(bitmap_data_);
                base.UpdatePalette();
                INTERP.ResizeCanvas(bitmap_data_.Stride, bitmap_data_.Height, id_interpolator_);
                INTERP.GetCanvasLimits(ref x_pixel_min_, ref x_pixel_max_, ref y_pixel_min_, ref y_pixel_max_, ref x_canvas_size_, ref y_canvas_size_, id_interpolator_);
                INTERP.GetImageLimits(ref x_data_min_, ref x_data_max_, ref y_data_min_, ref y_data_max_, ref x_image_size_, ref y_image_size_, id_interpolator_);
                UpdatePaint();
                //Render_int16(data_, n_signals_, n_samples_);
                //UpdateCursors();
                //UpdateAxis();F
                //UpdatePolygons();
                //Paint();
                circles_.SetOffsetPixel(x_pixel_min_, x_canvas_size_ - x_pixel_max_, y_pixel_min_, y_canvas_size_ - y_pixel_max_);
                curves_.SetOffsetPixel(x_pixel_min_, x_canvas_size_ - x_pixel_max_, y_pixel_min_, y_canvas_size_ - y_pixel_max_);
                if (signal_associated_vertical_ != null) signal_associated_vertical_.Zoom(y_data_min_, y_data_max_);
            }
        }
		// -----------------------------------------------------------------------------
		/**
			 
		*/
		// -----------------------------------------------------------------------------
		public Int32 ZoomReset()
		{
			Int32 result;

			if (bitmap_data_ == null)  return 0;
			if ((result = INTERP.ZoomReset(IdInterpolator)) < 0) return result;
			bitmap_data_ = image_.LockBits(new Rectangle(0, 0, image_.Width, image_.Height), ImageLockMode.ReadWrite, image_.PixelFormat);
			image_.UnlockBits(bitmap_data_);
			base.UpdatePalette();
			INTERP.ResizeCanvas(bitmap_data_.Stride, bitmap_data_.Height, id_interpolator_);
			INTERP.GetCanvasLimits(ref x_pixel_min_, ref x_pixel_max_, ref y_pixel_min_, ref y_pixel_max_, ref x_canvas_size_, ref y_canvas_size_, id_interpolator_);
			INTERP.GetImageLimits(ref x_data_min_, ref x_data_max_, ref y_data_min_, ref y_data_max_, ref x_image_size_, ref y_image_size_, id_interpolator_);
			UpdatePaint();
			//Render_int16(data_, n_signals_, n_samples_);
			//UpdateCursors();
			//UpdateAxis();
			//UpdatePolygons();
			//Paint();
			circles_.SetOffsetPixel(x_pixel_min_, x_canvas_size_ - x_pixel_max_, y_pixel_min_, y_canvas_size_ - y_pixel_max_);
			curves_.SetOffsetPixel(x_pixel_min_, x_canvas_size_ - x_pixel_max_, y_pixel_min_, y_canvas_size_ - y_pixel_max_);
            if (signal_associated_vertical_ != null) signal_associated_vertical_.Zoom(y_data_min_, y_data_max_);
            return 0;
		}
		// -----------------------------------------------------------------------------
		/**

		*/
		// -----------------------------------------------------------------------------
		public void HistogramEnabled(bool data)
		{
			histogram_enabled_ = data;
			if (context_menu_ != null && idx_menu_histogram_ < context_menu_.MenuItems.Count)
				context_menu_.MenuItems[idx_menu_histogram_].Visible = histogram_enabled_;
		}
		// -----------------------------------------------------------------------------
		/**

		*/
		// -----------------------------------------------------------------------------
		public void ImageFilterEnabled(bool data)
		{
			image_filter_enabled_ = data;
			if (context_menu_ != null && idx_menu_image_filter_ < context_menu_.MenuItems.Count)
				context_menu_.MenuItems[idx_menu_image_filter_].Visible = image_filter_enabled_;
		}
		// -----------------------------------------------------------------------------
		/**

		*/
		// -----------------------------------------------------------------------------
		public void GetSignalSelected_X(ref Int16[] data)
		{
			Int32 i_line_block, offset, i, j, idx_ascan = GetPositionSelected_X();

			if (data_ == null) return;
			if (idx_ascan < 0) idx_ascan = 0;
			if (line_to_position_ != null && line_to_position_.Length >= n_signals_ && idx_ascan < line_to_position_.Length)
				idx_ascan = line_to_position_[idx_ascan];

			if (data.Length < n_samples_) Array.Resize(ref data, n_samples_);
			if (data_format_rows_)
			{
				if (n_signals_ > n_parallel_lines_block_)
				{
					i_line_block = idx_ascan / n_parallel_lines_block_;
					offset = idx_ascan + i_line_block * n_parallel_lines_block_ * (n_samples_ - 1);
					for (i = 0, j = offset; i < n_samples_ && j<data_.Length; i++)
					{
						j = i * n_parallel_lines_block_ + offset;
						data[i] = data_[j];
					}
				}
				else
				{
					for (i = 0, j = idx_ascan; i < n_samples_ && j < data_.Length; i++, j += n_signals_)
						data[i] = data_[j];
				}
			}
			else
			{
				if (idx_ascan * n_samples_ + n_samples_ < data_.Length + n_samples_)
					Array.Copy(data_, idx_ascan * n_samples_, data, 0, n_samples_);
			}
		}
		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		public void UpdateView(CView view)
		{
			view_ = view;
			UpdateMeasurePosition();
		}
		// -----------------------------------------------------------------------------
		/**
 
        */
		// -----------------------------------------------------------------------------
		public Int32 LineConfig(String name, Color color, Int32 pen_width, CLine.T_Line_Type start_type, CLine.T_Line_Type end_type, Point start_point, Point end_point, bool is_gate)
		{
			return lines_.Config(name, color, pen_width, start_type, end_type, start_point, end_point, is_gate);
		}
		// -----------------------------------------------------------------------------
		/**
 
        */
		// -----------------------------------------------------------------------------
		public void LineVisible(Int32 id, bool data)
		{
			lines_.Visible(id, data);
		}
		// -----------------------------------------------------------------------------
		/**
 
        */
		// -----------------------------------------------------------------------------
		public Int32 CurveConfig(String name, Color color, Int32 pen_width)
		{
			return curves_.Config(name, color, pen_width);
		}
		// -----------------------------------------------------------------------------
		/**
 
        */
		// -----------------------------------------------------------------------------
		public void CurveValue(Int32 id, List<PointF> data)
		{
			curves_.Value(id, data);
		}
		// -----------------------------------------------------------------------------
		/**
 
        */
		// -----------------------------------------------------------------------------
		public void CurveValue(Int32 id, UInt16[] data)
		{
			Int32 i;
			Point point = new Point(0,0);
			List<Point> points = new List<Point>();

			for (i = 0; i < data.Length; i++)
			{
				INTERP.GetPositionToPixel(new Point(i, data[i]), ref point, false, id_interpolator_);
				points.Add(new Point(point.X, point.Y));
			}
			curves_.Pixels(id, points);
		}
		// -----------------------------------------------------------------------------
		/**
 
        */
		// -----------------------------------------------------------------------------
		public void CurvePixels(Int32 id, Point[] data)
		{
			curves_.Pixels(id, data);
		}
		// -----------------------------------------------------------------------------
		/**

		*/
		// -----------------------------------------------------------------------------
		public void CurveVisible(String name, bool data)
		{
			curves_.Visible(name, data);
		}
		// -----------------------------------------------------------------------------
		/**
 
        */
		// -----------------------------------------------------------------------------
		public void CurveVisible(Int32 id, bool data)
		{
			curves_.Visible(id, data);
		}
		// -----------------------------------------------------------------------------
		/**
 
        */
		// -----------------------------------------------------------------------------
		public Int32 CircleConfig(String name, String group, Color color, Int32 pen_width, CCircle.T_Circle_Type type, Int32 radius)
		{
			Int32 id_circle, result = 0;

			if ((id_circle = circles_.Config(name, group, color, pen_width, type, radius)) < 0) return E.Log(id_circle);
			if (OrthogonalDataFormatOrientation)
			{
				if ((result = circles_.RangeData_X(Y_DataMin, Y_DataMax)) < 0) return E.Log(result);
				if ((result = circles_.RangeData_Y(X_DataMin, X_DataMax)) < 0) return E.Log(result);
			}
			else
			{
				if ((result = circles_.RangeData_Y(Y_DataMin, Y_DataMax)) < 0) return E.Log(result);
				if ((result = circles_.RangeData_X(X_DataMin, X_DataMax)) < 0) return E.Log(result);
			}
			return id_circle;
		}
		// -----------------------------------------------------------------------------
		/**
 
        */
		// -----------------------------------------------------------------------------
		public Int32 CircleRangeValue_Y(float min, float max)
		{
			return circles_.RangeValue_Y(min, max);
		}
		// -----------------------------------------------------------------------------
		/**
 
        */
		// -----------------------------------------------------------------------------
		public Int32 CircleRangeValue_X(float min, float max)
		{
			return circles_.RangeValue_X(min, max);
		}
		// -----------------------------------------------------------------------------
		/**
 
        */
		// -----------------------------------------------------------------------------
		public Int32 CircleRangeData_Y(float min, float max)
		{
			return circles_.RangeData_Y(min, max);
		}
		// -----------------------------------------------------------------------------
		/**
 
        */
		// -----------------------------------------------------------------------------
		public Int32 CircleRangeData_X(float min, float max)
		{
			return circles_.RangeData_X(min, max);
		}
		// -----------------------------------------------------------------------------
		/**
 
        */
		// -----------------------------------------------------------------------------
		public void CircleVisible(Int32 id, bool data)
		{
			circles_.Visible(id, data);
		}
		// -----------------------------------------------------------------------------
		/**
 
        */
		// -----------------------------------------------------------------------------
		public Int32 CircleValue(Int32 id, Int16 x, Int16 y)
		{
			Point point = new Point(0, 0);

			INTERP.GetPositionToPixel(new Point(x, y), ref point, false, id_interpolator_);
			circles_.Pixels(id, point);
			return 0;
			//return circles_.Value(id, x, y);
		}
		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		public void ClearCircles()
		{
			if (circles_ == null) return;
			circles_.Clear();
		}
		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		public void ClearCurves()
		{
			if (curves_ == null) return;
			curves_.Clear();
		}
		// -----------------------------------------------------------------------------
		/**
 
        */
		// -----------------------------------------------------------------------------
		//public void GetPixels(UInt16[] data, ref Point[] pixel)
		//{
		//	//Int32 i;

		//	if (data == null) return;
		//	//for (i = 0; i < data.Length && i < pixel.Length; i++)
		//	//{
		//		INTERP.GetPositionYToPixel(data, ref pixel, false, id_interpolator_);
		//	//}
		//}
		// -----------------------------------------------------------------------------
		/**
 
        */
		// -----------------------------------------------------------------------------
		public void GetPixels(UInt16[] data, ref Point[] pixel)
		{
			Int32 i;

			if (data == null || pixel == null) return;
			//INTERP.GetPositionYToPixel(data, ref pixel, false, id_interpolator_);
			for (i = 0; i < data.Length && i < pixel.Length; i++)
			{
				if (data[i] == 0xFFFF) pixel[i].X = pixel[i].Y = 0;
				else INTERP.GetPositionToPixel(new Point(i, data[i]), ref pixel[i], false, id_interpolator_);
			}
		}

		#endregion Public Methods

		#region Private Methods

		// -----------------------------------------------------------------------------
		/**

		*/
		// -----------------------------------------------------------------------------
		private void PaintPolygons()
		{
			Graphics graph;

			if (!PolygonPaint) return;
			if (polygon_enabled_ || polygons_.Count > 0)
			{
				graph = Graphics.FromImage(image_polygon_);
				graph.SmoothingMode = SmoothingMode.AntiAlias;
				graph.Clear(Color.Transparent);

				// Draw the old polygons.
				foreach (CPolygon item in polygons_) item.Paint(graph, image_polygon_);

				// Draw the new polygon.
				if (new_polygon_ != null) new_polygon_.PaintLines(graph, new_point_.pixel.X, new_point_.pixel.Y);
			}
		}
		// -----------------------------------------------------------------------------
		/**

		*/
		// -----------------------------------------------------------------------------
		private Point PixelToPosition(Point pixel)
		{
			Point result = new Point(-1, -1);

			INTERP.GetPixelToPosition(pixel, ref result, id_interpolator_);
			return result;
		}
		// -----------------------------------------------------------------------------
		/**

		*/
		// -----------------------------------------------------------------------------
		private CCursor.T_PositionToValue PositionToValue(Point position)
		{
			Int32 sample_index = 0;
			float value_x = 0, value_y = 0, value_path = 0, range_value = 0, range_data = 0;
			CCursor.T_PositionToValue result = new CCursor.T_PositionToValue { error = true, value_x = 0, value_y = 0, value_path = 0 };

			if (INTERP.GetPositionToValue(position, ref value_x, ref value_y, ref value_path, ref sample_index, id_interpolator_) == 0)
			{
				result.error = false;
				result.value_x = value_x;
				result.value_y = value_y;
				result.value_path = value_path;
				result.sample_index = sample_index;
				if (data_ != null && sample_index < data_.Length)
				{
					result.data_raw = data_[sample_index];
					range_value = max_amplitude_fsh_ - min_amplitude_fsh_;
					range_data = RangeMaxSignalPalette - RangeMinSignalPalette;
					if (range_data > 0) result.data_value = (result.data_raw - RangeMinSignalPalette) / range_data * range_value + min_amplitude_fsh_;
				}
			}
			return result;
		}
		// -----------------------------------------------------------------------------
		/**

		*/
		// -----------------------------------------------------------------------------
		private CDataPolygon PixelToDataIndex(Point pixel)
		{
			Point position = new Point(0,0);
			Int32 sample_index;
			CDataPolygon result = new CDataPolygon();
			float range_value = max_amplitude_fsh_ - min_amplitude_fsh_;
			float range_data = RangeMaxSignalPalette - RangeMinSignalPalette;

			if (range_data == 0) range_data = 1;
			if (range_value == 0) range_value = 1;
			if ((sample_index = INTERP.GetPixelToDataIndex(pixel, ref position, id_interpolator_)) >= 0)
			{
				result.Pixel = pixel;
				result.Position = position;
				result.SampleIndex = sample_index;

				if (data_ != null && sample_index < data_.Length)
				{
					result.DataRaw = data_[sample_index];
					result.DataValue = (result.DataRaw - RangeMinSignalPalette) / range_data * range_value + min_amplitude_fsh_;
				}
				result.Error = false;

				if ((sample_index = INTERP.GetPositionToDataIndex(new Point(position.X - 1, position.Y), id_interpolator_)) >= 0)
				{
					result.IsAdjacent(-1, 0, true);
					result.DataRaw_Adjacent(-1, 0, data_[sample_index]); 
					result.DataValue_Adjacent(-1, 0, (data_[sample_index] - RangeMinSignalPalette) / range_data * range_value + min_amplitude_fsh_);
				}
				if ((sample_index = INTERP.GetPositionToDataIndex(new Point(position.X - 1, position.Y + 1), id_interpolator_)) >= 0)
				{
					result.IsAdjacent(-1, 1, true);
					result.DataRaw_Adjacent(-1, 1, data_[sample_index]);
					result.DataValue_Adjacent(-1, 1, (data_[sample_index] - RangeMinSignalPalette) / range_data * range_value + min_amplitude_fsh_);
				}
				if ((sample_index = INTERP.GetPositionToDataIndex(new Point(position.X, position.Y + 1), id_interpolator_)) >= 0)
				{
					result.IsAdjacent(0 , 1, true);
					result.DataRaw_Adjacent(0, 1, data_[sample_index]);
					result.DataValue_Adjacent(0, 1, (data_[sample_index] - RangeMinSignalPalette) / range_data * range_value + min_amplitude_fsh_);
				}
				if ((sample_index = INTERP.GetPositionToDataIndex(new Point(position.X + 1, position.Y + 1), id_interpolator_)) >= 0)
				{
					result.IsAdjacent(1, 1, true);
					result.DataRaw_Adjacent(1, 1, data_[sample_index]);
					result.DataValue_Adjacent(1, 1, (data_[sample_index] - RangeMinSignalPalette) / range_data * range_value + min_amplitude_fsh_);
				}
				if ((sample_index = INTERP.GetPositionToDataIndex(new Point(position.X + 1, position.Y), id_interpolator_)) >= 0)
				{
					result.IsAdjacent(1, 0, true);
					result.DataRaw_Adjacent(1, 0, data_[sample_index]);
					result.DataValue_Adjacent(1, 0, (data_[sample_index] - RangeMinSignalPalette) / range_data * range_value + min_amplitude_fsh_);
				}
				if ((sample_index = INTERP.GetPositionToDataIndex(new Point(position.X + 1, position.Y - 1), id_interpolator_)) >= 0)
				{
					result.IsAdjacent(1, -1, true);
					result.DataRaw_Adjacent(1, -1, data_[sample_index]);
					result.DataValue_Adjacent(1, -1, (data_[sample_index] - RangeMinSignalPalette) / range_data * range_value + min_amplitude_fsh_);
				}
				if ((sample_index = INTERP.GetPositionToDataIndex(new Point(position.X, position.Y - 1), id_interpolator_)) >= 0)
				{
					result.IsAdjacent(0, -1, true);
					result.DataRaw_Adjacent(0, -1, data_[sample_index]);
					result.DataValue_Adjacent(0, -1, (data_[sample_index] - RangeMinSignalPalette) / range_data * range_value + min_amplitude_fsh_);
				}
				if ((sample_index = INTERP.GetPositionToDataIndex(new Point(position.X - 1, position.Y - 1), id_interpolator_)) >= 0)
				{
					result.IsAdjacent(-1, -1, true);
					result.DataRaw_Adjacent(-1, -1, data_[sample_index]);
					result.DataValue_Adjacent(-1, -1, (data_[sample_index] - RangeMinSignalPalette) / range_data * range_value + min_amplitude_fsh_);
				}
				return result;
			}
			return result;
		}
		// -----------------------------------------------------------------------------
		/**

		*/
		// -----------------------------------------------------------------------------
		private CDataPolygon PositionToDataIndex(Point position)
		{
			Point pixel = new Point(-1,-1);
			Int32 sample_index;
			CDataPolygon result = new CDataPolygon();
			float range_value = max_amplitude_fsh_ - min_amplitude_fsh_;
			float range_data = RangeMaxSignalPalette - RangeMinSignalPalette;

			if (range_data == 0) range_data = 1;
			if (range_value == 0) range_value = 1;
			if (INTERP.GetPositionToPixel(position, ref pixel, false, id_interpolator_) >= 0)
			{
				result.Pixel = pixel;
				result.Position = position;
				sample_index = result.SampleIndex = INTERP.GetPositionToDataIndex(position, id_interpolator_);

				if (data_ != null && sample_index < data_.Length)
				{
					result.DataRaw = data_[sample_index];
					result.DataValue = (result.DataRaw - RangeMinSignalPalette) / range_data * range_value + min_amplitude_fsh_;
				}
				result.Error = false;

				if ((sample_index = INTERP.GetPositionToDataIndex(new Point(position.X - 1, position.Y), id_interpolator_)) >= 0)
				{
					result.IsAdjacent(-1, 0, true);
					result.DataRaw_Adjacent(-1, 0, data_[sample_index]);
					result.DataValue_Adjacent(-1, 0, (data_[sample_index] - RangeMinSignalPalette) / range_data * range_value + min_amplitude_fsh_);
				}
				if ((sample_index = INTERP.GetPositionToDataIndex(new Point(position.X - 1, position.Y + 1), id_interpolator_)) >= 0)
				{
					result.IsAdjacent(-1, 1, true);
					result.DataRaw_Adjacent(-1, 1, data_[sample_index]);
					result.DataValue_Adjacent(-1, 1, (data_[sample_index] - RangeMinSignalPalette) / range_data * range_value + min_amplitude_fsh_);
				}
				if ((sample_index = INTERP.GetPositionToDataIndex(new Point(position.X, position.Y + 1), id_interpolator_)) >= 0)
				{
					result.IsAdjacent(0, 1, true);
					result.DataRaw_Adjacent(0, 1, data_[sample_index]);
					result.DataValue_Adjacent(0, 1, (data_[sample_index] - RangeMinSignalPalette) / range_data * range_value + min_amplitude_fsh_);
				}
				if ((sample_index = INTERP.GetPositionToDataIndex(new Point(position.X + 1, position.Y + 1), id_interpolator_)) >= 0)
				{
					result.IsAdjacent(1, 1, true);
					result.DataRaw_Adjacent(1, 1, data_[sample_index]);
					result.DataValue_Adjacent(1, 1, (data_[sample_index] - RangeMinSignalPalette) / range_data * range_value + min_amplitude_fsh_);
				}
				if ((sample_index = INTERP.GetPositionToDataIndex(new Point(position.X + 1, position.Y), id_interpolator_)) >= 0)
				{
					result.IsAdjacent(1, 0, true);
					result.DataRaw_Adjacent(1, 0, data_[sample_index]);
					result.DataValue_Adjacent(1, 0, (data_[sample_index] - RangeMinSignalPalette) / range_data * range_value + min_amplitude_fsh_);
				}
				if ((sample_index = INTERP.GetPositionToDataIndex(new Point(position.X + 1, position.Y - 1), id_interpolator_)) >= 0)
				{
					result.IsAdjacent(1, -1, true);
					result.DataRaw_Adjacent(1, -1, data_[sample_index]);
					result.DataValue_Adjacent(1, -1, (data_[sample_index] - RangeMinSignalPalette) / range_data * range_value + min_amplitude_fsh_);
				}
				if ((sample_index = INTERP.GetPositionToDataIndex(new Point(position.X, position.Y - 1), id_interpolator_)) >= 0)
				{
					result.IsAdjacent(0, -1, true);
					result.DataRaw_Adjacent(0, -1, data_[sample_index]);
					result.DataValue_Adjacent(0, -1, (data_[sample_index] - RangeMinSignalPalette) / range_data * range_value + min_amplitude_fsh_);
				}
				if ((sample_index = INTERP.GetPositionToDataIndex(new Point(position.X - 1, position.Y - 1), id_interpolator_)) >= 0)
				{
					result.IsAdjacent(-1, -1, true);
					result.DataRaw_Adjacent(-1, -1, data_[sample_index]);
					result.DataValue_Adjacent(-1, -1, (data_[sample_index] - RangeMinSignalPalette) / range_data * range_value + min_amplitude_fsh_);
				}
				return result;
			}
			return result;
		}
		// -----------------------------------------------------------------------------
		/**

		*/
		// -----------------------------------------------------------------------------
		private Point PositionToPixel(Point position, bool position_zoom)
		{
			Point result = new Point(-1, -1);

			INTERP.GetPositionToPixel(position, ref result, position_zoom, id_interpolator_);
			return result;
		}
		// -----------------------------------------------------------------------------
		/**

		*/
		// -----------------------------------------------------------------------------
		private Point PixelMin()
		{		
			return new Point(x_pixel_min_, y_pixel_min_);
		}
		// -----------------------------------------------------------------------------
		/**

		*/
		// -----------------------------------------------------------------------------
		private Point PixelMax()
		{
			return new Point(x_pixel_max_, y_pixel_max_);
		}
		// -----------------------------------------------------------------------------
		/**

		*/
		// -----------------------------------------------------------------------------
		private Point[] XYLinePositionToPixel(Int32 position)
		{
			Point[] result = new Point[1];

			if (INTERP.GetXYLinePositionToPixel(position, ref result, id_interpolator_) <= 0)
				return null;
			return result;
		}
		// -----------------------------------------------------------------------------
		/**

		*/
		// -----------------------------------------------------------------------------
		private Point[] YXLinePositionToPixel(Int32 position)
		{
			Point[] result = new Point[1];

			if (INTERP.GetYXLinePositionToPixel(position, ref result, id_interpolator_) <= 0)
				return null;
			return result;
		}
		// -----------------------------------------------------------------------------
		/**
 
		*/
		// -----------------------------------------------------------------------------
		private void CreateMeasures()
		{
			UpdateLimitsAxis();
			UpdateCursorMeasureMenu();
			UpdateMeasurePosition();
		}
		// -----------------------------------------------------------------------------
		/**
 
		*/
		// -----------------------------------------------------------------------------
		private void UpdateMeasurePosition()
		{
			Int32 panel_height;

			if (measure_cursor_1_ != null)
			{
				measure_cursor_1_.Measure_X.SetRange(x_axis_min_, x_axis_max_);
				measure_cursor_1_.Measure_Y.SetRange(y_axis_min_, y_axis_max_);
				measure_cursor_1_.Measure_PathRange.SetRange(x_axis_min_, x_axis_max_);
				measure_cursor_1_.Measure_DataSample.SetRange(y_data_min_, y_data_max_);
				measure_cursor_1_.Measure_DataLine.SetRange(x_data_min_, x_data_max_);
				measure_cursor_1_.Measure_DataRaw.SetRange(RangeMinSignalPalette, RangeMaxSignalPalette);
				measure_cursor_1_.Measure_DataValue.SetRange(data_value_min_, data_value_max_);
				measure_cursor_1_.UpdatePanelMeasure(panel_measures_cursor_1_);
			}

			if (measure_cursor_2_ != null)
			{
				measure_cursor_2_.Measure_X.SetRange(x_axis_min_, x_axis_max_);
				measure_cursor_2_.Measure_Y.SetRange(y_axis_min_, y_axis_max_);
				measure_cursor_2_.Measure_PathRange.SetRange(x_axis_min_, x_axis_max_);
				measure_cursor_2_.Measure_DataSample.SetRange(y_data_min_, y_data_max_);
				measure_cursor_2_.Measure_DataLine.SetRange(x_data_min_, x_data_max_);
				measure_cursor_2_.Measure_DataRaw.SetRange(RangeMinSignalPalette, RangeMaxSignalPalette);
				measure_cursor_2_.Measure_DataValue.SetRange(data_value_min_, data_value_max_);
				measure_cursor_2_.UpdatePanelMeasure(panel_measures_cursor_2_);
			}

			if (measure_cursor_diff_ != null)
			{				
 				measure_cursor_diff_.Measure_X.SetRange(x_axis_min_, x_axis_max_);
				measure_cursor_diff_.Measure_Y.SetRange(y_axis_min_, y_axis_max_);
				measure_cursor_diff_.Measure_PathRange.SetRange(x_axis_min_, x_axis_max_);
				measure_cursor_diff_.Measure_DataSample.SetRange(y_data_min_, y_data_max_);
				measure_cursor_diff_.Measure_DataLine.SetRange(x_data_min_, x_data_max_);
				measure_cursor_diff_.Measure_DataRaw.SetRange(RangeMinSignalPalette, RangeMaxSignalPalette);
				measure_cursor_diff_.Measure_DataValue.SetRange(data_value_min_, data_value_max_);
				measure_cursor_diff_.Measure_Distance.SetRange(0, (float)Math.Sqrt(Math.Pow(measure_cursor_diff_.Measure_X.ValueSizeMax, 2) + Math.Pow(measure_cursor_diff_.Measure_Y.ValueSizeMax, 2)));
				measure_cursor_diff_.UpdatePanelMeasure(panel_measures_diff_cursors_);
			}

			panel_height = 0;
			if (panel_measures_cursor_1_ != null)
				panel_height = panel_measures_cursor_1_.Height > panel_height ? panel_measures_cursor_1_.Height : panel_height;
			if (panel_measures_cursor_2_ != null)
				panel_height = panel_measures_cursor_2_.Height > panel_height ? panel_measures_cursor_2_.Height : panel_height;
			if (panel_measures_diff_cursors_ != null)
				panel_height = panel_measures_diff_cursors_.Height > panel_height ? panel_measures_diff_cursors_.Height : panel_height;

			UpdatePanelMeasurePosition();

			if (panel_height > 0)
			{
				panel_measures_.Height = panel_height + 2;
				panel_measures_.Visible = true;
			}
			else panel_measures_.Visible = false;
		}
		// -----------------------------------------------------------------------------
		/**
 
		*/
		// -----------------------------------------------------------------------------
		private void UpdatePanelMeasurePosition()
		{
		Int32 offset = 0;

			if (track_bar_y_ != null) offset = track_bar_y_.Visible ? track_bar_y_.Width : 0;
			panel_measures_cursor_1_.Left = panel_axis_y_.Width + offset;
			panel_measures_cursor_2_.Left = panel_measures_cursor_1_.Right + 2;
			panel_measures_diff_cursors_.Left = panel_measures_cursor_2_.Right + 2;
		}
		// -----------------------------------------------------------------------------
		/**
	 
		*/
		// -----------------------------------------------------------------------------
		[MethodImplAttribute(MethodImplOptions.AggressiveInlining)]
        private void PictureBox_Paint(object sender, PaintEventArgs e)
        {
			if (image_canvas_ != null)
			{
                //((PictureBox)sender).Paint -= PictureBox_Paint;
                if (image_moving_)
				{
					INTERP.GetImageLimits(ref x_data_min_, ref x_data_max_, ref y_data_min_, ref y_data_max_, ref x_image_size_, ref y_image_size_, id_interpolator_);
					UpdateAxis();
					UpdateCursors();
					UpdatePolygons();

					if (signal_associated_vertical_ != null) signal_associated_vertical_.PaintRange(y_data_min_, y_data_max_);
					image_moving_ = false;
				}

                //if (((PictureBox)sender).Bounds.Width != e.ClipRectangle.Width || ((PictureBox)sender).Bounds.Height != e.ClipRectangle.Height)
                //if (!invalidate_ && (image_canvas_.Width != e.ClipRectangle.Width || image_canvas_.Height != e.ClipRectangle.Height))
                //{
                //	//Render_int16(data_, n_signals_, n_samples_);
                //	//Paint();
                //	picture_box_.Invalidate();
                //	//picture_box_.Refresh();

                //}

                //invalidate_ = false;

                if (interpolator_enabled_)
					e.Graphics.InterpolationMode = System.Drawing.Drawing2D.InterpolationMode.NearestNeighbor;
				else
				{
					switch (InterpolatorType)
					{
						case Constants.INTERPOLATOR_Low: e.Graphics.InterpolationMode = System.Drawing.Drawing2D.InterpolationMode.Low; break;
						case Constants.INTERPOLATOR_High: e.Graphics.InterpolationMode = System.Drawing.Drawing2D.InterpolationMode.High; break;
						case Constants.INTERPOLATOR_Bilinear: e.Graphics.InterpolationMode = System.Drawing.Drawing2D.InterpolationMode.Bilinear; break;
						case Constants.INTERPOLATOR_Bicubic: e.Graphics.InterpolationMode = System.Drawing.Drawing2D.InterpolationMode.Bicubic; break;
						case Constants.INTERPOLATOR_HighQualityBilinear: e.Graphics.InterpolationMode = System.Drawing.Drawing2D.InterpolationMode.HighQualityBilinear; break;
						case Constants.INTERPOLATOR_HighQualityBicubic: e.Graphics.InterpolationMode = System.Drawing.Drawing2D.InterpolationMode.HighQualityBicubic; break;
						default: e.Graphics.InterpolationMode = System.Drawing.Drawing2D.InterpolationMode.NearestNeighbor; break;
					}
				}
				e.Graphics.DrawImage(image_canvas_, e.ClipRectangle);

                //invalidateRegion.Union(e.ClipRectangle);
                //e.Graphics.SetClip(invalidateRegion, CombineMode.Union);
                //e.Graphics.Clear(SystemColors.AppWorkspace);
                //e.Graphics.TranslateTransform(AutoScrollPosition.X + CanvasBounds.X, AutoScrollPosition.Y + CanvasBounds.Y);
                //DrawCanvas(e.Graphics, _ratio);
                //e.Graphics.ResetTransform();
                //e.Graphics.ResetClip();
                //invalidateRegion.MakeEmpty();

                lines_.Paint(sender, e);
				circles_.Paint(sender, e);
				curves_.Paint(sender, e);
                //((PictureBox)sender).Paint += new PaintEventHandler(PictureBox_Paint);
                if (paint_function_ != null) paint_function_(image_canvas_);
            }
        }
		// -----------------------------------------------------------------------------
		/**

		*/
		// -----------------------------------------------------------------------------
		[MethodImplAttribute(MethodImplOptions.AggressiveInlining)]
		private void PictureBox_SizeChanged(object sender, EventArgs e)
		{
			picture_box_.SizeChanged -= PictureBox_SizeChanged;
			CanvasSizeChanged();
			picture_box_.SizeChanged += new EventHandler(PictureBox_SizeChanged);
		}
		// -----------------------------------------------------------------------------
		/**

		*/
		// -----------------------------------------------------------------------------
		[MethodImplAttribute(MethodImplOptions.AggressiveInlining)]
		private void PictureBox_MouseMove(object sender, MouseEventArgs e)
		{
			T_PolygonPoint polygon_point;

			picture_box_.MouseMove -= PictureBox_MouseMove;
			if (measure_cursor_1_ != null && measure_cursor_1_.OnMouseMove(e.X, e.Y)) picture_box_.Cursor = Cursors.Hand;
			else if (measure_cursor_2_ != null && measure_cursor_2_.OnMouseMove(e.X, e.Y)) picture_box_.Cursor = Cursors.Hand;
			else if (selector_cursor_ != null && selector_cursor_.OnMouseMove(e.X, e.Y)) picture_box_.Cursor = Cursors.Hand;
			else if (image_move_)
			{
				if (image_move_position_.X != e.X && image_move_position_.Y != e.Y)
				{
					image_moving_ = true;
					image_move_position_.X = e.X;
					image_move_position_.Y = e.Y;
					INTERP.MoveImage(e.X, e.Y, id_interpolator_);
					Render_int16(data_, n_signals_, n_samples_);
					Paint();
				}
			}
			else if (polygon_enabled_)
			{
				polygon_point.point = PixelToPosition(e.Location);
				if (polygon_point.point.X >= 0) new_point_.point.X = polygon_point.point.X;
				if (polygon_point.point.Y >= 0) new_point_.point.Y = polygon_point.point.Y;
				new_point_.pixel = PositionToPixel(new_point_.point, true);
				PaintPolygons();
				Render_int16(data_, n_signals_, n_samples_);
				Paint();
			}
			else picture_box_.Cursor = Cursors.Default;
			picture_box_.MouseMove += new MouseEventHandler(PictureBox_MouseMove);
		}
		// -----------------------------------------------------------------------------
		/**

		*/
		// -----------------------------------------------------------------------------
		[MethodImplAttribute(MethodImplOptions.AggressiveInlining)]
		private void PictureBox_MouseDown(object sender, MouseEventArgs e)
		{
			picture_box_.MouseDown -= PictureBox_MouseDown;
			switch (e.Button)
			{
				case MouseButtons.Left:
					if (measure_cursor_1_ != null && measure_cursor_1_.OnMouseDown(e.X, e.Y)) picture_box_.Cursor = Cursors.Hand;
					else if (measure_cursor_2_ != null && measure_cursor_2_.OnMouseDown(e.X, e.Y)) picture_box_.Cursor = Cursors.Hand;
					else if (selector_cursor_ != null && selector_cursor_.OnMouseDown(e.X, e.Y)) picture_box_.Cursor = Cursors.Hand;
					else if (!polygon_enabled_ && INTERP.AllowMove(id_interpolator_))
					{
						picture_box_.Cursor = Cursors.NoMove2D;
						INTERP.StartMoveImage(e.X, e.Y, id_interpolator_);
						image_move_ = true;
					}
					else picture_box_.Cursor = Cursors.Default;
					break;

				case MouseButtons.Right:
					break;
			}

			picture_box_.MouseDown += new MouseEventHandler(PictureBox_MouseDown);
		}
		// -----------------------------------------------------------------------------
		/**

		*/
		// -----------------------------------------------------------------------------
		[MethodImplAttribute(MethodImplOptions.AggressiveInlining)]
		private void PictureBox_MouseClick(object sender, MouseEventArgs e)
		{
		T_PolygonPoint polygon_point;

			picture_box_.MouseClick -= PictureBox_MouseClick;
			switch (e.Button)
			{
				case MouseButtons.Left:
					if (polygon_enabled_)
					{
						picture_box_.Cursor = Cursors.Default;

						// See if we are already drawing a polygon.
						polygon_point.point = PixelToPosition(e.Location);
						if (polygon_point.point.X >= 0) new_point_.point.X = polygon_point.point.X;
						if (polygon_point.point.Y >= 0) new_point_.point.Y = polygon_point.point.Y;
						new_point_.pixel = PositionToPixel(new_point_.point, true);

						polygon_point.point = PixelToPosition(e.Location);
						polygon_point.pixel = PositionToPixel(polygon_point.point, true);

						if (new_polygon_ != null)
						{
							new_polygon_.Add(new_point_.pixel);
						}
						else
						{
							// Start a new polygon.
							polygons_.Clear(); // Sólo se puede hacer un polígono
							new_polygon_ = new CPolygon(PixelToDataIndex, PositionToDataIndex, PositionToPixel, PixelMin, PixelMax, stop_, start_);
							new_polygon_.Add(new_point_.pixel);
						}
						//polygon_creating_ = true;
						picture_box_.ContextMenu = null;
					}
					else picture_box_.Cursor = Cursors.Default;
					break;

				case MouseButtons.Right:
					if (polygon_enabled_)
					{
						if (new_polygon_ != null && new_polygon_.PointsNumber() > 2)
						{
							new_polygon_.Threshold = polygon_threshold_;
							//new_polygon_.UpdatePixelsPolygon();
							new_polygon_.UpdatePolygon();
							polygons_.Add(new_polygon_);
							if (form_histogram_ != null) form_histogram_.UpdateHistogram(new_polygon_);
							//if (threshold_measure_ != null) threshold_measure_.Update(this, new_polygon_);
						}
						//new_polygon_ = null;
						//polygon_creating_ = false;
						PaintPolygons();
						polygon_enabled_ = false;
						new_point_.pixel = new Point(-1, -1);
						if (form_histogram_ != null)
						{
							PolygonPaint = true;
							form_histogram_.Show();
						}
					}
					picture_box_.ContextMenu = context_menu_;
					break;
			}

			picture_box_.MouseClick += new MouseEventHandler(PictureBox_MouseClick);
		}
		// -----------------------------------------------------------------------------
		/**

		*/
		// -----------------------------------------------------------------------------
		[MethodImplAttribute(MethodImplOptions.AggressiveInlining)]
		private void PictureBox_MouseUp(object sender, MouseEventArgs e)
		{
			picture_box_.MouseUp -= PictureBox_MouseUp;
			if (measure_cursor_1_ != null) measure_cursor_1_.OnMouseUp();
			if (measure_cursor_2_ != null) measure_cursor_2_.OnMouseUp();
			if (selector_cursor_ != null) selector_cursor_.OnMouseUp();
			picture_box_.Cursor = Cursors.Default;
			image_move_ = false;
			picture_box_.MouseUp += new MouseEventHandler(PictureBox_MouseUp);
		}
		// -----------------------------------------------------------------------------
		/**

		*/
		// -----------------------------------------------------------------------------
		[MethodImplAttribute(MethodImplOptions.AggressiveInlining)]
		private void PictureBox_MouseWheel(object sender, MouseEventArgs e)
		{
			picture_box_.MouseWheel -= PictureBox_MouseWheel;
			Zoom_MouseWheel(e);
			if (signal_associated_vertical_ != null || signal_associated_horizontal_ != null)
			{
				//GetSignalSelected_X(ref selected_signal_);
				//if (signal_associated_vertical_ != null)
				//{
				//	signal_associated_vertical_.PaintRange(y_data_min_, y_data_max_);
				//	signal_associated_vertical_.Render_int16(selected_signal_);
				//}
				//if (signal_associated_horizontal_ != null)
				//{
				//	signal_associated_horizontal_.PaintRange(y_data_min_, y_data_max_);
				//	signal_associated_horizontal_.Render_int16(selected_signal_);
				//}
			}
			picture_box_.MouseWheel += new MouseEventHandler(PictureBox_MouseWheel); 
		}
		// -----------------------------------------------------------------------------
		/**

		*/
		// -----------------------------------------------------------------------------
		private void comboBox_interpolator_SelectedIndexChanged(object sender, EventArgs e)
		{
		ComboBox combobox = (ComboBox)sender;

			switch (combobox.SelectedIndex)
			{
				case 0:
					interpolator_enabled_ = true;
					InterpolatorType = Constants.INTERPOLATOR_NearestNeighbor;
					CanvasSizeChanged();
					INTERP.SetInterpolate(false, id_interpolator_);
					break;
				case 1:
					interpolator_enabled_ = true;
					InterpolatorType = Constants.INTERPOLATOR_Bilinear;
					CanvasSizeChanged();
					INTERP.SetInterpolate(true, id_interpolator_);
					break;
				case 2:
					interpolator_enabled_ = false;
					InterpolatorType = Constants.INTERPOLATOR_Low;
					break;
				case 3:
					interpolator_enabled_ = false;
					InterpolatorType = Constants.INTERPOLATOR_High;
					break;
				case 4:
					interpolator_enabled_ = false;
					InterpolatorType = Constants.INTERPOLATOR_Bilinear;
					break;
				case 5:
					interpolator_enabled_ = false;
					InterpolatorType = Constants.INTERPOLATOR_Bicubic;
					break;
				case 6:
					interpolator_enabled_ = false;
					InterpolatorType = Constants.INTERPOLATOR_NearestNeighbor;
					break;
				case 7:
					interpolator_enabled_ = false;
					InterpolatorType = Constants.INTERPOLATOR_HighQualityBilinear;
					break;
				case 8:
					interpolator_enabled_ = false;
					InterpolatorType = Constants.INTERPOLATOR_HighQualityBicubic;
					break;
			}
			UpdatePalette(this, EventArgs.Empty);
		}
		// -----------------------------------------------------------------------------
		/**

		*/
		// -----------------------------------------------------------------------------
		private void UpdateCursors(bool reset_position=false, bool update_selector_cursor = true)
		{
		bool event_enabled, is_square = INTERP.IsSquare(id_interpolator_);
		int x, y, x_position, y_position;

			if (!INTERP.GetInterpolatorEnabled(id_interpolator_)) return;

            if (measure_cursor_1_ != null) measure_cursor_1_.UpdateRangeData(X_DataMin, X_DataMax, Y_DataMin, Y_DataMax);
            if (measure_cursor_2_ != null) measure_cursor_2_.UpdateRangeData(X_DataMin, X_DataMax, Y_DataMin, Y_DataMax);
            if (selector_cursor_ != null) selector_cursor_.UpdateRangeData(X_DataMin, X_DataMax, Y_DataMin, Y_DataMax);

            if (measure_cursor_1_ != null) measure_cursor_1_.UpdateRangeAxis(X_AxisMin, X_AxisMax, Y_AxisMin, Y_AxisMax);
            if (measure_cursor_2_ != null) measure_cursor_2_.UpdateRangeAxis(X_AxisMin, X_AxisMax, Y_AxisMin, Y_AxisMax);
            if (selector_cursor_ != null) selector_cursor_.UpdateRangeAxis(X_AxisMin, X_AxisMax, Y_AxisMin, Y_AxisMax);

            if (measure_cursor_1_ != null) measure_cursor_1_.SetCursorTypeLine(is_square);
			if (measure_cursor_2_ != null) measure_cursor_2_.SetCursorTypeLine(is_square);
			if (selector_cursor_ != null) selector_cursor_.SetCursorTypeLine(is_square);
			if (reset_position)
			{
                if (measure_cursor_1_ != null) measure_cursor_1_.UpdatePosition(X_DataMax / 3, 2 * Y_DataMax / 3);
                if (measure_cursor_2_ != null) measure_cursor_2_.UpdatePosition(X_DataMax / 3, 2 * Y_DataMax / 3);
                if (selector_cursor_ != null && update_selector_cursor)
                {
                    event_enabled = selector_cursor_.EventEnabled;
                    selector_cursor_.EventEnabled = false;
                    selector_cursor_.UpdatePosition(0, 0);
                    selector_cursor_.EventEnabled = event_enabled;
                }
            }
            else
			{
                if (measure_cursor_1_ != null)
                {
                    measure_cursor_1_.UpdatePosition();
                    //x_position = measure_cursor_1_.BackPositionPoint.X;
                    //y_position = measure_cursor_1_.BackPositionPoint.Y;
                    //y = y_position - Y_DataMin;
                    //if (y < 0) y = 0;
                    //x = x_position - X_DataMin;
                    //if (x < 0) x = 0;
                    //measure_cursor_1_.UpdatePosition(x, y);

                    //if (measure_cursor_1_.Position.X > X_DataMax && measure_cursor_1_.Position.Y < Y_DataMax)
                    //    measure_cursor_1_.UpdatePosition(X_DataMax / 3, measure_cursor_1_.Position.Y);
                    //else if (measure_cursor_1_.Position.X < X_DataMax && measure_cursor_1_.Position.Y > Y_DataMax)
                    //    measure_cursor_1_.UpdatePosition(measure_cursor_1_.Position.X, 2 * Y_DataMax / 3);
                    //else if (measure_cursor_1_.Position.X > X_DataMax && measure_cursor_1_.Position.Y > Y_DataMax)
                    //    measure_cursor_1_.UpdatePosition(X_DataMax / 3, 2 * Y_DataMax / 3);
                    //else
                    //    measure_cursor_1_.UpdatePosition(measure_cursor_1_.Position.X, measure_cursor_1_.Position.Y);
                }
                if (measure_cursor_2_ != null)
                {
                    measure_cursor_2_.UpdatePosition();
                    //x_position = measure_cursor_2_.BackPositionPoint.X;
                    //y_position = measure_cursor_2_.BackPositionPoint.Y;
                    //y = y_position - Y_DataMin;
                    //if (y < 0) y = 0;
                    //x = x_position - X_DataMin;
                    //if (x < 0) x = 0;
                    //measure_cursor_2_.UpdatePosition(x, y);


                    //if (measure_cursor_2_.Position.X > X_DataMax && measure_cursor_2_.Position.Y < Y_DataMax)
                    //    measure_cursor_2_.UpdatePosition(X_DataMax / 3, measure_cursor_2_.Position.Y);
                    //else if (measure_cursor_2_.Position.X < X_DataMax && measure_cursor_2_.Position.Y > Y_DataMax)
                    //    measure_cursor_2_.UpdatePosition(measure_cursor_2_.Position.X, 2 * Y_DataMax / 3);
                    //else if (measure_cursor_2_.Position.X > X_DataMax && measure_cursor_2_.Position.Y > Y_DataMax)
                    //    measure_cursor_2_.UpdatePosition(X_DataMax / 3, 2 * Y_DataMax / 3);
                    //else
                    //measure_cursor_2_.UpdatePosition(measure_cursor_2_.Position.X, measure_cursor_2_.Position.Y);
                }
                if (selector_cursor_ != null)
                {
					//x_position = selector_cursor_.BackPositionPoint.X;
					//x = x_position - X_DataMin;
					//if (x < 0) x = 0;
                    //if (c.Position.X > X_DataMax && selector_cursor_.Position.Y < Y_DataMax)
                    //{
                    //    event_enabled = selector_cursor_.EventEnabled;
                    //    selector_cursor_.EventEnabled = false;
                    //    selector_cursor_.UpdatePosition(0, selector_cursor_.Position.Y);
                    //    selector_cursor_.EventEnabled = event_enabled;
                    //}
                    //else if (selector_cursor_.Position.X < X_DataMax && selector_cursor_.Position.Y > Y_DataMax)
                    //{
                    //    event_enabled = selector_cursor_.EventEnabled;
                    //    selector_cursor_.EventEnabled = false;
                    //    selector_cursor_.UpdatePosition(x, 0);
                    //    selector_cursor_.EventEnabled = event_enabled;

                    //}
                    //else if (c > X_DataMax && selector_cursor_.Position.Y > Y_DataMax)
                    //{
                    //    event_enabled = selector_cursor_.EventEnabled;
                    //    selector_cursor_.EventEnabled = false;
                    //    selector_cursor_.UpdatePosition(0, 0);
                    //    selector_cursor_.EventEnabled = event_enabled;

                    //}
                    //else
                    {
                        event_enabled = selector_cursor_.EventEnabled;
                        selector_cursor_.EventEnabled = false;
                        //selector_cursor_.UpdatePosition(x, selector_cursor_.Position.Y);
                        selector_cursor_.UpdatePosition();
                        selector_cursor_.EventEnabled = event_enabled;

                    }
                }
            }
		}
		// -----------------------------------------------------------------------------
		/**

		*/
		// -----------------------------------------------------------------------------
		private void UpdateCursors_X(bool reset_position = false, bool update_selector_cursor = true)
		{
			bool is_square = INTERP.IsSquare(id_interpolator_);

			if (measure_cursor_1_ != null) measure_cursor_1_.SetCursorTypeLine(is_square);
			if (measure_cursor_2_ != null) measure_cursor_2_.SetCursorTypeLine(is_square);
			if (selector_cursor_ != null) selector_cursor_.SetCursorTypeLine(is_square);
			if (reset_position)
			{
				if (measure_cursor_1_ != null) measure_cursor_1_.UpdatePosition(X_DataMax / 3, Y_DataMax / 3);
				if (measure_cursor_2_ != null) measure_cursor_2_.UpdatePosition(2 * X_DataMax / 3, 2 * Y_DataMax / 3);
				if (selector_cursor_ != null) selector_cursor_.UpdatePosition(0, 0);
			}
			else
			{
				if (measure_cursor_1_ != null) measure_cursor_1_.UpdatePosition_X();
				if (measure_cursor_2_ != null) measure_cursor_2_.UpdatePosition_X();
				if (selector_cursor_ != null && update_selector_cursor) selector_cursor_.UpdatePosition_X();
			}
		}
		// -----------------------------------------------------------------------------
		/**

		*/
		// -----------------------------------------------------------------------------
		private void UpdateCursors_Y(bool reset_position = false, bool update_selector_cursor = true)
		{
			bool is_square = INTERP.IsSquare(id_interpolator_);

			if (measure_cursor_1_ != null) measure_cursor_1_.SetCursorTypeLine(is_square);
			if (measure_cursor_2_ != null) measure_cursor_2_.SetCursorTypeLine(is_square);
			if (selector_cursor_ != null) selector_cursor_.SetCursorTypeLine(is_square);
			if (reset_position)
			{
				if (measure_cursor_1_ != null) measure_cursor_1_.UpdatePosition(X_DataMax / 3, Y_DataMax / 3);
				if (measure_cursor_2_ != null) measure_cursor_2_.UpdatePosition(2 * X_DataMax / 3, 2 * X_DataMax / 3);
				if (selector_cursor_ != null) selector_cursor_.UpdatePosition(0, 0);
			}
			else
			{
				if (measure_cursor_1_ != null) measure_cursor_1_.UpdatePosition_Y();
				if (measure_cursor_2_ != null) measure_cursor_2_.UpdatePosition_Y();
				if (selector_cursor_ != null && update_selector_cursor) selector_cursor_.UpdatePosition_Y();
			}
		}
		// -----------------------------------------------------------------------------
		/**

		*/
		// -----------------------------------------------------------------------------
		private void BackCursors()
		{
			if (measure_cursor_1_ != null) measure_cursor_1_.BackPosition();
			if (measure_cursor_2_ != null) measure_cursor_2_.BackPosition();
			if (selector_cursor_ != null) selector_cursor_.BackPosition();
		}
		// -----------------------------------------------------------------------------
		/**

		*/
		// -----------------------------------------------------------------------------
		private void RestoreCursors()
		{
			if (measure_cursor_1_ != null) measure_cursor_1_.RestorePosition();
			if (measure_cursor_2_ != null) measure_cursor_2_.RestorePosition();
			if (selector_cursor_ != null) selector_cursor_.RestorePosition();
		}
		// -----------------------------------------------------------------------------
		/**

		*/
		// -----------------------------------------------------------------------------
		private void OrthogonalCursors()
		{
			List<CCursor> associated_cursor = new List<CCursor>();

			if (measure_cursor_1_ != null) measure_cursor_1_.Orthogonal();
			if (measure_cursor_2_ != null) measure_cursor_2_.Orthogonal();
			if (selector_cursor_ != null) selector_cursor_.Orthogonal();
			CanvasSizeChanged();
		}
		// -----------------------------------------------------------------------------
		/**

		*/
		// -----------------------------------------------------------------------------
		private void PictureBox_MenuVerticalMirror(object sender, EventArgs e)
		{
			SetVerticalMirror(!((MenuItem)sender).Checked);
			//if (!set_enabled_) return;
			//set_enabled_ = false;
			//INTERP.SetVerticalMirror(!((MenuItem)sender).Checked, id_interpolator_);
			//((MenuItem)sender).Checked = INTERP.GetVerticalMirror(id_interpolator_);
			//UpdateCursors();
			//UpdateAxis();

			//if (image_associated_ != null)
			//{
			//	foreach (CGraph_Image item in image_associated_)
			//		item.SetVerticalMirror(((MenuItem)sender).Checked);
			//}
			//set_enabled_ = true;
		}
		// -----------------------------------------------------------------------------
		/**

		*/
		// -----------------------------------------------------------------------------
		private void PictureBox_MenuHorizontalMirror(object sender, EventArgs e)
		{
			SetHorizontalMirror(!((MenuItem)sender).Checked);
			//if (!set_enabled_) return;
			//set_enabled_ = false;
			//INTERP.SetHorizontalMirror(!((MenuItem)sender).Checked, id_interpolator_);
			//((MenuItem)sender).Checked = INTERP.GetHorizontalMirror(id_interpolator_);
			//UpdateCursors();
			//UpdateAxis();

			//if (image_associated_ != null)
			//{
			//	foreach (CGraph_Image item in image_associated_)
			//		item.SetHorizontalMirror(((MenuItem)sender).Checked);
			//}
			//set_enabled_ = true;
		}
        // -----------------------------------------------------------------------------
        /**

		*/
        // -----------------------------------------------------------------------------
        private void PictureBox_VisibleChanged(object sender, EventArgs e)
        {
			CanvasSizeChanged();
        }
        // -----------------------------------------------------------------------------
        /**

		*/
        // -----------------------------------------------------------------------------
        private void PictureBox_MenuZoomReset(object sender, EventArgs e)
		{
			ZoomReset();
			if (signal_associated_vertical_ != null || signal_associated_horizontal_ != null)
			{
				//GetSignalSelected_X(ref selected_signal_);
				//if (signal_associated_vertical_ != null)
				//{
				//	signal_associated_vertical_.PaintRange(y_data_min_, y_data_max_);
				//	signal_associated_vertical_.Render_int16(selected_signal_);
				//}
				//if (signal_associated_horizontal_ != null)
				//{
				//	signal_associated_horizontal_.PaintRange(y_data_min_, y_data_max_);
				//	signal_associated_horizontal_.Render_int16(selected_signal_);
				//}
			}
		}
		// -----------------------------------------------------------------------------
		/**

		*/
		// -----------------------------------------------------------------------------
		private void PictureBox_MenuAspectRatio(object sender, EventArgs e)
		{
			SetAspectRatio(!((MenuItem)sender).Checked);
		}
		// -----------------------------------------------------------------------------
		/**

		*/
		// -----------------------------------------------------------------------------
		private void PictureBox_MenuOrthogonalDataOrientation(object sender, EventArgs e)
		{
			SetOrthogonalDataOrientation(!((MenuItem)sender).Checked);
			curves_.SetOrthogonalDataFormatOrientation(orthogonal_data_format_orientation_);
			lines_.SetOrthogonalDataFormatOrientation(orthogonal_data_format_orientation_);
			//circles_.SetOrthogonalDataFormatOrientation(orthogonal_data_format_orientation_);
		}
		// -----------------------------------------------------------------------------
		/**

		*/
		// -----------------------------------------------------------------------------
		private void PictureBox_MenuPaletteVisible(object sender, EventArgs e)
		{
			SetPaletteVisible(!((MenuItem)sender).Checked);
		}
		// -----------------------------------------------------------------------------
		/**

		*/
		// -----------------------------------------------------------------------------
		private void PictureBox_MenuImageFilter(object sender, EventArgs e)
		{
			if (image_filter_enabled_) form_filtering_.ShowDialog();
		}
		// -----------------------------------------------------------------------------
		/**

		*/
		// -----------------------------------------------------------------------------
		private void PictureBox_MenuHistogram(object sender, EventArgs e)
		{
			if (histogram_enabled_ && form_histogram_ != null)
			{
				PolygonPaint = true;
				form_histogram_.Show();
			}
		}
		// -----------------------------------------------------------------------------
		/**

		*/
		// -----------------------------------------------------------------------------
		private void ToolStrip_OnCheckedChanged(object sender, EventArgs e)
		{
			CCursor cursor = null;
			ContextMenuStrip menu = null;

			if (((ToolStripMenuItem)sender).Owner.Name == menu_measures_cursor_1_.Name)
			{
				cursor = measure_cursor_1_;
				menu = menu_measures_cursor_1_;
			}
			else if (((ToolStripMenuItem)sender).Owner.Name == menu_measures_cursor_2_.Name)
			{
				cursor = measure_cursor_2_;
				menu = menu_measures_cursor_2_;
			}
			else if (((ToolStripMenuItem)sender).Name == menu_measures_cursor_1_.Name)
			{
				cursor = measure_cursor_1_;
				menu = menu_measures_cursor_1_;
			}
			else if (((ToolStripMenuItem)sender).Name == menu_measures_cursor_2_.Name)
			{
				cursor = measure_cursor_2_;
				menu = menu_measures_cursor_2_;
			}

			if (menu != null)
			{
				if (((ToolStripMenuItem)sender).Text == Constants.MEASURE_DataValue) cursor.EnableMeasure_DataValue = ((ToolStripMenuItem)sender).Checked;
				else if (((ToolStripMenuItem)sender).Text == Constants.MEASURE_DataRaw) cursor.EnableMeasure_DataRaw = ((ToolStripMenuItem)sender).Checked;
				//else if (((ToolStripMenuItem)sender).Text == Constants.MEASURE_DataSample) cursor.EnableMeasure_DataSample = ((ToolStripMenuItem)sender).Checked;
				//else if (((ToolStripMenuItem)sender).Text == Constants.MEASURE_DataLine) cursor.EnableMeasure_DataLine = ((ToolStripMenuItem)sender).Checked;
				else if (((ToolStripMenuItem)sender).Text == Constants.MEASURE_Path) cursor.EnableMeasure_PathRange = ((ToolStripMenuItem)sender).Checked;
				else if (((ToolStripMenuItem)sender).Text == Constants.MEASURE_BothCoordinatesPosition) cursor.EnableMeasure_CoordinatesPosition = ((ToolStripMenuItem)sender).Checked;
				else
				{
					if (((ToolStripMenuItem)sender).Text == Constants.MEASURE_BothCoordinatesValue)
					{
						cursor.EnableMeasure_CoordinatesValue = ((ToolStripMenuItem)sender).Checked;
						cursor.EnableMeasure_X = cursor.EnableMeasure_CoordinatesValue ? false : cursor.EnableMeasure_X;
						cursor.EnableMeasure_Y = cursor.EnableMeasure_CoordinatesValue ? false : cursor.EnableMeasure_Y;
					}
					else
					{
						if (((ToolStripMenuItem)sender).Text == Constants.MEASURE_X) cursor.EnableMeasure_X = ((ToolStripMenuItem)sender).Checked;
						else if (((ToolStripMenuItem)sender).Text == Constants.MEASURE_Y) cursor.EnableMeasure_Y = ((ToolStripMenuItem)sender).Checked;
						cursor.EnableMeasure_CoordinatesValue = cursor.EnableMeasure_X ? false : cursor.EnableMeasure_CoordinatesValue;
						cursor.EnableMeasure_CoordinatesValue = cursor.EnableMeasure_Y ? false : cursor.EnableMeasure_CoordinatesValue;
					}
				}
			}
			UpdateCursorMeasureMenu();
			UpdateMeasurePosition();
		}
		// -----------------------------------------------------------------------------
		/**

		*/
		// -----------------------------------------------------------------------------
		private void ToolStripDiff_OnCheckedChanged(object sender, EventArgs e)
		{
			ContextMenuStrip menu = null;

			menu = menu_measures_diff_cursors_;
			//if (menu != null)
			//{
			//	if (((ToolStripMenuItem)sender).Text == Constants.MEASURE_DataValue) measure_diff_data_value_.enabled = ((ToolStripMenuItem)sender).Checked;
			//	else if (((ToolStripMenuItem)sender).Text == Constants.MEASURE_DataRaw) measure_diff_data_raw_.enabled = ((ToolStripMenuItem)sender).Checked;
			//	//else if (((ToolStripMenuItem)sender).Text == Constants.MEASURE_DataSample) measure_diff_data_sample_.enabled = ((ToolStripMenuItem)sender).Checked;
			//	//else if (((ToolStripMenuItem)sender).Text == Constants.MEASURE_DataLine) measure_diff_data_line_.enabled = ((ToolStripMenuItem)sender).Checked;
			//	else if (((ToolStripMenuItem)sender).Text == Constants.MEASURE_Path) measure_diff_path_range_.enabled = ((ToolStripMenuItem)sender).Checked;
			//	else if (((ToolStripMenuItem)sender).Text == Constants.MEASURE_BothCoordinatesPosition) measure_diff_coordinates_position_.enabled = ((ToolStripMenuItem)sender).Checked;
			//	else
			//	{
			//		if (((ToolStripMenuItem)sender).Text == Constants.MEASURE_BothCoordinatesValue)
			//		{
			//			measure_diff_coordinates_value_.enabled = ((ToolStripMenuItem)sender).Checked;
			//			measure_diff_x_.enabled = measure_diff_coordinates_value_.enabled ? false : measure_diff_x_.enabled;
			//			measure_diff_y_.enabled = measure_diff_coordinates_value_.enabled ? false : measure_diff_y_.enabled;
			//		}
			//		else
			//		{
			//			if (((ToolStripMenuItem)sender).Text == Constants.MEASURE_X) measure_diff_x_.enabled = ((ToolStripMenuItem)sender).Checked;
			//			else if (((ToolStripMenuItem)sender).Text == Constants.MEASURE_Y) measure_diff_y_.enabled = ((ToolStripMenuItem)sender).Checked;
			//			measure_diff_coordinates_value_.enabled = measure_diff_x_.enabled ? false : measure_diff_coordinates_value_.enabled;
			//			measure_diff_coordinates_value_.enabled = measure_diff_y_.enabled ? false : measure_diff_coordinates_value_.enabled;
			//		}
			//	}
			//}
			UpdateCursorMeasureMenu();
			UpdateMeasurePosition();
		}
		// -----------------------------------------------------------------------------
		/**

		*/
		// -----------------------------------------------------------------------------
		private void buttonConfig_Click(object sender, EventArgs e)
		{
			if (form_config_ != null) form_config_.Show();
		}
		// -----------------------------------------------------------------------------
		/**

		*/
		// -----------------------------------------------------------------------------
		private bool LocksBitmap()
		{
		bool locked = false;

			Monitor.TryEnter(lock_bits_, lock_bits_timeout_, ref locked);
			return locked;
		}
		// -----------------------------------------------------------------------------
		/**

		*/
		// -----------------------------------------------------------------------------
		private void UnLocksBitmap()
		{
			Monitor.Exit(lock_bits_);
		}
		// -----------------------------------------------------------------------------
		/**

		*/
		// -----------------------------------------------------------------------------
		private void SetCursorColor(CCursor cursor, ContextMenuStrip menu, Color color)
		{
			CCursor cursor_aux;

			cursor.SetColor(color);
			foreach (ToolStripMenuItem item in menu.Items)
			{
				item.ForeColor = color;
				foreach (ToolStripMenuItem subitem in item.DropDownItems)
					subitem.ForeColor = color;
			}

			foreach (ToolStripMenuItem item in menu_measures_.Items)
			{
				if (item.Text == Constants.MEASURE_Cursor_1) cursor_aux = measure_cursor_1_;
				else if (item.Text == Constants.MEASURE_Cursor_2) cursor_aux = measure_cursor_2_;
				else cursor_aux = null;

				if (cursor_aux != null)
				{
					item.ForeColor = cursor_aux.Color;
					foreach (ToolStripMenuItem subitem1 in item.DropDownItems)
					{
						subitem1.ForeColor = cursor_aux.Color;
						foreach (ToolStripMenuItem subitem2 in subitem1.DropDownItems)
							subitem2.ForeColor = cursor_aux.Color;
					}
				}
			}
		}
		// -----------------------------------------------------------------------------
		/**

		*/
		// -----------------------------------------------------------------------------
		private void SetContextMenuVisible(String name, bool data)
		{
			//CCursor cursor_aux;

			foreach (ToolStripMenuItem item in menu_measures_cursor_1_.Items)
			{
				if (item.Text == name) item.Visible = data;
				foreach (ToolStripMenuItem subitem in item.DropDownItems)
				{
					if (subitem.Text == name) subitem.Visible = data;
				}					
			}
			foreach (ToolStripMenuItem item in menu_measures_cursor_2_.Items)
			{
				if (item.Text == name) item.Visible = data;
				foreach (ToolStripMenuItem subitem in item.DropDownItems)
				{
					if (subitem.Text == name) subitem.Visible = data;
				}
			}
			foreach (ToolStripMenuItem item in menu_measures_diff_cursors_.Items)
			{
				if (item.Text == name) item.Visible = data;
				foreach (ToolStripMenuItem subitem in item.DropDownItems)
				{
					if (subitem.Text == name) subitem.Visible = data;
				}
			}

			foreach (ToolStripMenuItem item in menu_measures_.Items)
			{
				if (item.Text == name) item.Visible = data;
				foreach (ToolStripMenuItem subitem1 in item.DropDownItems)
				{
					if (subitem1.Text == name) subitem1.Visible = data;
					foreach (ToolStripMenuItem subitem2 in subitem1.DropDownItems)
					{
						if (subitem2.Text == name) subitem2.Visible = data;
					}
				}
			}
		}
		// -----------------------------------------------------------------------------
		/**

		*/
		// -----------------------------------------------------------------------------
		private void UpdatePalette(object s, EventArgs e)
		{
			Render_int16(data_, x_image_size_, y_image_size_);
			Paint();

			//ResizePanelMain();
			//if (axis_x_ != null) axis_x_.Resize();
			//if (axis_y_ != null) axis_y_.Resize();
			//if (interpolator_enabled_)
			//{
			//	if (picture_box_.Height > 0 && picture_box_.Width > 0)
			//	{
			//		if (LocksBitmap())
			//		{
			//			image_ = new Bitmap(picture_box_.Width, picture_box_.Height, PixelFormat.Format8bppIndexed);
			//			image_polygon_ = new Bitmap(image_);
			//			image_canvas_ = new Bitmap(image_);
			//			bitmap_data_ = image_.LockBits(new Rectangle(0, 0, image_.Width, image_.Height), ImageLockMode.ReadWrite, image_.PixelFormat);
			//			image_.UnlockBits(bitmap_data_);
			//			base.UpdatePalette();
			//			INTERP.ResizeCanvas(bitmap_data_.Stride, bitmap_data_.Height, id_interpolator_);
			//			INTERP.GetCanvasLimits(ref x_pixel_min_, ref x_pixel_max_, ref y_pixel_min_, ref y_pixel_max_, ref x_canvas_size_, ref y_canvas_size_, id_interpolator_);
			//			INTERP.GetImageLimits(ref x_data_min_, ref x_data_max_, ref y_data_min_, ref y_data_max_, ref x_image_size_, ref y_image_size_, id_interpolator_);
			//			UpdateCursors();
			//			//UpdateAxis();
			//			UnLocksBitmap();
			//			UpdatePolygons();
			//			Render_int16(data_, x_image_size_, y_image_size_);
			//		}
			//	}
			//}
		}
		// -----------------------------------------------------------------------------
		/**

		*/
		// -----------------------------------------------------------------------------
		private void UpdateCursorMeasureMenu()
		{
			CCursor cursor_aux;

			cursor_aux = measure_cursor_1_;
			foreach (ToolStripMenuItem item in menu_measures_cursor_1_.Items)
			{
				if (item.Text == Constants.MEASURE_DataValue) item.Checked = cursor_aux.EnableMeasure_DataValue;
				else if (item.Text == Constants.MEASURE_DataRaw) item.Checked = cursor_aux.EnableMeasure_DataRaw;
				else if (item.Text == Constants.MEASURE_Path) item.Checked = cursor_aux.EnableMeasure_PathRange;
				else if (item.Text == Constants.MEASURE_X) item.Checked = cursor_aux.EnableMeasure_X;
				else if (item.Text == Constants.MEASURE_Y) item.Checked = cursor_aux.EnableMeasure_Y;
				else if (item.Text == Constants.MEASURE_BothCoordinatesValue) item.Checked = cursor_aux.EnableMeasure_CoordinatesValue;
				else if (item.Text == Constants.MEASURE_BothCoordinatesPosition) item.Checked = cursor_aux.EnableMeasure_CoordinatesPosition;
				else
				{
					foreach (ToolStripMenuItem subitem in item.DropDownItems)
					{
						if (subitem.Text == Constants.MEASURE_X) subitem.Checked = cursor_aux.EnableMeasure_X;
						else if (subitem.Text == Constants.MEASURE_Y) subitem.Checked = cursor_aux.EnableMeasure_Y;
						else if (subitem.Text == Constants.MEASURE_BothCoordinatesValue) subitem.Checked  = cursor_aux.EnableMeasure_CoordinatesValue;
					}
				}
			}
			cursor_aux = measure_cursor_2_;
			foreach (ToolStripMenuItem item in menu_measures_cursor_2_.Items)
			{
				if (item.Text == Constants.MEASURE_DataValue) item.Checked = cursor_aux.EnableMeasure_DataValue;
				else if (item.Text == Constants.MEASURE_DataRaw) item.Checked = cursor_aux.EnableMeasure_DataRaw;
				else if (item.Text == Constants.MEASURE_Path) item.Checked = cursor_aux.EnableMeasure_PathRange;
				else if (item.Text == Constants.MEASURE_X) item.Checked = cursor_aux.EnableMeasure_X;
				else if (item.Text == Constants.MEASURE_Y) item.Checked = cursor_aux.EnableMeasure_Y;
				else if (item.Text == Constants.MEASURE_BothCoordinatesValue) item.Checked = cursor_aux.EnableMeasure_CoordinatesValue;
				else if (item.Text == Constants.MEASURE_BothCoordinatesPosition) item.Checked = cursor_aux.EnableMeasure_CoordinatesPosition;
				else
				{
					foreach (ToolStripMenuItem subitem in item.DropDownItems)
					{
						if (subitem.Text == Constants.MEASURE_X) subitem.Checked = cursor_aux.EnableMeasure_X;
						else if (subitem.Text == Constants.MEASURE_Y) subitem.Checked = cursor_aux.EnableMeasure_Y;
						else if (subitem.Text == Constants.MEASURE_BothCoordinatesValue) subitem.Checked = cursor_aux.EnableMeasure_CoordinatesValue;
					}
				}
			}

			foreach (ToolStripMenuItem item in menu_measures_.Items)
			{
				if (item.Text == Constants.MEASURE_Cursor_1) cursor_aux = measure_cursor_1_;
				else if (item.Text == Constants.MEASURE_Cursor_2) cursor_aux = measure_cursor_2_;
				else cursor_aux = null;
			}
		}
		// -----------------------------------------------------------------------------
		/**

		*/
		// -----------------------------------------------------------------------------
		private ContextMenuStrip CreateMeasuresCursorContextMenu()
		{
			ContextMenuStrip result;

			result = new ContextMenuStrip();
			result.Items.Add(Constants.MEASURE_BothCoordinatesValue, (Image)null, ToolStrip_OnCheckedChanged);
			(result.Items[result.Items.Count - 1] as ToolStripMenuItem).CheckOnClick = true;
			result.Items.Add(Constants.MEASURE_BothCoordinatesPosition, (Image)null, ToolStrip_OnCheckedChanged);
			(result.Items[result.Items.Count - 1] as ToolStripMenuItem).CheckOnClick = true;
			result.Items.Add(Constants.MEASURE_DataValue, (Image)null, ToolStrip_OnCheckedChanged);
			(result.Items[result.Items.Count - 1] as ToolStripMenuItem).CheckOnClick = true;
			(result.Items[result.Items.Count - 1] as ToolStripMenuItem).Visible = PositionToValueData_int16 != null;
			result.Items.Add(Constants.MEASURE_DataRaw, (Image)null, ToolStrip_OnCheckedChanged);
			(result.Items[result.Items.Count - 1] as ToolStripMenuItem).CheckOnClick = true;
			(result.Items[result.Items.Count - 1] as ToolStripMenuItem).Visible = PositionToValueData_int16 != null;
			result.Items.Add(Constants.MEASURE_Path, (Image)null, ToolStrip_OnCheckedChanged);
			(result.Items[result.Items.Count - 1] as ToolStripMenuItem).CheckOnClick = true;
			return result;
		}
		// -----------------------------------------------------------------------------
		/**

		*/
		// -----------------------------------------------------------------------------
		private ContextMenuStrip CreateMeasuresDiffCursorsContextMenu()
		{
			ContextMenuStrip result;

			result = new ContextMenuStrip();
			result.Items.Add(Constants.MEASURE_BothCoordinatesValue, (Image)null, ToolStripDiff_OnCheckedChanged);
			(result.Items[result.Items.Count - 1] as ToolStripMenuItem).CheckOnClick = true;
			result.Items.Add(Constants.MEASURE_BothCoordinatesPosition, (Image)null, ToolStripDiff_OnCheckedChanged);
			(result.Items[result.Items.Count - 1] as ToolStripMenuItem).CheckOnClick = true;
			result.Items.Add(Constants.MEASURE_DataValue, (Image)null, ToolStripDiff_OnCheckedChanged);
			(result.Items[result.Items.Count - 1] as ToolStripMenuItem).CheckOnClick = true;
			(result.Items[result.Items.Count - 1] as ToolStripMenuItem).Visible = PositionToValueData_int16 != null;
			result.Items.Add(Constants.MEASURE_DataRaw, (Image)null, ToolStripDiff_OnCheckedChanged);
			(result.Items[result.Items.Count - 1] as ToolStripMenuItem).CheckOnClick = true;
			(result.Items[result.Items.Count - 1] as ToolStripMenuItem).Visible = PositionToValueData_int16 != null;
			result.Items.Add(Constants.MEASURE_Path, (Image)null, ToolStripDiff_OnCheckedChanged);
			(result.Items[result.Items.Count - 1] as ToolStripMenuItem).CheckOnClick = true;
			return result;
		}
		// -----------------------------------------------------------------------------
		/**

		*/
		// -----------------------------------------------------------------------------
		private ContextMenuStrip CreateMeasuresContextMenu()
		{
			ContextMenuStrip result;
			ToolStripMenuItem cursor;

			result = new ContextMenuStrip();

			cursor = new ToolStripMenuItem(Constants.MEASURE_Cursor_1);
			cursor.DropDownItems.Add(Constants.MEASURE_BothCoordinatesValue, (Image)null, ToolStrip_OnCheckedChanged);
			(cursor.DropDownItems[cursor.DropDownItems.Count - 1] as ToolStripMenuItem).Name = Constants.MEASURE_Cursor_1;
			(cursor.DropDownItems[cursor.DropDownItems.Count - 1] as ToolStripMenuItem).CheckOnClick = true;
			cursor.DropDownItems.Add(Constants.MEASURE_BothCoordinatesPosition, (Image)null, ToolStrip_OnCheckedChanged);
			(cursor.DropDownItems[cursor.DropDownItems.Count - 1] as ToolStripMenuItem).Name = Constants.MEASURE_Cursor_1;
			(cursor.DropDownItems[cursor.DropDownItems.Count - 1] as ToolStripMenuItem).CheckOnClick = true;
			cursor.DropDownItems.Add(Constants.MEASURE_DataValue, (Image)null, ToolStrip_OnCheckedChanged);
			(cursor.DropDownItems[cursor.DropDownItems.Count - 1] as ToolStripMenuItem).Name = Constants.MEASURE_Cursor_1;
			(cursor.DropDownItems[cursor.DropDownItems.Count - 1] as ToolStripMenuItem).CheckOnClick = true;
			(cursor.DropDownItems[cursor.DropDownItems.Count - 1] as ToolStripMenuItem).Visible = PositionToValueData_int16 != null;
			cursor.DropDownItems.Add(Constants.MEASURE_DataRaw, (Image)null, ToolStrip_OnCheckedChanged);
			(cursor.DropDownItems[cursor.DropDownItems.Count - 1] as ToolStripMenuItem).Name = Constants.MEASURE_Cursor_1;
			(cursor.DropDownItems[cursor.DropDownItems.Count - 1] as ToolStripMenuItem).CheckOnClick = true;
			(cursor.DropDownItems[cursor.DropDownItems.Count - 1] as ToolStripMenuItem).Visible = PositionToValueData_int16 != null;
			cursor.DropDownItems.Add(Constants.MEASURE_Path, (Image)null, ToolStrip_OnCheckedChanged);
			(cursor.DropDownItems[cursor.DropDownItems.Count - 1] as ToolStripMenuItem).Name = Constants.MEASURE_Cursor_1;
			(cursor.DropDownItems[cursor.DropDownItems.Count - 1] as ToolStripMenuItem).CheckOnClick = true;
			result.Items.Add(cursor);

			cursor = new ToolStripMenuItem(Constants.MEASURE_Cursor_2);
			cursor.DropDownItems.Add(Constants.MEASURE_BothCoordinatesValue, (Image)null, ToolStrip_OnCheckedChanged);
			(cursor.DropDownItems[cursor.DropDownItems.Count - 1] as ToolStripMenuItem).Name = Constants.MEASURE_Cursor_2;
			(cursor.DropDownItems[cursor.DropDownItems.Count - 1] as ToolStripMenuItem).CheckOnClick = true;
			cursor.DropDownItems.Add(Constants.MEASURE_BothCoordinatesPosition, (Image)null, ToolStrip_OnCheckedChanged);
			(cursor.DropDownItems[cursor.DropDownItems.Count - 1] as ToolStripMenuItem).Name = Constants.MEASURE_Cursor_2;
			(cursor.DropDownItems[cursor.DropDownItems.Count - 1] as ToolStripMenuItem).CheckOnClick = true;
			cursor.DropDownItems.Add(Constants.MEASURE_DataValue, (Image)null, ToolStrip_OnCheckedChanged);
			(cursor.DropDownItems[cursor.DropDownItems.Count - 1] as ToolStripMenuItem).Name = Constants.MEASURE_Cursor_2;
			(cursor.DropDownItems[cursor.DropDownItems.Count - 1] as ToolStripMenuItem).CheckOnClick = true;
			(cursor.DropDownItems[cursor.DropDownItems.Count - 1] as ToolStripMenuItem).Visible = PositionToValueData_int16 != null;
			cursor.DropDownItems.Add(Constants.MEASURE_DataRaw, (Image)null, ToolStrip_OnCheckedChanged);
			(cursor.DropDownItems[cursor.DropDownItems.Count - 1] as ToolStripMenuItem).Name = Constants.MEASURE_Cursor_2;
			(cursor.DropDownItems[cursor.DropDownItems.Count - 1] as ToolStripMenuItem).CheckOnClick = true;
			(cursor.DropDownItems[cursor.DropDownItems.Count - 1] as ToolStripMenuItem).Visible = PositionToValueData_int16 != null;
			cursor.DropDownItems.Add(Constants.MEASURE_Path, (Image)null, ToolStrip_OnCheckedChanged);
			(cursor.DropDownItems[cursor.DropDownItems.Count - 1] as ToolStripMenuItem).Name = Constants.MEASURE_Cursor_2;
			(cursor.DropDownItems[cursor.DropDownItems.Count - 1] as ToolStripMenuItem).CheckOnClick = true;
			result.Items.Add(cursor);

			cursor = new ToolStripMenuItem(Constants.MEASURE_Diff_Cursors);
			cursor.DropDownItems.Add(Constants.MEASURE_BothCoordinatesValue, (Image)null, ToolStripDiff_OnCheckedChanged);
			(cursor.DropDownItems[cursor.DropDownItems.Count - 1] as ToolStripMenuItem).Name = Constants.MEASURE_Cursor_2;
			(cursor.DropDownItems[cursor.DropDownItems.Count - 1] as ToolStripMenuItem).CheckOnClick = true;
			cursor.DropDownItems.Add(Constants.MEASURE_BothCoordinatesPosition, (Image)null, ToolStripDiff_OnCheckedChanged);
			(cursor.DropDownItems[cursor.DropDownItems.Count - 1] as ToolStripMenuItem).Name = Constants.MEASURE_Cursor_2;
			(cursor.DropDownItems[cursor.DropDownItems.Count - 1] as ToolStripMenuItem).CheckOnClick = true;
			cursor.DropDownItems.Add(Constants.MEASURE_DataValue, (Image)null, ToolStripDiff_OnCheckedChanged);
			(cursor.DropDownItems[cursor.DropDownItems.Count - 1] as ToolStripMenuItem).Name = Constants.MEASURE_Cursor_2;
			(cursor.DropDownItems[cursor.DropDownItems.Count - 1] as ToolStripMenuItem).CheckOnClick = true;
			(cursor.DropDownItems[cursor.DropDownItems.Count - 1] as ToolStripMenuItem).Visible = PositionToValueData_int16 != null;
			cursor.DropDownItems.Add(Constants.MEASURE_Path, (Image)null, ToolStripDiff_OnCheckedChanged);
			(cursor.DropDownItems[cursor.DropDownItems.Count - 1] as ToolStripMenuItem).Name = Constants.MEASURE_Cursor_2;
			(cursor.DropDownItems[cursor.DropDownItems.Count - 1] as ToolStripMenuItem).CheckOnClick = true;
			result.Items.Add(cursor);

			return result;
		}
		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		public int UpdateLimitsAxis()
		{
			int result;
			float x_axis_min = 0, x_axis_max = 0, y_axis_min = 0, y_axis_max = 0;

			if ((result = INTERP.GetAxisLimits(ref x_axis_min, ref x_axis_max, ref y_axis_min, ref y_axis_max, id_interpolator_)) == 0)
			{
				if ((result = INTERP.GetImageLimits(ref x_data_min_, ref x_data_max_, ref y_data_min_, ref y_data_max_, ref x_image_size_, ref y_image_size_, id_interpolator_)) == 0)
				{
					x_axis_min_ = x_axis_min < 0 && INTERP.GetType(id_interpolator_) == 2 ? -1 * x_axis_min : x_axis_min;
					x_axis_max_ = x_axis_max < 0 && INTERP.GetType(id_interpolator_) == 2 ? -1 * x_axis_max : x_axis_max;
					y_axis_min_ = y_axis_min < 0 ? -1 * y_axis_min : y_axis_min;
					y_axis_max_ = y_axis_max < 0 ? -1 * y_axis_max : y_axis_max;
				}
				if (DataValueMinimum != null) data_value_min_ = DataValueMinimum(id_vch_);
				if (DataValueMaximum != null) data_value_max_ = DataValueMaximum(id_vch_);
				if (DataRawMinimum != null) data_raw_min_ = DataRawMinimum(id_vch_);
				if (DataRawMaximum != null) data_raw_max_ = DataRawMaximum(id_vch_);
			}
			return result;
		}
		// -----------------------------------------------------------------------------
		/**

		*/
		// -----------------------------------------------------------------------------
		private CCursor.T_CursorMeasure CreateMeasure(String name, String unit, Int32 decimal_places)
		{
			CCursor.T_CursorMeasure result = new CCursor.T_CursorMeasure();

			result.enabled = true;
			result.decimal_places = decimal_places;
			result.format = String.Format("N{0}", decimal_places);
			result.name = name;
			result.unit = unit;
			result.label = new Label
			{
				Text = result.name + ": ---" + result.unit,
				Font = measure_font_,
				AutoSize = true,
				//BorderStyle = BorderStyle.FixedSingle,
				Margin = new Padding(0, 0, 0, 0),
				Padding = new Padding(0, 0, 0, 0),
				TextAlign = ContentAlignment.MiddleLeft,
				Dock = DockStyle.None,
				BackColor = Color.Transparent
			};
			return result;
		}
		// -----------------------------------------------------------------------------
		/**

		*/
		// -----------------------------------------------------------------------------
		private Int32 UpdateMeasureDifference()
		{
			if (measure_cursor_diff_ != null) measure_cursor_diff_.UpdateMeasure();
			return 0;
		}
		// -----------------------------------------------------------------------------
		/**

		*/
		// -----------------------------------------------------------------------------
		private void PictureBox_MenuSave(object sender, EventArgs e)
		{
			Int32 i, j, idx;
			SaveFileDialog save_file_dialog = new SaveFileDialog();

			save_file_dialog.Filter = "bmp file (*.bmp)|*.bmp|txt files (*.txt)|*.txt";
			save_file_dialog.FilterIndex = 2;
			save_file_dialog.RestoreDirectory = true;
			save_file_dialog.OverwritePrompt = false;

			if (save_file_dialog.ShowDialog() == DialogResult.OK)
			{
				save_file_dialog.FileName = Path.ChangeExtension(save_file_dialog.FileName, "txt");
				if (File.Exists(save_file_dialog.FileName))
				{
					if (MessageBox.Show(String.Format("File '{0}' already exists, do you want to replace it?", save_file_dialog.FileName), "Confirm", MessageBoxButtons.YesNo) == DialogResult.No)
						return;
				}
				using (StreamWriter file = new StreamWriter(save_file_dialog.FileName))
				{
					for (idx = i = 0; i < x_image_size_; i++)
					{
						for (j = 0; j < y_image_size_; j++, idx++)
							file.Write(String.Format("{0} ", data_[idx]));
						file.Write(String.Format("\r"));
					}
				}

				if (picture_box_ != null)
				{
					save_file_dialog.FileName = Path.ChangeExtension(save_file_dialog.FileName, "bmp");
					if (File.Exists(save_file_dialog.FileName))
					{
						if (MessageBox.Show(String.Format("File '{0}' already exists, do you want to replace it?", save_file_dialog.FileName), "Confirm", MessageBoxButtons.YesNo) == DialogResult.No)
							return;
					}
					//print_.Print();
					//bitmap_panel_main_.Save(save_file_dialog.FileName, ImageFormat.Bmp);

					//using (var bitmap = new Bitmap(panel_main_.Width, panel_main_.Height))
					//{
					//	panel_main_.DrawToBitmap(bitmap, panel_main_.ClientRectangle);
					//	bitmap.Save(save_file_dialog.FileName, ImageFormat.Bmp);
					//}
					using (var bitmap = new Bitmap(picture_box_.Parent.Parent.Width, picture_box_.Parent.Parent.Height))
					{
						picture_box_.Parent.Parent.DrawToBitmap(bitmap, picture_box_.Parent.Parent.ClientRectangle);
						bitmap.Save(save_file_dialog.FileName, ImageFormat.Bmp);
					}
				}
			}
		}

        #endregion Private Methods

        #region Events Handle

        // -----------------------------------------------------------------------------
        /**
         
        */
        // -----------------------------------------------------------------------------
        private void PanelTitleResized(object s, EventArgs e)
        {
            if (panel_title_ != null && label_title_ != null)
            {
                label_title_.Width = panel_title_.Width;
                label_title_.Height = panel_title_.Height;
            }
        }
        // -----------------------------------------------------------------------------
        /**
         
        */
        // -----------------------------------------------------------------------------
        private void EventSelectImage(object s, EventArgs e)
		{
			if (SelectImageFunction != null) SelectImageFunction();
		}   
		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		public void EventUpdateCursors(object s = null, EventArgs e = null)
		{
			Graphics graph = null;

			if (disabled_paint_) return;
			if (image_ != null && image_canvas_ != null)
			{
				using (graph = Graphics.FromImage(image_canvas_))
				{
					graph.Clip = new Region(new Rectangle(0, 0, image_canvas_.Width, image_canvas_.Height));
					graph.DrawImage(image_, 0, 0);

					// Selector Cursor
					if (selector_cursor_ != null) selector_cursor_.Paint(graph, new Rectangle(x_pixel_min_, y_pixel_min_, x_pixel_max_ - x_pixel_min_, y_pixel_max_ - y_pixel_min_));
					if (signal_associated_vertical_ != null || signal_associated_horizontal_ != null)
					{
						//GetSignalSelected_X(ref selected_signal_);
						//if (signal_associated_vertical_ != null) signal_associated_vertical_.Render_int16(selected_signal_);
						//if (signal_associated_horizontal_ != null) signal_associated_horizontal_.Render_int16(selected_signal_);
					}

					// Measure Cursor
					if (measure_cursor_1_ != null) measure_cursor_1_.Paint(graph, new Rectangle(x_pixel_min_, y_pixel_min_, x_pixel_max_ - x_pixel_min_, y_pixel_max_ - y_pixel_min_));
					if (measure_cursor_2_ != null) measure_cursor_2_.Paint(graph, new Rectangle(x_pixel_min_, y_pixel_min_, x_pixel_max_ - x_pixel_min_, y_pixel_max_ - y_pixel_min_));
					if (measure_cursor_diff_ != null) measure_cursor_diff_.Paint(graph, new Rectangle(x_pixel_min_, y_pixel_min_, x_pixel_max_ - x_pixel_min_, y_pixel_max_ - y_pixel_min_));
				}
			}
            //invalidate_ = true;
            picture_box_.Invalidate();
        }
		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		public void EventUpdateAppPaint(object s, EventArgs e)
		{
			if (update_app_paint_function_enabled_ && UpdateAppPaintFunction != null) UpdateAppPaintFunction();
        }
		
		#endregion Events Handle
	}
}

using INTERP_Wrapper;
using System;
using System.Collections.Generic;
using System.ComponentModel;
using System.Drawing;
using System.Drawing.Imaging;
using System.Globalization;
using System.IO;
using System.Runtime.CompilerServices;
using System.Runtime.InteropServices;
using System.Windows.Forms;
using UTGraph.TOOLS;
using static UTGraph.TOOLS.XMLPalette_NDTKit;

namespace UTGraph
{
    internal class NumericUpDownControl : NumericUpDown
	{
		#region Constants
		protected const String UpKey = "{UP}";
		protected const String DownKey = "{DOWN}";
		#endregion Constants

		#region Base Class Overrides
		protected override void OnMouseWheel(MouseEventArgs e_)
		{
			String key = GetKey(e_.Delta);
			SendKeys.Send(key);
		}
		#endregion Base Class Overrides

		#region Protected Methods
		protected static String GetKey(int delta_)
		{
			String key = (delta_ < 0) ? DownKey : UpKey;
			return key;
		}
		#endregion Protected Methods
	}

	public class CPalette
	{
		#region Data Types

		#endregion Data Types
		
		#region Fields

		private Panel panelMain = null;
		private Panel panelIPalette = null;
		private Panel panelIPaletteImage = null;
		private Panel panelIPaletteConfig = null;
		protected ComboBox combobox_interpolator_ = null;
		protected ComboBox comboBox_LoadPalette = null;
		//private Panel panelIPaletteConfig_2 = null;
		private CheckBox cb_palette_invert = null;
		private CheckBox cb_palette_not = null;
		private Panel panelIPaletteThresholdLow = null;
		private TextBox textPaletteThresholdLow = null;
		private NumericUpDownControl numericPaletteNColors = null;
		private Panel panelIPaletteThresholdHigh = null;
		private TextBox textPaletteThresholdHigh = null;
		private Panel pbIPaletteLegend = null;
		private CAxis legend_ = null;
		private Panel panelBar = null;
		private Panel panelCanvas = null;
		private Panel panelColor_Low = null;
		private Panel panelColor_High = null;
		private Panel panelIPaletteTrackBar_Low = null;
		private Panel panelIPaletteTrackBar_High = null;

		private TrackBar track_bar_low_ = null;
		private TrackBar track_bar_high_ = null;

		//public Panel panel_picture_box_palette_high_ = null;
		//public Panel panel_picture_box_palette_low_ = null;
		public Bitmap image_ = null;
		public Bitmap image_canvas_ = null;
		//public PictureBox picture_box_palette_high_ = null;
		public Panel panel_palette_high_ = null;
		//public Panel panel_palette_ = null;
		public PictureBox picture_box_palette_ = null;
		public Panel panel_palette_low_ = null;
		//public PictureBox picture_box_palette_low_ = null;
		private bool picture_box_palette_click_ = false;
		private Int32 picture_box_palette_pixel_click_ = 0;
		private Int32 picture_box_palette_position_up_click_ = 0;
		private Int32 picture_box_palette_position_diff_click_ = 0;
		//public Bitmap image_palette_high_ = null;
		public Bitmap image_palette_ = null;
		//public Bitmap image_palette_low_ = null;
		public Byte[] pixels_palette_ = null;
		//private BitmapData bitmap_palette_high_ = null;
		//private BitmapData bitmap_palette_ = null;
		//private BitmapData bitmap_palette_low_ = null;
		private IntPtr ptr_image_palette_ = IntPtr.Zero;
		private Int32 track_bar_low_maximum_ = 255;
		private Int32 track_bar_high_maximum_ = 255;

		List<Int32> palette_sample_ = new List<Int32>();
		List<T_RGBColor> palette_rgb_ = new List<T_RGBColor>();
		List<Color> palette_color_ = new List<Color>();
		protected List<Byte> pallette_bytes_ = new List<Byte>();	
		public ColorPalette color_palette_;
		public ColorPalette color_palette_inverted_;
		protected bool vertical_ = false;
		private Int32 n_entries_ = 256;

		private int palette_type_ = Constants.PALETTE_PERCENT;
		private float range_min_palette_ = 0;
		private float range_max_palette_ = 65535;
		private float palette_range_min_value_ = 0;
		private float palette_range_max_value_ = 100;
		private float palette_range_min_signal_ = 0;
		private float palette_range_max_signal_ = 65535;
		private float a_ = 0;
		private float b_ = 0;
		private String unit_value_ = "%";
		private Int32 palette_acq_mode_ = Constants.PALETTE_RF;
		private Int32 dynamic_range_ = -100;

		private String path_ = "";
		private Int32 id_interpolator_ = -1;

		private String palette_name_ = "";
		private String palette_file_name_ = "";

		private bool palette_changed_ = false;

		private Color high_color_ = Color.Black;
		private Color low_color_ = Color.White;
		private bool high_color_enabled_ = false;
		private bool low_color_enabled_ = false;

		private OpenFileDialog open_file_dialog_ = new OpenFileDialog();
		private Button open_file_button_ = null;

		private Int32 min_size_limit_color_ = 8;

		#endregion Fields

		#region Properties

		public bool PaletteChanged { get => palette_changed_; set => palette_changed_ = value; }
		public float RangeMinPalette { get => range_min_palette_; }
		public float RangeMaxPalette { get => range_max_palette_; }

		public float RangeMinSignalPalette { get => palette_range_min_signal_; }
		public float RangeMaxSignalPalette { get => palette_range_max_signal_; }

		public String PaletteName { get => palette_name_; }
		public String PaletteFileName { get => palette_file_name_; }
		public float A { get => a_; }
		public float B { get => b_; }
		public Int32 IdInterpolator { get => id_interpolator_; set => id_interpolator_ = value; }

		public String UnitValue { get => unit_value_; }

		public Color HighColor { get => high_color_; }
		public Color LowColor { get => low_color_; }	
		public bool HighColorEnabled { get => high_color_enabled_; }
		public bool LowColorEnabled { get => low_color_enabled_; }

		#endregion Properties

		#region Public Methods

		// -----------------------------------------------------------------------------
		/**

*/
		// -----------------------------------------------------------------------------
		public CPalette()
        {
		}
		// -----------------------------------------------------------------------------
		/**

        */
		// -----------------------------------------------------------------------------
		public void Create(Panel panel_main, String path, bool palette_cfg=true)
		{
			DirectoryInfo dir_info;

			vertical_ = panel_main.Dock == DockStyle.Right;
			path_ = Path.GetFullPath(path);
			panelMain = panel_main;

			// Panel principal de la paleta de colores
			if (panel_main != null)
			{
				panelIPalette = new Panel
				{
					Dock = vertical_ ? DockStyle.Fill : DockStyle.Left,
					Name = "panelIPalette",
					//BackColor = Color.DarkRed,
		         //   Width = 50,
			        //TabIndex = 0,
				    TabStop = false,
				};

				// Panel en el que se representa la imagen de la paleta
				panelIPaletteImage = new Panel
				{
					Dock = DockStyle.Fill,
					//Size = new Size(panelIPalette.Width, panelIPalette.Height),
					Name = "panelIPaletteImage",
					//BackColor = Color.DarkOliveGreen,
					TabStop = false
				};
				if (vertical_)
				{
					panel_main.Controls.Add(panelIPalette);
					panelIPalette.Controls.Add(panelIPaletteImage);
				}
				else
				{
					panel_main.Controls.Add(panelIPaletteImage);
					panel_main.Controls.Add(panelIPalette);
				}

				// Panel con el umbral superior de la paleta
				panelIPaletteThresholdHigh = new Panel
				{
					Dock = vertical_ ? DockStyle.Top : DockStyle.None,
					Name = "panelIPaletteThresholdHigh",
					//BorderStyle = BorderStyle.Fixed3D,
					TabStop = false,
					Size = new Size(60, 20),
				};
				panelIPalette.Controls.Add(panelIPaletteThresholdHigh);

				// Visualización del umbral superior de la paleta
				textPaletteThresholdHigh = new TextBox
				{
					Dock = DockStyle.Fill,
					Name = "textPaletteThresholdLow",
					TextAlign = HorizontalAlignment.Center,
					BackColor = Color.Black,
					ForeColor = Color.White,
					Font = new Font("Microsoft Sans Serif", 8, FontStyle.Regular),
					//BorderStyle = BorderStyle.Fixed3D,
					Text = "999",
					TabStop = false
				};
				panelIPaletteThresholdHigh.Controls.Add(textPaletteThresholdHigh);

				// Panel con controles de configuración de la paleta
				if (palette_cfg)
				{
					panelIPaletteConfig = new Panel
					{
						Dock = vertical_ ? DockStyle.Top : DockStyle.Left,
						Name = "panelIPaletteConfig",
						Height = 30,
						//BackColor = Color.DarkRed,
						//BorderStyle = BorderStyle.Fixed3D,
						TabStop = false
					};
					panelIPalette.Controls.Add(panelIPaletteConfig);

					// Control para la selecctión de la paleta
					comboBox_LoadPalette = new ComboBox
					{
						Dock = vertical_ ? DockStyle.Top : DockStyle.None,
						Name = "comboBox_LoadPalette",
						//Text = "Hola",
						//Font = title_font_,
						AutoSize = false,
						Font = new Font("Arial", 10, FontStyle.Regular, GraphicsUnit.Pixel),
						//Margin = new Padding(0, 0, 0, 0),
						//Padding = new Padding(0, 0, 0, 0),
						//TextAlign = ContentAlignment.MiddleCenter,
						//BackColor = Color.Transparent,
						//BorderStyle = BorderStyle.Fixed3D,
						Size = new Size(80, 18),
						TabIndex = 0,
						Text = "",
						TabStop = false,
						//Location = new Point(0, 0),
					};

					dir_info = new DirectoryInfo(path);
					foreach (var file_info in dir_info.GetFiles())
					{
						comboBox_LoadPalette.Items.Add(Path.GetFileNameWithoutExtension(file_info.Name));
					}
					if (comboBox_LoadPalette.Items.Count > 0) comboBox_LoadPalette.Text = comboBox_LoadPalette.Items[0].ToString();
					comboBox_LoadPalette.SelectedIndexChanged += new EventHandler(comboBox_LoadPalette_SelectedIndexChanged);
					panelIPaletteConfig.Controls.Add(comboBox_LoadPalette);

					// Control para la selecctión del interpolador
					combobox_interpolator_ = new ComboBox
					{
						Dock = vertical_ ? DockStyle.Top : DockStyle.None,
						Name = "combobox_Interpolator_",
						AutoSize = false,
						Size = new Size(comboBox_LoadPalette.Width, comboBox_LoadPalette.Height),
						TabIndex = 0,
						Text = "Not Interp",
						Font = new Font("Arial", 10, FontStyle.Regular, GraphicsUnit.Pixel),
						TabStop = false,
						//Location = new Point(comboBox_LoadPalette.Left, combobox_interpolator_.Bottom),
					};
					combobox_interpolator_.Items.Add("Not Interp");
					combobox_interpolator_.Items.Add("Interp");
					//combobox_interpolator_.Items.Add("Low Interpolated");
					//combobox_interpolator_.Items.Add("High Interpolated");
					//combobox_interpolator_.Items.Add("Bilinear Interpolated");
					//combobox_interpolator_.Items.Add("Bicubic Interpolated");
					//combobox_interpolator_.Items.Add("Nearest Neighbour Interpolated");
					//combobox_interpolator_.Items.Add("High Quality Bilinear Interpolated");
					//combobox_interpolator_.Items.Add("High Quality Bicubic Interpolated");
					//combobox_interpolator_.SelectedIndexChanged += new EventHandler(comboBox_interpolator_SelectedIndexChanged);					
					panelIPaletteConfig.Controls.Add(combobox_interpolator_);

					// Control para invertir la paleta
					cb_palette_invert = new CheckBox
					{
						Dock = DockStyle.None,
						Name = "cb_palette_invert",
						Text = "Inv",
						AutoSize = true,
						Location = new Point(3, comboBox_LoadPalette.Bottom + 3),
						//Height = 14,
						Font = new Font("Arial", 10, FontStyle.Regular, GraphicsUnit.Pixel),
						//BackColor = Color.DarkRed,
						//BorderStyle = BorderStyle.Fixed3D,
						TabStop = false
					};
					cb_palette_invert.CheckedChanged += new EventHandler(cb_palette_invert_CheckedChanged);
					panelIPaletteConfig.Controls.Add(cb_palette_invert);

					// Control para negar la paleta
					cb_palette_not = new CheckBox
					{
						Dock = DockStyle.None,
						Name = "cb_palette_not",
						Text = "Not",
						Font = new Font("Arial", 10, FontStyle.Regular, GraphicsUnit.Pixel),
						AutoSize = true,
						Location = new Point(cb_palette_invert.Left, cb_palette_invert.Bottom),
						//Height = 14,
						//BackColor = Color.DarkRed,
						//BorderStyle = BorderStyle.Fixed3D,
						TabStop = false
					};
					cb_palette_not.CheckedChanged += new EventHandler(cb_palette_not_CheckedChanged);
					panelIPaletteConfig.Controls.Add(cb_palette_not);

					open_file_button_ = new Button
					{
						Name = "open_file_button_",
						Image = Properties.Resources.folder1_16,
						Width = 22,
						Height = 22,
						Location = new Point(comboBox_LoadPalette.Width - 23, 0),
					};
					open_file_button_.Click += new EventHandler(open_file_button_Click);
					panelIPaletteConfig.Controls.Add(open_file_button_);
					panelIPaletteConfig.Height = cb_palette_not.Bottom;
				}

				// Panel con el umbral inferior de la paleta
				panelIPaletteThresholdLow = new Panel
				{
					Dock = vertical_ ? DockStyle.Bottom : DockStyle.None,
					Name = "panelIPaletteThresholdLow",
					//BorderStyle = BorderStyle.Fixed3D,
					TabStop = false,
					Size = new Size(panelIPaletteThresholdHigh.Width, panelIPaletteThresholdHigh.Height),
				};
				panelIPalette.Controls.Add(panelIPaletteThresholdLow);

				// Visualización del umbral inferior de la paleta
				textPaletteThresholdLow = new TextBox
				{
					Dock = DockStyle.Fill,
					Name = "textPaletteThresholdLow",
					//Height = 18,
					TextAlign = HorizontalAlignment.Center,
					BackColor = Color.Black,
					ForeColor = Color.White,
					Font = new Font("Microsoft Sans Serif", 8, FontStyle.Regular),
					//BorderStyle = BorderStyle.Fixed3D,
					Text = "999",
					TabStop = false
				};
				panelIPaletteThresholdLow.Controls.Add(textPaletteThresholdLow);

				// Control para el número de colores
				numericPaletteNColors = new NumericUpDownControl
				{
					Dock = vertical_ ? DockStyle.Bottom : DockStyle.None,
					Name = "numericPaletteNColors",
					BorderStyle = BorderStyle.FixedSingle,
					Font = new Font("Microsoft Sans Serif", 8, FontStyle.Regular),
					TextAlign = HorizontalAlignment.Center,
					DecimalPlaces = 0,
					ThousandsSeparator = false,
					Minimum = Convert.ToDecimal(1),
					Maximum = Convert.ToDecimal(n_entries_),
					Value = n_entries_,
					TabIndex = 0,
					TabStop = false,
					Height = 15,
				};
				numericPaletteNColors.ValueChanged += new EventHandler(numericPaletteNColors_ValueChanged);
				numericPaletteNColors.Top = panelIPaletteThresholdLow.Top + panelIPaletteThresholdLow.Height;
				panelIPalette.Controls.Add(numericPaletteNColors);

				//if (panelIPaletteConfig_2 != null)
				//	panelIPaletteThresholdHigh.Top = panelIPaletteConfig_2.Top + panelIPaletteConfig_2.Height;

				// Panel en el que se representa la barra de la paleta con los controles de los umbrales
				panelBar = new Panel
				{
					Dock = DockStyle.Fill,//vertical_ ? DockStyle.Fill : DockStyle.None,
					Name = "panelBar",
					//Width = 50,
					Font = new Font("Arial Narrow", 8, FontStyle.Regular),
					//BorderStyle = BorderStyle.Fixed3D,
					//BackColor = Color.Red,
					TabStop = false,
				};
				panelIPaletteImage.Controls.Add(panelBar);

				// Panel en el que se representa la leyenda de la paleta de colores
				pbIPaletteLegend = new Panel
				{
					Dock = vertical_ ? DockStyle.Right : DockStyle.Bottom,
					Name = "pbIPaletteLegend",
					//Width = 50,
					//Height = 18,
					Font = new Font("Arial Narrow", 8, FontStyle.Regular),
					//BorderStyle = BorderStyle.Fixed3D,
					Size = new Size(50,20),
					TabStop = false
				};
				panelIPaletteImage.Controls.Add(pbIPaletteLegend);

				legend_ = new CAxis(pbIPaletteLegend, vertical_ ? Constants.AXIS_VERTICAL : Constants.AXIS_HORIZONTAL);
				legend_.SetDecimalPlaces(0);
				legend_.SetUnit(unit_value_);
				legend_.VerticalLegendRight = false;
				legend_.HorizontalLegendUp = true;
				legend_.LegendStartUp = !vertical_;

				// Panel en el que se representa el ScrollBar del umbral inferior
				panelIPaletteTrackBar_Low = new Panel
				{
					Dock = vertical_ ? DockStyle.Left : DockStyle.Bottom,
					Name = "panelIPaletteTrackBar_Low",
					Width = 15,
					Height = 15,
					//BackColor = Color.Aqua,
					//BorderStyle = BorderStyle.Fixed3D,
					TabStop = false
				};
				panelBar.Controls.Add(panelIPaletteTrackBar_Low);

				// ScrollBar inferior
				track_bar_low_ = new TrackBar
				{
					Dock = DockStyle.Fill,
					Name = "track_bar_low_",
					RightToLeft = RightToLeft.Yes,
					RightToLeftLayout = false,
					Maximum = n_entries_ - 1,
					Value = 0,
					Orientation = vertical_ ? Orientation.Vertical : Orientation.Horizontal,
					TickStyle = TickStyle.None,
					TabStop = false
				};
				track_bar_low_.Scroll += new EventHandler(PaletteTrackLow_Scroll);
				track_bar_low_.MouseUp += new MouseEventHandler(PaletteTrackLow_MouseUp);
				panelIPaletteTrackBar_Low.Controls.Add(track_bar_low_);
				//scroll_bar_low_ = new VScrollBar
				//{
				//	Dock = DockStyle.Fill,
				//	Name = "scroll_bar_low_",
				//	Maximum = n_entries_,
				//	Value = n_entries_,
				//	LargeChange = 1,
				//	TabStop = false
				//};
				//scroll_bar_low_.Scroll += PaletteScrollLow_OnChange;
				//panelIPaletteTrackBar_Low.Controls.Add(scroll_bar_low_);

				// Panel en el que se representa el ScrollBar del umbral inferior
				panelIPaletteTrackBar_High = new Panel
				{
					Dock = vertical_ ? DockStyle.Right : DockStyle.Top,
					//BackColor = Color.Aqua,
					Name = "panelIPaletteTrackBar_High",
					Width = 15,
					Height = 15,
					//BorderStyle = BorderStyle.Fixed3D,
					TabStop = false
				};
				panelBar.Controls.Add(panelIPaletteTrackBar_High);

				// ScrollBar superior
				track_bar_high_ = new TrackBar
				{
					Dock = DockStyle.Fill,
					Name = "track_bar_high_",
					Maximum = n_entries_ - 1,
					Value = n_entries_ - 1,
					RightToLeft = RightToLeft.Yes,
					RightToLeftLayout = true,
					Orientation = vertical_ ? Orientation.Vertical : Orientation.Horizontal,
					TickStyle = TickStyle.None,
					TabStop = false
				};
				track_bar_high_.Scroll += new EventHandler(PaletteTrackHigh_Scroll);
				track_bar_high_.MouseUp += new MouseEventHandler(PaletteTrackHigh_MouseUp);
				panelIPaletteTrackBar_High.Controls.Add(track_bar_high_);
				//scroll_bar_high_ = new VScrollBar
				//{
				//	Dock = DockStyle.Fill,
				//	Name = "scroll_bar_low_",
				//	Maximum = n_entries_,
				//	Value = 0,
				//	LargeChange = 1,
				//	TabStop = false
				//};
				//scroll_bar_high_.Scroll += PaletteScrollHigh_OnChange;
				//panelIPaletteTrackBar_High.Controls.Add(scroll_bar_high_);

				// Panel en el que se representa el ScrollBar del umbral inferior
				panelCanvas = new Panel
				{
					Dock = DockStyle.Fill,
					//BackColor = Color.Aqua,
					Name = "panelCanvas",
					//BorderStyle = BorderStyle.Fixed3D,
					TabStop = false
				};
				panelBar.SizeChanged += new EventHandler(PictureBox_SizeChanged);
				panelBar.Controls.Add(panelCanvas);

				// Panel en el que se representa el valor máximo de la paleta de colores
				panel_palette_high_ = new Panel
				{
					Dock = vertical_ ? DockStyle.Top : DockStyle.Left,
					Name = "panel_palette_high_",
					BorderStyle = BorderStyle.None,
					Size = new Size(10, 10),
					TabStop = false
				};
				panelCanvas.Controls.Add(panel_palette_high_);

				// PictureBox en el que se representa el valor máximo de la paleta de colores
				//picture_box_palette_high_ = new PictureBox
				//{
				//	//SizeMode = PictureBoxSizeMode.AutoSize,
				//	Dock = vertical_ ? DockStyle.Top : DockStyle.Left,
				//	Name = "picture_box_palette_high_",
				//	//BackColor = Color.White,
				//	TabIndex = 0,
				//	BorderStyle = BorderStyle.None,
				//	Size = new Size(10, 10),
				//	TabStop = false
				//};
				//((ISupportInitialize)(picture_box_palette_high_)).BeginInit();
				//((ISupportInitialize)(picture_box_palette_high_)).EndInit();
				//picture_box_palette_high_.Paint += new PaintEventHandler(PictureBoxHigh_Paint);
				//panelCanvas.Controls.Add(picture_box_palette_high_);

				// Panel en el que se representa la paleta de colores
				//panel_palette_ = new Panel
				//{
				//	Dock = DockStyle.Fill,
				//	Name = "panel_palette_",
				//	BackColor = Color.Red,
				//	BorderStyle = BorderStyle.None,
				//	Size = new Size(10, 10),
				//	TabStop = false
				//};
				//panel_palette_.MouseMove += new MouseEventHandler(PictureBox_MouseMove);
				//panel_palette_.MouseDown += new MouseEventHandler(PictureBox_MouseDown);
				//panel_palette_.MouseUp += new MouseEventHandler(PictureBox_MouseUp);
				//panel_palette_.MouseWheel += new MouseEventHandler(PictureBox_MouseWheel);
				//panelCanvas.Controls.Add(panel_palette_);

				// PictureBox en el que se representa la paleta de colores
				picture_box_palette_ = new PictureBox
				{
					SizeMode = PictureBoxSizeMode.AutoSize,
					Dock = DockStyle.Fill,
					Name = "picture_box_palette_",
					//BackColor = Color.White,
					TabIndex = 0,
					TabStop = false
				};
				((ISupportInitialize)(picture_box_palette_)).BeginInit();
				((ISupportInitialize)(picture_box_palette_)).EndInit();
				picture_box_palette_.Paint += new PaintEventHandler(PictureBox_Paint);
				//picture_box_palette_.SizeChanged += new EventHandler(PictureBox_SizeChanged);
				picture_box_palette_.MouseMove += new MouseEventHandler(PictureBox_MouseMove);
				picture_box_palette_.MouseDown += new MouseEventHandler(PictureBox_MouseDown);
				picture_box_palette_.MouseUp += new MouseEventHandler(PictureBox_MouseUp);
				picture_box_palette_.MouseWheel += new MouseEventHandler(PictureBox_MouseWheel);
				//picture_box_palette_.MouseClick += new MouseEventHandler(PictureBox_MouseClick);
				panelCanvas.Controls.Add(picture_box_palette_);

				// Panel en el que se representa el valor máximo de la paleta de colores
				panel_palette_low_ = new Panel
				{
					Dock = vertical_ ? DockStyle.Bottom : DockStyle.Right,
					Name = "panel_palette_low_",
					BorderStyle = BorderStyle.None,
					Size = new Size(10, 10),
					TabStop = false
				};
				panelCanvas.Controls.Add(panel_palette_low_);

				// Panel en el que se representa el valor mínimo de la paleta de colores
				//picture_box_palette_low_ = new PictureBox
				//{
				//	//SizeMode = PictureBoxSizeMode.AutoSize,
				//	Dock = vertical_ ? DockStyle.Bottom : DockStyle.Right,
				//	Name = "picture_box_palette_low_",
				//	//BackColor = Color.White,
				//	TabIndex = 0,
				//	BorderStyle = BorderStyle.None,
				//	Size = new Size(10,10),
				//	TabStop = false
				//};
				//((ISupportInitialize)(picture_box_palette_low_)).BeginInit();
				//((ISupportInitialize)(picture_box_palette_low_)).EndInit();
				//picture_box_palette_low_.Paint += new PaintEventHandler(PictureBoxLow_Paint);
				//panelCanvas.Controls.Add(picture_box_palette_low_);

				// Panel en el que se representa el color del límite superior de la paleta
				panelColor_High = new Panel
				{
					Dock = vertical_ ? DockStyle.Top : DockStyle.Left,
					Name = "panelColor_High",
					Height = 12,
					BackColor = HighColor,
					TabStop = false,					
					BorderStyle = BorderStyle.Fixed3D,
					ContextMenu = new ContextMenu(),
				};
				panelColor_High.MouseDown += new MouseEventHandler(ColorLimit_MouseDown);
				panelColor_High.ContextMenu.MenuItems.Add("Enabled");
				panelColor_High.ContextMenu.MenuItems[panelColor_High.ContextMenu.MenuItems.Count - 1].Click += new EventHandler(HighColorEnabledEvent);
				panelBar.Controls.Add(panelColor_High);

				// Panel en el que se representa el color del límite superior de la paleta
				panelColor_Low = new Panel
				{
					Dock = vertical_ ? DockStyle.Bottom : DockStyle.Right,
					Name = "panelColor_Low",
					Height = 12,
					BackColor = LowColor,
					TabStop = false,
					BorderStyle = BorderStyle.Fixed3D,
					ContextMenu = new ContextMenu(),
				};
				panelColor_Low.MouseDown += new MouseEventHandler(ColorLimit_MouseDown);
				panelColor_Low.ContextMenu.MenuItems.Add("Enabled");
				panelColor_Low.ContextMenu.MenuItems[panelColor_Low.ContextMenu.MenuItems.Count - 1].Click += new EventHandler(LowColorEnabledEvent);
				panelBar.Controls.Add(panelColor_Low);

				ResizePanelMain();
			}
		}
		// -----------------------------------------------------------------------------
		/**

		*/
		// -----------------------------------------------------------------------------
		public void SetPaletteHighColorEnabled(bool data)
		{
			high_color_enabled_ = data;
			if (panelColor_High != null && panelColor_High.ContextMenu != null) 
				panelColor_High.ContextMenu.MenuItems[panelColor_High.ContextMenu.MenuItems.Count - 1].Checked = data;
			UpdatePalette();
		}
		// -----------------------------------------------------------------------------
		/**

		*/
		// -----------------------------------------------------------------------------
		public void SetPaletteLowColorEnabled(bool data)
		{
			low_color_enabled_ = data;
			if (panelColor_Low != null && panelColor_Low.ContextMenu != null)
				panelColor_Low.ContextMenu.MenuItems[panelColor_Low.ContextMenu.MenuItems.Count - 1].Checked = data;
			UpdatePalette();
		}
		// -----------------------------------------------------------------------------
		/**

		*/
		// -----------------------------------------------------------------------------
		public void SetPaletteHighColor(Color color)
		{
			high_color_ = color;
			if (panelColor_High != null) panelColor_High.BackColor = color;
			UpdatePalette();
		}
		// -----------------------------------------------------------------------------
		/**

		*/
		// -----------------------------------------------------------------------------
		public void SetPaletteLowColor(Color color)
		{
			low_color_ = color;
			if (panelColor_Low != null) panelColor_Low.BackColor = color;
			UpdatePalette();
		}
		// -----------------------------------------------------------------------------
		/**

		*/
		// -----------------------------------------------------------------------------
		protected void PaletteVisible(bool data)
		{
			if (panelMain != null) panelMain.Visible = data;
		}
		// -----------------------------------------------------------------------------
		/**

		*/
		// -----------------------------------------------------------------------------
		public bool PaletteVisible()
		{
			bool result = false;

			if (panelMain != null) result = panelMain.Visible;
			return result;
		}
		// -----------------------------------------------------------------------------
		/**

		*/
		// -----------------------------------------------------------------------------
		private Color InvertedColor(Color color)
		{
			return Color.FromArgb(255 - color.R, 255 - color.G, 255 - color.B);
		}
		// -----------------------------------------------------------------------------
		/**

		*/
		// -----------------------------------------------------------------------------
		public void ResizePanelMain()
		{
			legend_.Resize();
			if (vertical_)
			{
				panelMain.Width = pbIPaletteLegend.Width + panelIPaletteTrackBar_High.Width + panelIPaletteTrackBar_Low.Width + 20;
				open_file_button_.Left = comboBox_LoadPalette.Right - open_file_button_.Width;
				open_file_button_.Top = comboBox_LoadPalette.Bottom + 1;
				cb_palette_invert.Top = comboBox_LoadPalette.Bottom + 2;
				cb_palette_not.Top = cb_palette_invert.Bottom;
				panelIPaletteConfig.Height = cb_palette_not.Bottom;
			}
			else
			{
				//panelMain.Width = pbIPaletteLegend.Width + panelIPaletteTrackBar_High.Width + panelIPaletteTrackBar_Low.Width + 20;
				comboBox_LoadPalette.Width = 70;
				comboBox_LoadPalette.Height = comboBox_LoadPalette.Width + open_file_button_.Width;
				comboBox_LoadPalette.Height = open_file_button_.Height + 3;
				combobox_interpolator_.Height = comboBox_LoadPalette.Height;

				comboBox_LoadPalette.Top = 0;
				comboBox_LoadPalette.Left = 0;

				combobox_interpolator_.Left = comboBox_LoadPalette.Left;
				combobox_interpolator_.Top = comboBox_LoadPalette.Bottom + 1;

				open_file_button_.Left = comboBox_LoadPalette.Right;
				open_file_button_.Top = comboBox_LoadPalette.Top;
				combobox_interpolator_.Width = open_file_button_.Right;

				//cb_palette_invert.Left = open_file_button_.Right + 3;
				//cb_palette_not.Left = cb_palette_invert.Left;
				//cb_palette_invert.Top = combobox_interpolator_.Top + 3;
				//cb_palette_not.Top = comboBox_LoadPalette.Top + 3;

				//panelIPaletteConfig.Width = cb_palette_invert.Right > cb_palette_not.Right ? cb_palette_invert.Right : cb_palette_not.Right;
				cb_palette_invert.Left = 3;
				cb_palette_not.Left = cb_palette_invert.Right + 3;
				cb_palette_invert.Top = combobox_interpolator_.Bottom + 3;
				cb_palette_not.Top = cb_palette_invert.Top;

				panelIPaletteConfig.Width = combobox_interpolator_.Right > cb_palette_not.Right ? combobox_interpolator_.Right : cb_palette_not.Right;
				panelIPaletteConfig.Width += 3;

				panelIPaletteThresholdHigh.Left = panelIPaletteConfig.Right;// cb_palette_not.Right > cb_palette_invert.Right ? cb_palette_not.Right : cb_palette_invert.Right;
				panelIPaletteThresholdHigh.Top = 2;// comboBox_LoadPalette.Top;
				panelIPaletteThresholdLow.Left = panelIPaletteThresholdHigh.Left;
				panelIPaletteThresholdLow.Top = panelIPaletteTrackBar_Low.Bottom - panelIPaletteThresholdLow.Height - 2;

				numericPaletteNColors.Left = panelIPaletteThresholdHigh.Left;
				numericPaletteNColors.Top = panelIPaletteThresholdLow.Bottom + 2;
				numericPaletteNColors.Width = panelIPaletteThresholdLow.Width;

				panelIPalette.Width = panelIPaletteThresholdHigh.Right + 3;

				panelColor_High.Width = 20;
				panelColor_Low.Width = panelColor_High.Width;

				panelMain.Height = 70;
			}
		}
		// -----------------------------------------------------------------------------
		/**

		*/
		// -----------------------------------------------------------------------------
		public void SetPaletteColors(Int32 data)
		{
			if (numericPaletteNColors != null)
			{
				data = data <= Convert.ToInt32(numericPaletteNColors.Maximum) ? data : Convert.ToInt32(numericPaletteNColors.Maximum);
				numericPaletteNColors.Value = data > n_entries_ ? n_entries_ : data;
			}
			//ImageResize();
		}
		// -----------------------------------------------------------------------------
		/**

		*/
		// -----------------------------------------------------------------------------
		public void SetPaletteLowThreshold(Int32 data)
		{
			if (track_bar_low_ != null)
			{
				track_bar_low_.Value = data > n_entries_ - 1 ? n_entries_ - 1 : data;
				PaletteThresholdLow_OnChange();
			}
		}
		// -----------------------------------------------------------------------------
		/**

		*/
		// -----------------------------------------------------------------------------
		public void SetPaletteLowThreshold(float data)
		{
			Int32 data_track;

			if (track_bar_low_ != null)
			{
				if (palette_type_ == Constants.PALETTE_PERCENT_dB) data_track = Convert.ToInt32(n_entries_ * Math.Pow(10, data / 20));
				else data_track = Convert.ToInt32(n_entries_ * (data - palette_range_min_value_) / (palette_range_max_value_ - palette_range_min_value_));
				track_bar_low_.Value = data_track > n_entries_ - 1 ? n_entries_ - 1 : data_track;
				PaletteThresholdLow_OnChange();
			}
		}
		// -----------------------------------------------------------------------------
		/**

		*/
		// -----------------------------------------------------------------------------
		public void SetPaletteHighThreshold(Int32 data)
		{
			if (track_bar_high_ != null)
			{
				track_bar_high_.Value = data > n_entries_ - 1 ? n_entries_ - 1 : data;
				PaletteThresholdHigh_OnChange();
			}
		}
		// -----------------------------------------------------------------------------
		/**

		*/
		// -----------------------------------------------------------------------------
		public void SetPaletteHighThreshold(float data)
		{
			Int32 data_track;

			if (track_bar_high_ != null)
			{
				if (palette_type_ == Constants.PALETTE_PERCENT_dB) data_track = Convert.ToInt32(n_entries_ * Math.Pow(10, data / 20));
				else data_track = Convert.ToInt32(n_entries_ * (data - palette_range_min_value_) / (palette_range_max_value_ - palette_range_min_value_));
				track_bar_high_.Value = data_track > n_entries_ - 1 ? n_entries_ - 1 : data_track;
				PaletteThresholdHigh_OnChange();
			}
		}
		// -----------------------------------------------------------------------------
		/**

        */
		// -----------------------------------------------------------------------------
		public void LoadPalette(Bitmap bitmap)
		{
			Int32 idx_palette, idx_color, n_entries_per_color;
			ColorPalette palette;
			Color color;

			if (bitmap == null) return;
			if (palette_color_.Count == 0) return;
			if (numericPaletteNColors == null || numericPaletteNColors.Value == 0) return;
			palette = bitmap.Palette;
			if (palette == null || palette.Entries == null || palette.Entries.Length == 0) return;
			if (palette_color_ == null || palette_color_.Count != palette.Entries.Length) return;

			n_entries_per_color = Convert.ToInt32(palette.Entries.Length / numericPaletteNColors.Value);

			idx_palette = 0;
			if (cb_palette_invert.Checked) idx_color = palette_color_.Count - 1;
			else idx_color = 0;

			// Color inferior	
			if (low_color_enabled_ && track_bar_low_.Value > track_bar_low_.Minimum)
			{
				if (cb_palette_not.Checked) color = high_color_;
				else color = low_color_;
				if (cb_palette_not.Checked) palette.Entries[0] = InvertedColor(color);
				else palette.Entries[0] = color;
				idx_palette++;
			}

			if (cb_palette_invert.Checked)
			{
				for (; idx_palette < palette.Entries.Length && idx_color >= 0; idx_color--, idx_palette++)
				{
					if (cb_palette_not.Checked) palette.Entries[idx_palette] = InvertedColor(palette_color_[idx_color]);
					else palette.Entries[idx_palette] = palette_color_[idx_color];
				}
				//for (; idx_color >= 0; )
				//{
				//	for (i = 0; i < n_entries_per_color && idx_palette < palette.Entries.Length - 1; i++, idx_palette++)
				//	{
				//		if (cb_palette_not.Checked) palette.Entries[idx_palette] = InvertedColor(palette_color_[idx_color]);
				//		else palette.Entries[idx_palette] = palette_color_[idx_color];
				//	}
				//	if (i > 0) idx_color -= i;
				//	else idx_color = -1;
				//}
			}
			else
			{
				for (; idx_palette < palette.Entries.Length && idx_color < palette_color_.Count; idx_color++, idx_palette++)
				{
					if (cb_palette_not.Checked) palette.Entries[idx_palette] = InvertedColor(palette_color_[idx_color]);
					else palette.Entries[idx_palette] = palette_color_[idx_color];
				}
			}

			// Color superior
			if (high_color_enabled_ && track_bar_high_.Value < track_bar_high_.Maximum)
			{
				if (cb_palette_not.Checked) color = low_color_;
				else color = high_color_;
				if (cb_palette_not.Checked) palette.Entries[palette.Entries.Length - 1] = InvertedColor(color);
				else palette.Entries[palette.Entries.Length - 1] = color;
			}

			bitmap.Palette = palette;
		}
		// -----------------------------------------------------------------------------
		/**

        */
		// -----------------------------------------------------------------------------
		public void LoadPalette(Bitmap bitmap, Color color)
		{
			Int32 idx_palette;
			ColorPalette palette;

			if (bitmap == null) return;
			palette = bitmap.Palette;
			if (palette == null || palette.Entries == null || palette.Entries.Length == 0) return;

			for (idx_palette = 0; idx_palette < palette.Entries.Length; idx_palette++) palette.Entries[idx_palette] = color;

			bitmap.Palette = palette;
		}
		// -----------------------------------------------------------------------------
		/**

        */
		// -----------------------------------------------------------------------------
		public void UpdateSample()
		{
			Int32 i, idx_palette, idx_color, n_entries_per_color, n_entries_per_limit_color;
			ColorPalette palette;

			if (palette_color_.Count == 0) return;
			if (numericPaletteNColors == null || numericPaletteNColors.Value == 0) return;
			ImageResize();
			palette = image_palette_.Palette;
			if (palette == null || palette.Entries == null || palette.Entries.Length == 0) return;

			n_entries_per_color = Convert.ToInt32(palette.Entries.Length / numericPaletteNColors.Value);

			// Color inferior	
			idx_palette = 0;
			if (cb_palette_invert.Checked) idx_color = palette_color_.Count - 1;
			else idx_color = 0;
			if (n_entries_per_color > 1) n_entries_per_limit_color = n_entries_per_color / 2;
			else n_entries_per_limit_color = 1;
			//for (; idx_palette < n_entries_per_limit_color; idx_palette++)
			//{
			//	if (low_color_enabled_) palette.Entries[idx_palette] = low_color_;
			//	else
			//	{
			//		if (cb_palette_not.Checked) palette.Entries[idx_palette] = Color.FromArgb(255 - palette_color_[idx_color].R, 255 - palette_color_[idx_color].G, 255 - palette_color_[idx_color].B);
			//		else palette.Entries[idx_palette] = palette_color_[idx_color];
			//	}
			//}
			//for (; idx_palette < n_entries_per_color; idx_palette++)
			//{
			//	if (cb_palette_not.Checked) palette.Entries[idx_palette] = Color.FromArgb(255 - palette_color_[idx_color].R, 255 - palette_color_[idx_color].G, 255 - palette_color_[idx_color].B);
			//	else palette.Entries[idx_palette] = palette_color_[idx_color];
			//}
			//if (cb_palette_invert.Checked) idx_color -= n_entries_per_color;
			//else idx_color += n_entries_per_color;

			if (cb_palette_invert.Checked)
			{
				for (; idx_color >= n_entries_per_color;)
				{
					for (i = 0; i < n_entries_per_color && idx_palette < palette.Entries.Length - 1; i++, idx_palette++)
					{
						if (cb_palette_not.Checked) palette.Entries[idx_palette] = InvertedColor(palette_color_[idx_color]);
						else palette.Entries[idx_palette] = palette_color_[idx_color];
					}
					idx_color -= i;
				}
			}
			else
			{
				for (idx_palette = 0; idx_palette < palette_color_.Count - n_entries_per_color;)
				{
					for (i = 0; i < n_entries_per_color && idx_palette < palette.Entries.Length - 1; i++, idx_palette++)
					{
						if (cb_palette_not.Checked) palette.Entries[idx_palette] = InvertedColor(palette_color_[idx_color]);
						else palette.Entries[idx_palette] = palette_color_[idx_color];
					}
					idx_color += i;
				}
				//for (; idx_color < palette_color_.Count - n_entries_per_color;)
				//{
				//	for (i = 0; i < n_entries_per_color && idx_palette < palette.Entries.Length - 1; i++, idx_palette++)
				//	{
				//		if (cb_palette_not.Checked) palette.Entries[idx_palette] = InvertedColor(palette_color_[idx_color]);
				//		else palette.Entries[idx_palette] = palette_color_[idx_color];
				//	}
				//	idx_color += i;
				//}
			}

			// Color superior
			//if (cb_palette_invert.Checked) idx_color = 0;
			//else idx_color = palette_color_.Count - 1;
			//for (; idx_palette < palette.Entries.Length - n_entries_per_limit_color; idx_palette++)
			//{
			//	if (cb_palette_not.Checked) palette.Entries[idx_palette] = Color.FromArgb(255 - palette_color_[idx_color].R, 255 - palette_color_[idx_color].G, 255 - palette_color_[idx_color].B);
			//	else palette.Entries[idx_palette] = palette_color_[idx_color];
			//}
			//for (; idx_palette < palette.Entries.Length; idx_palette++)
			//{
			//	if (high_color_enabled_) palette.Entries[idx_palette] = high_color_;
			//	else
			//	{
			//		if (cb_palette_not.Checked) palette.Entries[idx_palette] = Color.FromArgb(255 - palette_color_[idx_color].R, 255 - palette_color_[idx_color].G, 255 - palette_color_[idx_color].B);
			//		else palette.Entries[idx_palette] = palette_color_[idx_color];
			//	}
			//}
			image_palette_.Palette = palette;
		}
		// -----------------------------------------------------------------------------
		/**

		*/
		// -----------------------------------------------------------------------------
		public bool LoadPalette(String name)
		{
			bool result = LoadFilePalette(path_ + name);
			
			comboBox_LoadPalette.Text = palette_name_;
			return result;
		}
		// -----------------------------------------------------------------------------
		/**

		*/
		// -----------------------------------------------------------------------------
		public bool LoadFilePalette_PAL(String file_name)
		{
			int value, idx_line = 0, r, g, b;
			string line, str_value = "";
			StreamReader file = null;
			bool result = false;

			try
			{
				file = new StreamReader(file_name);
				palette_sample_.Clear();
				palette_rgb_.Clear();
				palette_color_.Clear();
				while ((line = file.ReadLine()) != null)
				{
					if (line != null)
					{
						if (line.StartsWith("0x")) str_value = line.Substring(2);
						else str_value = line;
						if (!int.TryParse(str_value, NumberStyles.HexNumber, null, out value))
						{
							MessageBox.Show(string.Format("Error Line {0}:{1}", idx_line, line),
												"LoadFilePalette() Error",
												MessageBoxButtons.OK,
												MessageBoxIcon.Error);
							return result;
						}
						else
						{
							palette_sample_.Add(value);
							r = (((value & 0x3F000) >> 12) * 255) / 63;
							g = (((value & 0xFC0) >> 6) * 255) / 63;
							b = ((value & 0x3F) * 255) / 63;
							if (cb_palette_not.Checked)
							{
								r = 255 - r;
								g = 255 - g;
								b = 255 - b;
							}
							palette_rgb_.Add(new T_RGBColor { r = r, g = g, b = b});
						}
						idx_line++;
					}
				}
				result = true;				
				palette_file_name_ = file_name.Substring(path_.Length);
				palette_name_ = Path.GetFileNameWithoutExtension(file_name);
				if (palette_rgb_.Count > 0)
				{
					numericPaletteNColors.Maximum = palette_rgb_.Count;
					numericPaletteNColors.Value = palette_rgb_.Count;
					CreatePaletteColors();
					palette_file_name_ = file_name.Substring(path_.Length);
					palette_name_ = Path.GetFileNameWithoutExtension(file_name);
					result = true;
				}
			}
			catch (Exception excepcion)
			{
				MessageBox.Show(excepcion.ToString(), "LoadFilePalette() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
			}
			finally
			{
				if (file != null) file.Close();
			}
			UpdatePalette();
			comboBox_LoadPalette.Text = palette_name_;
			return result;
		}
		// -----------------------------------------------------------------------------
		/**

		*/
		// -----------------------------------------------------------------------------
		public bool LoadFilePalette_NDTKit(String file_name)
		{
			StreamReader file = null;
			bool result = false;
			XMLPalette_NDTKit xml = new XMLPalette_NDTKit(file_name);

			try
			{
				if (xml != null)
				{
					palette_rgb_.Clear();
					palette_rgb_ = xml.GetAllRGBColors();
					if (palette_rgb_.Count > 0)
					{
						numericPaletteNColors.Maximum = palette_rgb_.Count;
						numericPaletteNColors.Value = palette_rgb_.Count;
						SetPaletteLowColor(xml.GetAllMinColors());
						SetPaletteHighColor(xml.GetAllMaxColors());
						SetPaletteLowColorEnabled(true);
						SetPaletteHighColorEnabled(true);
						CreatePaletteColors();
						palette_file_name_ = file_name.Substring(path_.Length);
						palette_name_ = Path.GetFileNameWithoutExtension(file_name);
						result = true;
					}
				}
			}
			catch (Exception excepcion)
			{
				MessageBox.Show(excepcion.ToString(), "LoadFilePalette() Expection", MessageBoxButtons.OK, MessageBoxIcon.Error);
			}
			finally
			{
				if (file != null) file.Close();
			}
			UpdatePalette();
			comboBox_LoadPalette.Text = palette_name_;
			return result;
		}
		// -----------------------------------------------------------------------------
		/**

		*/
		// -----------------------------------------------------------------------------
		public bool LoadFilePalette(String file_name)
		{
			bool result = false;

			if (File.Exists(file_name))
            {
				if (Path.GetExtension(file_name).ToUpper() == ".TXT") return LoadFilePalette_NDTKit(file_name);
				result = LoadFilePalette_PAL(file_name);
			}
			return result;
		}
		// -----------------------------------------------------------------------------
		/**

        */
		// -----------------------------------------------------------------------------
		public void UpdatePalette()
		{
			Color color;

			color = high_color_;
			if (high_color_enabled_)
			{
				if (cb_palette_invert.Checked) color = low_color_;
				else color = high_color_;
			}
			else if (palette_color_.Count > 0)
			{
				if (cb_palette_invert.Checked) color = palette_color_[0];
				else color = palette_color_[palette_color_.Count - 1];
			}
			if (cb_palette_not.Checked) panel_palette_high_.BackColor = InvertedColor(color);// LoadPalette(image_palette_high_, InvertedColor(color));
			else panel_palette_high_.BackColor = color;//LoadPalette(image_palette_high_, color);

			color = low_color_;
			if (low_color_enabled_)
			{
				if (cb_palette_invert.Checked) color = low_color_;
				else color = low_color_;
			}
			else if (palette_color_.Count > 0)
			{
				if (cb_palette_invert.Checked) color = palette_color_[palette_color_.Count - 1];
				else color = palette_color_[0];
			}
			if (cb_palette_not.Checked) panel_palette_low_.BackColor = InvertedColor(color); //LoadPalette(image_palette_low_, InvertedColor(color));
			else panel_palette_low_.BackColor = color;//LoadPalette(image_palette_low_, color);

			LoadPalette(image_palette_);
			LoadPalette(image_);
			Render();
			Paint();

            pallette_bytes_.Clear();
			if (image_ != null)
			{
                foreach (Color c in image_.Palette.Entries)
                {
                    pallette_bytes_.Add(c.R);
                    pallette_bytes_.Add(c.G);
                    pallette_bytes_.Add(c.B);
                }
            }

            if (EventUpdatePalette != null) EventUpdatePalette(this, EventArgs.Empty);
		}
		// -----------------------------------------------------------------------------
		/**

		*/
		// -----------------------------------------------------------------------------
		public void SetPaletteSignalAmplitude(float range_min, float range_max)
		{
			palette_range_min_signal_ = range_min;
			palette_range_max_signal_ = range_max;
			if (legend_ != null) legend_.Config(palette_range_min_value_, palette_range_max_value_);
			PaletteThresholdLow_OnChange();
			PaletteThresholdHigh_OnChange();
			//legend_.Config(range_min, range_max);
			UpdateSignalAmplitude();
			ResizePanelMain();
		}
		// -----------------------------------------------------------------------------
		/**

*/
		// -----------------------------------------------------------------------------
		public void SetPaletteRangeValue(float range_min_value, float range_max_value)
		{
			palette_range_min_value_ = range_min_value;
			palette_range_max_value_ = range_max_value;
			if (legend_ != null) legend_.Config(range_min_value, range_max_value);
			PaletteThresholdLow_OnChange();
			PaletteThresholdHigh_OnChange();
			//UpdatePalette();
		}
		// -----------------------------------------------------------------------------
		/**

*/
		// -----------------------------------------------------------------------------
		public void SetPaletteUnitValue(String data)
		{
			unit_value_ = data;
			if (legend_ != null)
			{
				legend_.SetUnit(unit_value_);
				legend_.Config(palette_range_min_value_, palette_range_max_value_);
			}
			PaletteThresholdLow_OnChange();
			PaletteThresholdHigh_OnChange();
		}
		// -----------------------------------------------------------------------------
		/**

*/
		// -----------------------------------------------------------------------------
		void SetPaletteRangeValueAmplitude(bool log_dynamic_range_enable=false)
		{
			if (log_dynamic_range_enable)
			{
				SetPaletteRangeValue(dynamic_range_, 0);
				SetPaletteUnitValue("db");
			}
			else
			{
				if (palette_acq_mode_ == Constants.PALETTE_RF) SetPaletteRangeValue(-50, 50);
				else SetPaletteRangeValue(0, 100);
				SetPaletteUnitValue("%");
			}
		}
		// -----------------------------------------------------------------------------
		/**

*/
		// -----------------------------------------------------------------------------
		void SetAcqMode(int data)
		{
			if (data != palette_acq_mode_)
			{
				palette_acq_mode_ = data;
				if (palette_acq_mode_ == Constants.PALETTE_RF) SetPaletteRangeValue(-50, 50);
				else SetPaletteRangeValue(0, 100);
				//UpdatePalette();

			}
			//if (!rf_palette_db_enabled && data == 0)
			//{
			//	if (rb_palette_percent_ != NULL) rb_palette_percent_->Checked = true;
			//	if (rb_palette_db_ != NULL) rb_palette_db_->Enabled = false;
			//	if (rb_palette_percent_ != NULL) rb_palette_percent_->OnClick(NULL);
			//}
			//else if (rb_palette_db_ != NULL) rb_palette_db_->Enabled = true;

			SetPaletteRangeValueAmplitude();
		}
		// -----------------------------------------------------------------------------
		/**

		*/
		// -----------------------------------------------------------------------------
		private void ImageResize()
		{
			float threshold;

			if (track_bar_high_ != null) threshold = 1 - (float)(track_bar_high_.Value + 1) / n_entries_;
			else threshold = 1;

			if (vertical_) panel_palette_high_.Height = threshold > 0 ? Convert.ToInt32(panelCanvas.Height * threshold) : min_size_limit_color_;
			else panel_palette_high_.Width = threshold > 0 ? Convert.ToInt32(panelCanvas.Width * threshold) : min_size_limit_color_; ;

			if (track_bar_low_ != null) threshold = (float)(track_bar_low_.Value) / n_entries_;
			else threshold = 1;

			if (vertical_) panel_palette_low_.Height = threshold > 0 ? Convert.ToInt32(panelCanvas.Height * threshold) : min_size_limit_color_;
			else panel_palette_low_.Width = threshold > 0 ? Convert.ToInt32(panelCanvas.Width * threshold) : min_size_limit_color_;

			if (picture_box_palette_.Height > 0 && picture_box_palette_.Width > 0)
			{
				if (vertical_)
				{
					image_palette_ = new Bitmap(picture_box_palette_.Width, picture_box_palette_.Height, PixelFormat.Format8bppIndexed);
					//bitmap_palette_ = image_palette_.LockBits(new Rectangle(0, 0, image_palette_.Width, image_palette_.Height),
					//									ImageLockMode.ReadWrite,
					//									image_palette_.PixelFormat);
					//image_palette_.UnlockBits(bitmap_palette_);
				}
				else
				{
					image_palette_ = new Bitmap(picture_box_palette_.Width, picture_box_palette_.Height, PixelFormat.Format8bppIndexed);
					//bitmap_palette_ = image_palette_.LockBits(new Rectangle(0, 0, image_palette_.Width, image_palette_.Height),
					//									ImageLockMode.ReadWrite,
					//									image_palette_.PixelFormat);
					//image_palette_.UnlockBits(bitmap_palette_);
				}
			}
			//if (picture_box_palette_high_.Height > 0 && picture_box_palette_high_.Width > 0)
			//{
			//	if (vertical_)
			//	{
			//		image_palette_high_ = new Bitmap(picture_box_palette_high_.Width, n_entries_, PixelFormat.Format8bppIndexed);
			//		bitmap_palette_high_ = image_palette_high_.LockBits(new Rectangle(0, 0, image_palette_high_.Width, image_palette_high_.Height),
			//											ImageLockMode.ReadWrite,
			//											image_palette_high_.PixelFormat);
			//		image_palette_high_.UnlockBits(bitmap_palette_high_);
			//	}
			//	else
			//	{
			//		image_palette_high_ = new Bitmap(n_entries_, picture_box_palette_high_.Height, PixelFormat.Format8bppIndexed);
			//		bitmap_palette_high_ = image_palette_high_.LockBits(new Rectangle(0, 0, image_palette_high_.Width, image_palette_high_.Height),
			//											ImageLockMode.ReadWrite,
			//											image_palette_high_.PixelFormat);
			//		image_palette_high_.UnlockBits(bitmap_palette_high_);
			//	}
			//}
			//if (picture_box_palette_low_.Height > 0 && picture_box_palette_low_.Width > 0)
			//{
			//	if (vertical_)
			//	{
			//		image_palette_low_ = new Bitmap(picture_box_palette_low_.Width, n_entries_, PixelFormat.Format8bppIndexed);
			//		//bitmap_palette_low_ = image_palette_low_.LockBits(new Rectangle(0, 0, image_palette_low_.Width, image_palette_low_.Height),
			//		//									ImageLockMode.ReadWrite,
			//		//									image_palette_low_.PixelFormat);
			//		//image_palette_low_.UnlockBits(bitmap_palette_low_);
			//	}
			//	else
			//	{
			//		//image_palette_low_ = new Bitmap(picture_box_palette_low_.Width, picture_box_palette_low_.Height, PixelFormat.Format8bppIndexed);
			//		//bitmap_palette_low_ = image_palette_low_.LockBits(new Rectangle(0, 0, image_palette_low_.Width, image_palette_low_.Height),
			//		//									ImageLockMode.ReadWrite,
			//		//									image_palette_low_.PixelFormat);
			//		//image_palette_low_.UnlockBits(bitmap_palette_low_);
			//	}
			//}
		}
		// -----------------------------------------------------------------------------
		/**

		*/
		// -----------------------------------------------------------------------------
		private void Render()
		{
			//Render_ThresholdHigh();
			Render_Palette();
			//Render_ThresholdLow();
		}
		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		public void Paint()
		{
			if (picture_box_palette_ != null) picture_box_palette_.Invalidate();
			//if (picture_box_palette_high_ != null) picture_box_palette_high_.Invalidate();
			//if (picture_box_palette_low_ != null) picture_box_palette_low_.Invalidate();
			if (legend_ != null) legend_.Paint();
		}
		// -----------------------------------------------------------------------------
		/**

		*/
		// -----------------------------------------------------------------------------
		[MethodImplAttribute(MethodImplOptions.AggressiveInlining)]
		public void Render_Palette()
		{
			Int32 idx_pixel, idx_stride, idx_height, idx_palette;
			BitmapData bitmap = null;
			Byte[] pixels = null;
			Byte color;
			float pixel, dec_pixel;

			if (image_palette_ == null) return;

			bitmap = image_palette_.LockBits(new Rectangle(0, 0, image_palette_.Width, image_palette_.Height), ImageLockMode.ReadWrite, image_palette_.PixelFormat);
			pixels = new byte[bitmap.Stride * image_palette_.Height];

			if (vertical_)
			{
				//bitmap = image_palette_.LockBits(new Rectangle(0, 0, image_palette_.Width, image_palette_.Height), ImageLockMode.ReadWrite, image_palette_.PixelFormat);

				//// Create byte array to copy pixel values
				//pixels = new byte[bitmap.Stride * image_palette_.Height];

				dec_pixel = (float)n_entries_ / (float)image_palette_.Height;
				for (idx_pixel = 0, pixel = n_entries_; pixel > 1 + dec_pixel && idx_pixel < pixels.Length; pixel -= dec_pixel)
				{
					idx_palette = Convert.ToInt32(pixel);
					idx_palette = idx_palette > 255 ? 255 : idx_palette;
					idx_palette = idx_palette < 0 ? 0 : idx_palette;
					color = Convert.ToByte(idx_palette);
					for (idx_stride = 0; idx_stride < bitmap.Stride && idx_pixel < pixels.Length; idx_stride++, idx_pixel++)
						pixels[idx_pixel] = color;
				}
				for (; idx_pixel < pixels.Length; idx_pixel++)
					pixels[idx_pixel] = 0;
			}
			else
			{
				dec_pixel = (float)n_entries_ / (float)bitmap.Stride;
				for (idx_stride = 0, pixel = n_entries_ - 1; pixel >= 0 && idx_stride < bitmap.Stride; pixel -= dec_pixel, idx_stride++)
				{
					idx_palette = Convert.ToInt32(pixel);
					idx_palette = idx_palette > 255 ? 255 : idx_palette;
					idx_palette = idx_palette < 0 ? 0 : idx_palette;
					color = Convert.ToByte(idx_palette);
					for (idx_pixel = idx_stride, idx_height = 0; idx_height < bitmap.Height && idx_pixel < pixels.Length; idx_height++, idx_pixel += bitmap.Stride)
						pixels[idx_pixel] = color;
				}
				//for (idx_pixel = 0; idx_pixel < pixels.Length; idx_pixel++)
				//	pixels[idx_pixel] = 128;
			}

			// Copy data from byte array to pointer
			if (bitmap.Stride * bitmap.Height == pixels.Length)
				Marshal.Copy(pixels, 0, bitmap.Scan0, pixels.Length);

			image_palette_.UnlockBits(bitmap);
		}
		// -----------------------------------------------------------------------------
		/**

		*/
		// -----------------------------------------------------------------------------
		public Int32 GetPaletteNColors()
		{
			if (numericPaletteNColors == null) return n_entries_;
			return Convert.ToInt32(numericPaletteNColors.Value);
		}
		// -----------------------------------------------------------------------------
		/**
		 
		*/
		// -----------------------------------------------------------------------------
		//[MethodImplAttribute(MethodImplOptions.AggressiveInlining)]
		//private void PictureBoxHigh_Paint(object sender, PaintEventArgs e)
		//{
		//	if (image_palette_high_ != null)
		//	{
		//		e.Graphics.InterpolationMode = System.Drawing.Drawing2D.InterpolationMode.NearestNeighbor;
		//		e.Graphics.DrawImage(image_palette_high_, e.ClipRectangle);
		//	}
		//}
		// -----------------------------------------------------------------------------
		/**
		 
		*/
		// -----------------------------------------------------------------------------
		[MethodImplAttribute(MethodImplOptions.AggressiveInlining)]
		private void PictureBox_Paint(object sender, PaintEventArgs e)
		{
			if (image_palette_ != null)
			{
				e.Graphics.InterpolationMode = System.Drawing.Drawing2D.InterpolationMode.NearestNeighbor;
				e.Graphics.DrawImage(image_palette_, e.ClipRectangle);
			}
		}
		// -----------------------------------------------------------------------------
		/**
		 
		*/
		// -----------------------------------------------------------------------------
		//[MethodImplAttribute(MethodImplOptions.AggressiveInlining)]
		//private void PictureBoxLow_Paint(object sender, PaintEventArgs e)
		//{
		//	if (image_palette_low_ != null)
		//	{
		//		e.Graphics.InterpolationMode = System.Drawing.Drawing2D.InterpolationMode.NearestNeighbor;
		//		e.Graphics.DrawImage(image_palette_low_, e.ClipRectangle);
		//	}
		//}
		// -----------------------------------------------------------------------------
		/**

		*/
		// -----------------------------------------------------------------------------
		[MethodImplAttribute(MethodImplOptions.AggressiveInlining)]
		private void PictureBox_SizeChanged(object sender, EventArgs e)
		{
			ImageResize();
			UpdatePalette();
		}
		//------------------------------------------------------------------------------
		/**

*/
		//------------------------------------------------------------------------------
		public float GetLowThreshold()
		{
			float result = 0, threshold;

			if (track_bar_low_ != null)
			{
				threshold = (float)(track_bar_low_.Value) / n_entries_;

				if (palette_type_ == Constants.PALETTE_PERCENT_dB)
				{
					if (threshold > 0) result = (float)20 * (float)Math.Log10(threshold);
					else result = (float)20 * (float)Math.Log10(1 / n_entries_);
				}
				else result = palette_range_min_value_ + threshold * (palette_range_max_value_ - palette_range_min_value_);

				//if (track_bar_low_ != null) result = (float)(track_bar_low_.Value) / n_entries_;
				//else result = 1;
			}
			return result;
		}
		//------------------------------------------------------------------------------
		/**

		*/
		//------------------------------------------------------------------------------
		public Int32 GetPaletteLowThreshold()
		{
			if (track_bar_low_ == null) return 0;
			return track_bar_low_.Value;
		}
		//------------------------------------------------------------------------------
		/**

*/
		//------------------------------------------------------------------------------
		public float GetHighThreshold()
		{
		float result = 0, threshold;

			if (track_bar_high_ != null)
			{
				threshold = 1 - (float)(track_bar_high_.Value + 1) / n_entries_;

				if (palette_type_ == Constants.PALETTE_PERCENT_dB)
				{
					if (threshold > 0) result = (float)20 * (float)Math.Log10(threshold);
					else result = (float)20 * (float)Math.Log10(1 / n_entries_);
				}
				else result = palette_range_max_value_ - threshold * (palette_range_max_value_ - palette_range_min_value_);

				//if (track_bar_high_ != null) result = 1 - (float)(track_bar_high_.Value) / n_entries_;
				//else result = 1;
			}
			return result;
		}
		//------------------------------------------------------------------------------
		/**

		*/
		//------------------------------------------------------------------------------
		public Int32 GetPaletteHighThreshold()
		{
			if (track_bar_high_ == null) return 0;
			return track_bar_high_.Value;
		}
		// -----------------------------------------------------------------------------
		/**

*/
		// -----------------------------------------------------------------------------
		void UpdateSignalAmplitude()
		{
			float range_palette = range_max_palette_ - range_min_palette_;

			if (range_palette == 0) a_ = n_entries_;
			else a_ = n_entries_ / (range_max_palette_ - range_min_palette_);
			b_ = -1 * a_ * range_min_palette_;
			INTERP.SetPaletteCoefficients(a_, b_, id_interpolator_);
		}
		// -----------------------------------------------------------------------------
		/**

		*/
		// -----------------------------------------------------------------------------
		private void PaletteThresholdLow_OnChange()
		{
			float threshold;// = GetLowThreshold();

			ImageResize();

			if (track_bar_low_ != null) threshold = (float)(track_bar_low_.Value) / n_entries_;
			else threshold = 1;

			range_min_palette_ = palette_range_min_signal_ + (palette_range_max_signal_ - palette_range_min_signal_) * threshold;
			UpdateSignalAmplitude();
			if (textPaletteThresholdLow != null)
			{
				if (palette_type_ == Constants.PALETTE_PERCENT_dB)
				{
					if (threshold > 0)
						textPaletteThresholdLow.Text = String.Format("{0:0.0} dB", 20 * Math.Log10(threshold));
					else
						textPaletteThresholdLow.Text = String.Format("{0:0.0} dB", 20 * Math.Log10(1 / n_entries_));
				}
				else
				{
					//if (unit_value_ == "KHz")
					//	textPaletteThresholdLow.Text = String.Format("{0:0} {1}",
					//			palette_range_min_value_ + threshold * (palette_range_max_value_ - palette_range_min_value_),
					//			unit_value_);
					//else
						textPaletteThresholdLow.Text = String.Format("{0:0.0} {1}",
								palette_range_min_value_ + threshold * (palette_range_max_value_ - palette_range_min_value_),
								unit_value_);
				}
			}
			palette_changed_ = true;
			UpdatePalette();
		}
		// -----------------------------------------------------------------------------
		/**

		*/
		// -----------------------------------------------------------------------------
		private void PaletteThresholdHigh_OnChange()
		{
			float threshold;

			ImageResize();

			if (track_bar_high_ != null) threshold = 1 - (float)(track_bar_high_.Value + 1) / n_entries_;
			else threshold = 1;

			range_max_palette_ = palette_range_max_signal_ - (palette_range_max_signal_ - palette_range_min_signal_) * threshold;
			UpdateSignalAmplitude();
			if (textPaletteThresholdHigh != null)
			{
				if (palette_type_ == Constants.PALETTE_PERCENT_dB)
				{
					if (threshold > 0)
						textPaletteThresholdHigh.Text = String.Format("{0:0.0} dB", 20 * Math.Log10(threshold));
					else
						textPaletteThresholdHigh.Text = String.Format("{0:0.0} dB", 20 * Math.Log10(1 / n_entries_));
				}
				else
				{
					//if (unit_value_ == "KHz")
					//	textPaletteThresholdHigh.Text = String.Format("{0:0} {1}",
					//												   palette_range_max_value_ - threshold * (palette_range_max_value_ - palette_range_min_value_),
					//												   unit_value_);
					//else
						textPaletteThresholdHigh.Text = String.Format("{0:0.0} {1}",
																	   palette_range_max_value_ - threshold * (palette_range_max_value_ - palette_range_min_value_),
																	   unit_value_);
				}
			}
			palette_changed_ = true;
			UpdatePalette();
		}
		// -----------------------------------------------------------------------------
		/**

		*/
		// -----------------------------------------------------------------------------
		private void PaletteTrackLow_Scroll(object sender, EventArgs e)
		{
			if (track_bar_low_.Value > track_bar_low_maximum_) track_bar_low_.Value = track_bar_low_maximum_;
			else PaletteThresholdLow_OnChange();
			if (EventUpdatePalette != null) EventUpdatePalette(this, EventArgs.Empty);
		}
		// -----------------------------------------------------------------------------
		/**

		*/
		// -----------------------------------------------------------------------------
		private void PaletteTrackLow_MouseUp(object sender, EventArgs e)
		{
			track_bar_high_maximum_ = track_bar_low_.Maximum - track_bar_low_.Value;
		}
		// -----------------------------------------------------------------------------
		/**

		*/
		// -----------------------------------------------------------------------------
		//private void PaletteScrollLow_OnChange(object sender, ScrollEventArgs e)
		//{
		//	PaletteThresholdLow_OnChange();
		//	//if (!scroll_bar_high_value_saved_)
		//	//{
		//	//	scroll_bar_high_value_ = scroll_bar_high_.Value;
		//	//	scroll_bar_high_value_saved_ = true;
		//	//}
		//	//scroll_bar_high_.Maximum = scroll_bar_low_.Value;
		//	//if (scroll_bar_high_value_saved_ && scroll_bar_high_value_ != scroll_bar_high_.Value && scroll_bar_high_value_ <= scroll_bar_high_.Maximum)
		//	//	scroll_bar_high_.Value = scroll_bar_high_value_;
		//}
		// -----------------------------------------------------------------------------
		/**

		*/
		// -----------------------------------------------------------------------------
		//private void PaletteScrollHigh_OnChange(object sender, ScrollEventArgs e)
		//{
		//	PaletteThresholdHigh_OnChange();
		//	if (!scroll_bar_low_value_saved_)
		//	{
		//		scroll_bar_low_value_ = scroll_bar_low_.Value;
		//		scroll_bar_low_value_saved_ = true;
		//	}
		//	scroll_bar_low_.Maximum = n_entries_ - scroll_bar_high_.Value;
		//	if (scroll_bar_low_value_saved_ && scroll_bar_low_value_ != scroll_bar_low_.Value && scroll_bar_low_value_ <= scroll_bar_low_.Maximum)
		//		scroll_bar_low_.Value = scroll_bar_low_value_;

		//}
		// -----------------------------------------------------------------------------
		/**

		*/
		// -----------------------------------------------------------------------------
		private void PaletteTrackHigh_Scroll(object sender, EventArgs e)
		{
			if (track_bar_high_.Maximum - track_bar_high_.Value > track_bar_high_maximum_)
				track_bar_high_.Value = track_bar_high_.Maximum - track_bar_high_maximum_;
			else PaletteThresholdHigh_OnChange();
			if (EventUpdatePalette != null) EventUpdatePalette(this, EventArgs.Empty);
		}
		// -----------------------------------------------------------------------------
		/**

		*/
		// -----------------------------------------------------------------------------
		private void PaletteTrackHigh_MouseUp(object sender, EventArgs e)
		{
			track_bar_low_maximum_ = track_bar_high_.Value;
		}
		// -----------------------------------------------------------------------------
		/**

		*/
		// -----------------------------------------------------------------------------
		private void numericPaletteNColors_ValueChanged(object sender, EventArgs e)
		{
			CreatePaletteColors();
		}
		// -----------------------------------------------------------------------------
		/**

		*/
		// -----------------------------------------------------------------------------
		private void CreatePaletteColors()
		{
			int idx_color, i, j, r, g, b, n_palette_color, n_color;
			int n_data, quotient = 0, remainder = 0;
			List<Color> colors = new List<Color>();
			List<Color> colors_high = new List<Color>();
			List<int> entries = new List<int>();

			if (palette_rgb_.Count > 0 && numericPaletteNColors.Value > 0 && numericPaletteNColors.Value <= palette_rgb_.Count)
			{
				n_palette_color = palette_rgb_.Count;
				n_color = Convert.ToInt32(numericPaletteNColors.Value);

				quotient = Math.DivRem(n_palette_color, n_color, out remainder);
				n_data = (n_color - remainder) / 2;
				for (i = j = 0; i < n_palette_color && j < n_data; j++, i += quotient)
				{
					r = palette_rgb_[i].r;
					g = palette_rgb_[i].g;
					b = palette_rgb_[i].b;
					colors.Add(Color.FromArgb(r, g, b));
				}
				for (j = 0; i < n_palette_color && j < remainder; j++, i += (quotient + 1))
				{
					r = palette_rgb_[i].r;
					g = palette_rgb_[i].g;
					b = palette_rgb_[i].b;
					colors.Add(Color.FromArgb(r, g, b));
				}
				idx_color = i;
				for (i = n_palette_color - 1, j = 0; i >= idx_color && j < n_color; j++, i -= quotient)
				{
					r = palette_rgb_[i].r;
					g = palette_rgb_[i].g;
					b = palette_rgb_[i].b;
					colors_high.Add(Color.FromArgb(r, g, b));
				}
				for (i = colors_high.Count - 1; i >= 0; i--) colors.Add(colors_high[i]);

				quotient = Math.DivRem(n_entries_, n_color, out remainder);
				n_data = (n_color - remainder) / 2;
				for (i = j = 0; i < n_entries_ && j < n_data; j++, i += quotient) entries.Add(i + quotient);
				for (j = 0; i < n_entries_ && j < remainder; j++, i += (quotient + 1)) entries.Add(i + quotient);
				for (j = 0; i < n_entries_ && j < n_entries_; j++, i += quotient) entries.Add(i + quotient);

				palette_color_.Clear();
				for (i = j = 0; i < entries.Count - 1 && i < colors.Count; i++)
				{
					for (; j < n_entries_ && j < entries[i]; j++)
					{
						palette_color_.Add(colors[i]);
					}
				}
				for (; j < n_entries_; j++)
				{
					palette_color_.Add(colors[colors.Count - 1]);
				}
				UpdatePalette();
			}
		}
		// -----------------------------------------------------------------------------
		/**

		*/
		// -----------------------------------------------------------------------------
		private void cb_palette_not_CheckedChanged(object sender, EventArgs e)
		{
			UpdatePalette();
		}
		// -----------------------------------------------------------------------------
		/**

		*/
		// -----------------------------------------------------------------------------
		private void cb_palette_invert_CheckedChanged(object sender, EventArgs e)
		{
			UpdatePalette();
		}
		// -----------------------------------------------------------------------------
		/**

		*/
		// -----------------------------------------------------------------------------
		private void open_file_button_Click(object sender, EventArgs e)
		{
			String current_dir = Directory.GetCurrentDirectory();

			//open_file_dialog_.Filter = "UT-View Files (*.pal)|*.pal| TXT Files Files (*.txt)|*.txt";
			open_file_dialog_.Filter = "Palette Files |*.pal;*.txt";
			open_file_dialog_.Title = "Load Palette File";
			open_file_dialog_.InitialDirectory = path_;
			if (open_file_dialog_.ShowDialog() == DialogResult.OK && open_file_dialog_.FileName != "")
			{
				LoadFilePalette(open_file_dialog_.FileName);
			}
			Directory.SetCurrentDirectory(current_dir);
		}
		// -----------------------------------------------------------------------------
		/**

		*/
		// -----------------------------------------------------------------------------
		private void HighColorEnabledEvent(object sender, EventArgs e)
		{
			((MenuItem)sender).Checked = !((MenuItem)sender).Checked;
			SetPaletteHighColorEnabled(((MenuItem)sender).Checked);
			//UpdatePalette();
		}
		// -----------------------------------------------------------------------------
		/**

		*/
		// -----------------------------------------------------------------------------
		private void LowColorEnabledEvent(object sender, EventArgs e)
		{
			((MenuItem)sender).Checked = !((MenuItem)sender).Checked;
			SetPaletteLowColorEnabled(((MenuItem)sender).Checked);
			//UpdatePalette();
		}
		// -----------------------------------------------------------------------------
		/**

		*/
		// -----------------------------------------------------------------------------
		private void comboBox_LoadPalette_SelectedIndexChanged(object sender, EventArgs e)
		{
			LoadPalette(((ComboBox)sender).Text + ".pal");
		}
		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		private void ColorLimit_MouseDown(object sender, MouseEventArgs e)
		{
			ColorDialog color_dialog;

			if (e.Button == MouseButtons.Left)
			{
				color_dialog = new ColorDialog();
				// Keeps the user from selecting a custom color.
				color_dialog.AllowFullOpen = false;
				// Allows the user to get help. (The default is false.)
				color_dialog.ShowHelp = true;
				// Sets the initial color select to the current text color.
				//color_dialog_.Color = textBox1.ForeColor;

				// Update the text box color if the user clicks OK 
				if (color_dialog.ShowDialog() == DialogResult.OK)
				{
					if (((Panel)sender).Name.Contains("Low")) SetPaletteLowColor(color_dialog.Color);
					else SetPaletteHighColor(color_dialog.Color);
				}
			}
		}
		// -----------------------------------------------------------------------------
		/**

		*/
		// -----------------------------------------------------------------------------
		[MethodImplAttribute(MethodImplOptions.AggressiveInlining)]
		private void PictureBox_MouseMove(object sender, MouseEventArgs e)
		{
			Int32 track;

			picture_box_palette_.MouseMove -= PictureBox_MouseMove;
			if (track_bar_low_.Value > track_bar_low_.Minimum || track_bar_high_.Value < track_bar_high_.Maximum)
			{
				picture_box_palette_.Cursor = Cursors.Hand;
				if (picture_box_palette_click_)
				{ 
					if (vertical_) track = picture_box_palette_position_up_click_ - (Int32)Math.Round((float)track_bar_low_.Maximum * (float)(e.Y - picture_box_palette_pixel_click_) / picture_box_palette_.Height);
					else track = picture_box_palette_position_up_click_ - (Int32)Math.Round((float)track_bar_low_.Maximum * (float)(e.X - picture_box_palette_pixel_click_) / picture_box_palette_.Width);
					track = track < track_bar_high_.Maximum ? track : track_bar_high_.Maximum;
					track = track > track_bar_high_.Minimum ? track : track_bar_high_.Minimum;
					track = track - picture_box_palette_position_diff_click_ < 0 ? picture_box_palette_position_diff_click_ : track;
					track_bar_high_.Value = track;
					track = track_bar_high_.Value - picture_box_palette_position_diff_click_;
					track = track < track_bar_low_.Maximum ? track : track_bar_low_.Maximum;
					track = track > track_bar_low_.Minimum ? track : track_bar_low_.Minimum;
					track_bar_low_.Value = track;
					PaletteThresholdHigh_OnChange();
					PaletteThresholdLow_OnChange();
				}
			}
			else picture_box_palette_.Cursor = Cursors.Default;
			picture_box_palette_.MouseMove += new MouseEventHandler(PictureBox_MouseMove);
		}
		// -----------------------------------------------------------------------------
		/**

		*/
		// -----------------------------------------------------------------------------
		[MethodImplAttribute(MethodImplOptions.AggressiveInlining)]
		private void PictureBox_MouseDown(object sender, MouseEventArgs e)
		{
			picture_box_palette_.MouseDown -= PictureBox_MouseDown;
			if (track_bar_low_.Value > track_bar_low_.Minimum || track_bar_high_.Value < track_bar_high_.Maximum)
			{
				switch (e.Button)
				{
					case MouseButtons.Left:
						//picture_box_palette_.Cursor = Cursors.Hand;
						picture_box_palette_click_ = true;
						if (vertical_) picture_box_palette_pixel_click_ = e.Y;
						else picture_box_palette_pixel_click_ = e.X;
						picture_box_palette_position_up_click_ = track_bar_high_.Value;
						picture_box_palette_position_diff_click_ = track_bar_high_.Value - track_bar_low_.Value;
						break;
					case MouseButtons.Right:
						break;
				}
			}
			picture_box_palette_.MouseDown += new MouseEventHandler(PictureBox_MouseDown);
		}
		// -----------------------------------------------------------------------------
		/**

		*/
		// -----------------------------------------------------------------------------
		//[MethodImplAttribute(MethodImplOptions.AggressiveInlining)]
		//private void PictureBox_MouseClick(object sender, MouseEventArgs e)
		//{
		//	picture_box_palette_.MouseClick -= PictureBox_MouseClick;
		//	switch (e.Button)
		//	{
		//		case MouseButtons.Left:
		//			picture_box_palette_.Cursor = Cursors.Default;
		//			break;

		//		case MouseButtons.Right:
		//			break;
		//	}
		//	picture_box_palette_.MouseClick += new MouseEventHandler(PictureBox_MouseClick);
		//}
		// -----------------------------------------------------------------------------
		/**

		*/
		// -----------------------------------------------------------------------------
		[MethodImplAttribute(MethodImplOptions.AggressiveInlining)]
		private void PictureBox_MouseUp(object sender, MouseEventArgs e)
		{
			picture_box_palette_.MouseUp -= PictureBox_MouseUp;
			picture_box_palette_.Cursor = Cursors.Default;
			picture_box_palette_click_ = false;
			picture_box_palette_.MouseUp += new MouseEventHandler(PictureBox_MouseUp);
		}
		// -----------------------------------------------------------------------------
		/**

		*/
		// -----------------------------------------------------------------------------
		[MethodImplAttribute(MethodImplOptions.AggressiveInlining)]
		private void PictureBox_MouseWheel(object sender, MouseEventArgs e)
		{
		}

		#region Public Event

		public event EventHandler EventUpdatePalette = null;

		#endregion Public Event

		#endregion
	}
}

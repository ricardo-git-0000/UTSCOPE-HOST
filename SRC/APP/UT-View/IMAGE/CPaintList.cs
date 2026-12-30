using UTSCOPE_Wrapper;
using UTGraph;
using System;
using System.Collections.Generic;
using System.Linq;
using System.Text;
using System.Threading.Tasks;
using System.Windows.Forms;
using UTView.TOOLS;
using System.Drawing;
using UTGraph.TOOLS;

namespace UTView.IMAGE
{
	public class CPaintList
	{
		#region Fields

		private List<CPaint> paint_ = new List<CPaint>();
		Func<Int32, Int32, Int32, Int32> app_update_acquisition_data_ = null;

        Panel panel_ascan_ = null;
		Panel panel_bscan_ = null;
		Panel panel_cscan_ = null;

		Int32 panel_ascan_height_min_ = 100;
		Int32 panel_ascan_width_min_ = 100;
		bool panel_ascan_dock_top_ = false;

		Int32 panel_bscan_height_min_ = 100;
		Int32 panel_bscan_width_min_ = 100;
		bool panel_bscan_dock_top_ = false;

		Int32 panel_cscan_height_min_ = 100;
		Int32 panel_cscan_width_min_ = 100;
		bool panel_cscan_dock_top_ = false;

		Int32 image_type_ = -1;
		DockStyle image_dock_ = DockStyle.None;

		private String xml_img_file_ = null;

		private CView view_ = null;

		private bool enabled_cscan_tabs_ = false;
		private bool enabled_vertical_ascan_ = true;

		private Action stop_ = null;
		private Action start_ = null;

		#endregion Fields

		#region Properties

		public Panel PanelAScan { get => panel_ascan_; }
		public Panel PanelBScan { get => panel_bscan_; }
		public Panel PanelCScan { get => panel_cscan_; }

		public CView View { get => view_; }

		public List<CPaint> VCH { get => paint_; }

		public Int32 Count { get => paint_.Count; }

		public bool GetEnabledAScanMultipleRows { get => panel_ascan_dock_top_; }

		#endregion Properties

		#region Public Methods

		// -----------------------------------------------------------------------------
		/**

        */
		// -----------------------------------------------------------------------------
		public CPaintList(String xml_img_file)
        {
			xml_img_file_ = xml_img_file;

			panel_ascan_ = new Panel
			{
				Dock = DockStyle.Fill,
				Name = "panel_ascan_",
				AutoScroll = true,
				TabIndex = 0,
				BorderStyle = BorderStyle.None,
				TabStop = false,
			};
			panel_ascan_.Resize += new EventHandler(PanelResized);

			panel_bscan_ = new Panel
			{
				Dock = DockStyle.Fill,
				Name = "panel_bscan_",
				AutoScroll = true,
				TabIndex = 0,
				BorderStyle = BorderStyle.None,
				TabStop = false
			};
			panel_bscan_.Resize += new EventHandler(PanelResized);

			panel_cscan_ = new Panel
			{
				Dock = DockStyle.Fill,
				Name = "panel_cscan_",
				AutoScroll = true,
				TabIndex = 0,
				BorderStyle = BorderStyle.None,
				TabStop = false
			};
			panel_cscan_.Resize += new EventHandler(PanelResized);

			view_ = new CView(UTSCOPE.RangeHWGatesNumber(), UTSCOPE.RangeSWGatesNumber());//, UpdateView);
			view_.EventUpdateView += UpdateView;
			view_.EventUpdateMeasureCursor_1 += UpdateView_MeasureCursor_1;
			view_.EventUpdateMeasureCursor_2 += UpdateView_MeasureCursor_2;
			view_.EventUpdateHWGates += UpdateView_HWGates;
			view_.EventUpdateSWGates += UpdateView_SWGates;
		}
		// -----------------------------------------------------------------------------
		/**

		*/
		// -----------------------------------------------------------------------------
		public Int32 SetUpdateAppPaintFunctionEnabled(bool data, Int32 id_vch)
		{
			if (id_vch < 0)
			{
				foreach (CPaint item in paint_)
				{
					item.SetUpdateAppPaintFunctionEnabled(data);
				}
			}
			else if (id_vch > paint_.Count)
			{
				paint_[id_vch].SetUpdateAppPaintFunctionEnabled(data);
			}
			return 0;
		}
		// -----------------------------------------------------------------------------
		/**

		*/
		// -----------------------------------------------------------------------------
		public Int32 Update(Int32 id_vch = -1)
		{
			Int32 result;

			if (id_vch < 0)
			{
				foreach (CPaint item in paint_)
				{
					if ((result = item.Update()) < 0) return -1;
				}
			}
			else if (id_vch < paint_.Count)
			{
				if ((result = paint_[id_vch].Update()) < 0) return -1;
			}
			return 0;
		}
		// -----------------------------------------------------------------------------
		/**

        */
		// -----------------------------------------------------------------------------
		public Int32 UpdatePaint(Int32 id_vch = -1)
		{
			Int32 result = 0;

			if (id_vch < 0)
			{
				foreach (CPaint item in paint_)
				{
					if ((result = item.UpdatePaint()) < 0) return -1;
				}
			}
			else if (id_vch < paint_.Count)
			{
				if ((result = paint_[id_vch].UpdatePaint()) < 0) return -1;
			}
			return result;
		}
		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		public void SelectCursos_Visible(bool data)
		{
			foreach (CPaint item in paint_) item.SelectCursos_Visible(data);
		}
		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		public void SetUnit(string data)
		{
			foreach (CPaint item in paint_) item.SetUnit(data);
		}
		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		public void SetStopStartAction(Action stop, Action start)
		{
			stop_ = stop;
			start_ = start;
			foreach (CPaint item in paint_) item.SetStopStartAction(stop, start);
		}       
		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		public bool GetSelecetedGate(Int32 id_paint, ref Int32 id, ref bool hw, ref String name)
		{
			bool result = false;
			if (id_paint < paint_.Count)
			{
				name = paint_[id_paint].GetSelecetedGate(ref id, ref hw);
				result = true;
			}
			return result;
		}
		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		public Color HWGate_Color(Int32 id_gate)
		{
			Color result = Color.Blue;

			if (view_ != null) result = view_.HWGate_Color(id_gate);
			return result;
		}
		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		public void HWGate_Color(Color color, Int32 id_gate)
		{
			if (view_ != null) view_.HWGate_Color(color, id_gate);
		}
		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		public Color SWGate_Color(Int32 id_gate)
		{
			Color result = Color.Blue;

			if (view_ != null) result = view_.SWGate_Color(id_gate);
			return result;
		}
		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		public void SWGate_Color(Color color, Int32 id_gate)
		{
			if (view_ != null) view_.SWGate_Color(color, id_gate);
		}
		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		public void UpdateView(object s, EventArgs e)
		{
			foreach (CPaint item in paint_)
			{
				item.UpdateView(view_);
			}
			UpdateXML(xml_img_file_);
		}
		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		public void UpdateView_MeasureCursor_1(object s, EventArgs e)
		{
			foreach (CPaint item in paint_)
			{
				item.UpdateView_MeasureCursor_1(view_);
			}
			UpdateXML(xml_img_file_);
		}
		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		public void UpdateView_MeasureCursor_2(object s, EventArgs e)
		{
			foreach (CPaint item in paint_)
			{
				item.UpdateView_MeasureCursor_2(view_);
			}
			UpdateXML(xml_img_file_);
		}
		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		public void UpdateView_HWGates(object s, EventArgs e)
		{
			foreach (CPaint item in paint_)
			{
				item.UpdateView_HWGates(view_);
			}
			UpdateXML(xml_img_file_);
		}
		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		public void UpdateView_SWGates(object s, EventArgs e)
		{
			foreach (CPaint item in paint_)
			{
				item.UpdateView_SWGates(view_);
			}
			UpdateXML(xml_img_file_);
		}
		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		public void UpdateXML(String xml_file)
		{
			Int32 i;
			XMLViewConfiguration xml = new XMLViewConfiguration(xml_file);

			if (xml != null)
			{
				for (i = paint_.Count - 1; i >= 0; i--)
				{
					paint_[i].UpdateXML(ref xml);
				}
			}
		}
		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		public void UpdateXML(ref XMLViewConfiguration xml)
		{
			Int32 i;

			if (xml != null)
			{
				for (i = paint_.Count - 1; i >= 0; i--)
				{
					paint_[i].UpdateXML(ref xml);
				}
			}
		}
		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		public void KeyPress(char key_char)
		{
			foreach (CPaint item in paint_)
			{
				item.KeyPress(key_char);
			}
		}
        // -----------------------------------------------------------------------------
        /**
         
        */
        // -----------------------------------------------------------------------------
        public void AssociatedCursors(bool data)
        {
			Int32 i;

            for (i=0; i<paint_.Count-1; i++)
            {
				if (data)
				{
                    paint_[i].AddImageAssociated_XX(paint_[i + 1]);
                    paint_[i].AddImageAssociated_YY(paint_[i + 1]);
                }
				else
                {
                    paint_[i].RemoveImageAssociated_XX(paint_[i + 1]);
                    paint_[i].RemoveImageAssociated_YY(paint_[i + 1]);
                }
            }
        }
        // -----------------------------------------------------------------------------
        /**
         
        */
        // -----------------------------------------------------------------------------
        public void LoadXML(String xml_file)
		{
			if (xml_file != null)
			{
				foreach (CPaint item in paint_)
				{
					item.LoadXML(xml_file);
				}
			}
		}
        // -----------------------------------------------------------------------------
        /**

		*/
        // -----------------------------------------------------------------------------
        public void APP_UpdateAcquisitionData(Func<Int32, Int32, Int32, Int32> app_func)
        {
			app_update_acquisition_data_ = app_func;
			foreach (CPaint item in paint_) item.APP_UpdateAcquisitionData(app_func);
        }
        // -----------------------------------------------------------------------------
        /**

		*/
        // -----------------------------------------------------------------------------
        public void Add(CPaint paint)
		{
			paint.SetStopStartAction(stop_, start_);
            paint.APP_UpdateAcquisitionData(app_update_acquisition_data_);
            paint_.Add(paint);
            if (paint_.Count == 1) paint_[0].LoadView(view_);
		}
		// -----------------------------------------------------------------------------
		/**

		*/
		// -----------------------------------------------------------------------------
		public bool Acquiring()
		{
		bool result = false;

			foreach (CPaint item in paint_) result = result ? true : item.Acquiring;
			return result;
		}
		// -----------------------------------------------------------------------------
		/**

		*/
		// -----------------------------------------------------------------------------
		public void Reset()
		{
			foreach (CPaint item in paint_) item.Reset();
		}
		// -----------------------------------------------------------------------------
		/**

        */
		// -----------------------------------------------------------------------------
		public void Clear()
		{
			foreach (CPaint item in paint_) item.Clear();
		}
		// -----------------------------------------------------------------------------
		/**

        */
		// -----------------------------------------------------------------------------
		public void Remove()
		{
			paint_.Clear();
		}
		// -----------------------------------------------------------------------------
		/**

		*/
		// -----------------------------------------------------------------------------
		public Int32 Update()
        {
		Int32 result;

			foreach (CPaint item in paint_)
			{ 
				if ((result = item.Update()) < 0) return -1;
			}
			return 0;
        }
		// -----------------------------------------------------------------------------
		/**

		*/
		// -----------------------------------------------------------------------------
		public Int32 UpdateSignal()
		{
			Int32 result;

			foreach (CPaint item in paint_)
			{
				if ((result = item.UpdateSignal()) < 0) return -1;
			}
			return 0;
		}		
		// -----------------------------------------------------------------------------
		/**

		*/
		// -----------------------------------------------------------------------------
		public Int32 Update_GateStyle()
		{
			Int32 result;

			foreach (CPaint item in paint_)
			{
				if ((result = item.Update_GateStyle()) < 0) return -1;
			}
			return 0;
		}
		// -----------------------------------------------------------------------------
		/**

		*/
		// -----------------------------------------------------------------------------
		public Int32 Update_Gate()
		{
			Int32 result;

			foreach (CPaint item in paint_)
			{
				if ((result = item.Update_Gate()) < 0) return -1;
			}
			return 0;
		}
		// -----------------------------------------------------------------------------
		/**

		*/
		// -----------------------------------------------------------------------------
		public Int32 Update_TGC()
		{
			Int32 result;

			foreach (CPaint item in paint_)
			{
				if ((result = item.Update_TGC()) < 0) return -1;
			}
			return 0;
		}
        // -----------------------------------------------------------------------------
        /**

        */
        // -----------------------------------------------------------------------------
        public Int32 Paint()
        {
			Int32 result;

			foreach (CPaint item in paint_)
			{
				if ((result = item.Paint()) < 0) return -1;
			}
			return 0;
        }
		// -----------------------------------------------------------------------------
		/**

        */
		// -----------------------------------------------------------------------------
		public Int32 Acquire()
		{
			Int32 result = 0;

			foreach (CPaint item in paint_)
			{
				if ((result = item.Acquire()) < 0) return result;
			}
			return result;
		}
		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		public void UpdateVirtualChannelsPosition()
		{
			UpdateVirtualChannelsAScanPosition();
			UpdateVirtualChannelsBScanPosition();
			UpdateVirtualChannelsCScanPosition();
		}
		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		public void UpdateVirtualChannelsAScanPosition()
		{
			while (panel_ascan_.Controls.Count > 0) panel_ascan_.Controls.RemoveAt(0);
			foreach (CPaint item in paint_)
			{
				if (item.PanelAScan != null) panel_ascan_.Controls.Add(item.PanelAScan);
			}
			PanelAScanResized();
		}
		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		public void UpdateVirtualChannelsBScanPosition()
		{
			while (panel_bscan_.Controls.Count > 0) panel_bscan_.Controls.RemoveAt(0);
			foreach (CPaint item in paint_)
			{
				if (item.PanelBScan != null) panel_bscan_.Controls.Add(item.PanelBScan);
			}
			PanelBScanResized();
		}
		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		public void UpdateVirtualChannelsCScanPosition()
		{
			while (panel_cscan_.Controls.Count > 0) panel_cscan_.Controls.RemoveAt(0);
			foreach (CPaint item in paint_)
			{
				if (item.PanelCScan != null) panel_cscan_.Controls.Add(item.PanelCScan);
			}
			PanelCScanResized();
		}
		// -----------------------------------------------------------------------------
		/**

		*/
		// -----------------------------------------------------------------------------
		public void EnabledMaximizedImage(Panel panel, Int32 id_vch, Int32 image_type)
		{
		Panel image_panel = null;

			if (id_vch < paint_.Count && panel != null)
			{
				switch(image_type)
				{
					case CPaint.VERTICAL_ASCAN:
					case CPaint.HORIZONTAL_ASCAN: image_panel = paint_[id_vch].PanelAScan; break;
					case CPaint.BSCAN: image_panel = paint_[id_vch].PanelBScan; break;
					case CPaint.CSCAN_AMPLITUDE:
					case CPaint.CSCAN_POSITION: image_panel = paint_[id_vch].PanelCScan; break;
				}
				if (panel != null)
				{
					while (panel.Controls.Count > 0) panel.Controls.RemoveAt(0);
					image_dock_ = image_panel.Dock;
					image_panel.Dock = DockStyle.Fill;
					panel.Controls.Add(image_panel);
					panel.Visible = true;
					image_type_ = image_type;
				}	
				else panel.Visible = false;
			}
			else panel.Visible = false;
		}
		// -----------------------------------------------------------------------------
		/**

		*/
		// -----------------------------------------------------------------------------
		public void DisabledMaximizedImage(Panel panel)
		{
			if (panel.Controls.Count > 0) panel.Controls[0].Dock = image_dock_;
			UpdateVirtualChannelsPosition();
			//switch (image_type_)
			//{
			//	case CPaint.VERTICAL_ASCAN:
			//	case CPaint.HORIZONTAL_ASCAN: UpdateVirtualChannelsAScanPosition(); break;
			//	case CPaint.BSCAN: UpdateVirtualChannelsBScanPosition(); break;
			//	case CPaint.CSCAN_AMPLITUDE:
			//	case CPaint.CSCAN_POSITION: UpdateVirtualChannelsCScanPosition(); break;
			//}
			panel.Visible = false;
			image_type_ = -1;
		}
		// -----------------------------------------------------------------------------
		/**

		*/
		// -----------------------------------------------------------------------------
		public void EnabledVerticalAScan(bool data)
		{
			enabled_vertical_ascan_ = data;
			foreach (CPaint item in paint_) item.EnabledVerticalAScan(data);
		}
		// -----------------------------------------------------------------------------
		/**

		*/
		// -----------------------------------------------------------------------------
		public bool EnabledVerticalAScan()
		{
			return enabled_vertical_ascan_;
		}
		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		public void EnabledCScanTabs(bool data)
		{
			enabled_cscan_tabs_ = data;
			foreach (CPaint item in paint_) item.SetEnabledCScanTabs(data);
		}
		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		public bool EnabledCScanTabs()
		{
			return enabled_cscan_tabs_;
		}
		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		public void EnabledAScanMultipleRows(bool data)
		{
			panel_ascan_dock_top_ = data;
			PanelAScanResized();
		}
		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		public Int32 GetAScanIndex(Int32 id_vch = 0)
		{
			if (id_vch < paint_.Count) return paint_[id_vch].GetAScanIndex();
			return 0;
		}
		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		public Int32 GetBScanIndex(Int32 id_vch = 0)
		{
			if (id_vch < paint_.Count) return paint_[id_vch].GetBScanIndex();
			return 0;
		}

		#endregion Public Methods

		#region Private Methods

		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		private void PanelAScanResized()
		{
			Int32 i, size, size_min;
			bool min_size = false;

			if (panel_ascan_.Controls.Count > 0)
			{
				if (panel_ascan_dock_top_) size = panel_ascan_.Height / panel_ascan_.Controls.Count;
				else size = panel_ascan_.Width / panel_ascan_.Controls.Count;
				size_min = panel_ascan_dock_top_ ? panel_ascan_height_min_ : panel_ascan_width_min_;
				if (size < size_min)
				{
					min_size = true;
					size = size_min;
				}
				else min_size = false;
				foreach (Panel item in panel_ascan_.Controls) item.Dock = DockStyle.None;
				for (i = 0; i < panel_ascan_.Controls.Count; i++)
				{
					if (!min_size && i == 0) panel_ascan_.Controls[i].Dock = DockStyle.Fill;
					else
					{
						panel_ascan_.Controls[i].Dock = panel_ascan_dock_top_ ? DockStyle.Top : DockStyle.Left;
						if (panel_ascan_dock_top_) panel_ascan_.Controls[i].Height = size;
						else panel_ascan_.Controls[i].Width = size;
					}
				}
			}
		}
		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		private void PanelBScanResized()
		{
			Int32 i, size, size_min;
			bool min_size = false;

			if (panel_bscan_.Controls.Count > 0)
			{
				if (panel_bscan_dock_top_) size = panel_bscan_.Height / panel_bscan_.Controls.Count;
				else size = panel_bscan_.Width / panel_bscan_.Controls.Count;
				size_min = panel_bscan_dock_top_ ? panel_bscan_height_min_ : panel_bscan_width_min_;
				if (size < size_min)
				{
					min_size = true;
					size = size_min;
				}
				else min_size = false;
				foreach (Panel item in panel_bscan_.Controls) item.Dock = DockStyle.None;
				for (i = 0; i < panel_bscan_.Controls.Count; i++)
				{
					if (!min_size && i == 0) panel_bscan_.Controls[i].Dock = DockStyle.Fill;
					else
					{
						panel_bscan_.Controls[i].Dock = panel_bscan_dock_top_ ? DockStyle.Top : DockStyle.Left;
						if (panel_bscan_dock_top_) panel_bscan_.Controls[i].Height = size;
						else panel_bscan_.Controls[i].Width = size;
					}
				}
			}
		}
		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		private void PanelCScanResized()
		{
			Int32 i, size, size_min;
			bool min_size = false;

			if (panel_cscan_.Controls.Count > 0)
			{
				if (panel_cscan_dock_top_) size = panel_cscan_.Height / panel_cscan_.Controls.Count;
				else size = panel_cscan_.Width / panel_cscan_.Controls.Count;
				size_min = panel_cscan_dock_top_ ? panel_cscan_height_min_ : panel_cscan_width_min_;
				if (size < size_min)
				{
					min_size = true;
					size = size_min;
				}
				else min_size = false;
				foreach (Panel item in panel_cscan_.Controls) item.Dock = DockStyle.None;
				for (i = 0; i < panel_cscan_.Controls.Count; i++)
				{
					if (!min_size && i == 0) panel_cscan_.Controls[i].Dock = DockStyle.Fill;
					else
					{
						panel_cscan_.Controls[i].Dock = panel_cscan_dock_top_ ? DockStyle.Top : DockStyle.Left;
						if (panel_cscan_dock_top_) panel_cscan_.Controls[i].Height = size;
						else panel_cscan_.Controls[i].Width = size;
					}
				}
			}
		}

		#endregion Private Methods

		#region Event Handlers

		// -----------------------------------------------------------------------------
		/**
				 
		*/
		// -----------------------------------------------------------------------------
		private void PanelResized(object sender, EventArgs e)
		{
			if (((Panel)sender).Name == "panel_ascan_") PanelAScanResized();
			else if (((Panel)sender).Name == "panel_bscan_") PanelBScanResized();
			else if (((Panel)sender).Name == "panel_cscan_") PanelCScanResized();
		}

		#endregion Event Handlers

	}
}

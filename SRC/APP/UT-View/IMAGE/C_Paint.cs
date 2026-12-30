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

namespace UTView.IMAGE
{
    public class C_Paint
    {
        #region Fields

        private CGraph_AScan ascan_v_ = null;
		private CGraph_AScan ascan_h_ = null;
		private CGraph_BScan bscan_ = null;
		private CGraph_CScan cscan_ = null;
		private bool data_format_rows_ = false;

		private Int32 idx_fl_paint_ = 0;
		private Int32 idx_acq_paint_ = 0;
		private Int32 fl_counter_ = 0;

		private Int32 n_samples_ = 0;
		private Int32 n_ascan_ = 0;
		private Int32 n_lines_aux_ = 0;
		private Int32 n_bscan_lines_ = 0;
		private Int16[] ascan_data_ = null;
		private Int16[] bscan_data_ = null;
		private Int16[] cscan_data_ = null;
		private float[] tgc_time_ = null;
		private float[] tgc_gain_ = null;

        private float acq_start_distance_ = 0;
        private float acq_end_distance_ = 0;
        private float acq_start_time_ = 0;
        private float acq_end_time_ = 0;
        private float distance_resolution_ = 0;
		private Int32 id_vch_;

		private bool end_acquisition_ = false;
		private bool no_paint_ = false;

		XMLConfiguration xml_ = null;

		#endregion Fields

		#region Properties

		public bool EndAcquisition { get => end_acquisition_; }
		public bool NoPaint { get => no_paint_; set => no_paint_ = value; }

		#endregion Properties

		#region Public Methods

		// -----------------------------------------------------------------------------
		/**

        */
		// -----------------------------------------------------------------------------
		public C_Paint(String xml_file, Int32 id_vch, Panel panel_ascan_v = null, Panel panel_ascan_h = null, Panel panel_bscan = null, Panel panel_cscan = null)
        {
			id_vch_ = id_vch;
			xml_ = new XMLConfiguration(xml_file);
			if (panel_ascan_v != null)
			{
				ascan_v_ = new CGraph_AScan(panel_ascan_v);				
			}
			if (panel_ascan_v != null)
			{
				ascan_h_ = new CGraph_AScan(panel_ascan_h);
				ascan_h_.OrthogonalDataFormatOrientation = false;
			}
			if (panel_bscan != null)
			{
				bscan_ = new CGraph_BScan(panel_bscan);
				bscan_.SignalAssociated_Vertical = ascan_v_;
				bscan_.InterpolatorSelectVisible(true);
				bscan_.DataFormatRows = data_format_rows_;
			}
			if (panel_cscan != null)
			{
				cscan_ = new CGraph_CScan(panel_cscan);
				cscan_.AspectRatio = false;
			}			
		}
		// -----------------------------------------------------------------------------
		/**

		*/
		// -----------------------------------------------------------------------------
		public void Reset()
		{
			idx_fl_paint_ = 0;
			idx_acq_paint_ = 0;
			end_acquisition_ = false;
		}
		// -----------------------------------------------------------------------------
		/**

        */
		// -----------------------------------------------------------------------------
		public void Clear()
		{
			if (ascan_data_ != null) Array.Clear(ascan_data_, 0, ascan_data_.Length);
			if (bscan_data_ != null) Array.Clear(bscan_data_, 0, bscan_data_.Length);
			if (cscan_data_ != null) Array.Clear(cscan_data_, 0, cscan_data_.Length);
		}

		// -----------------------------------------------------------------------------
		/**

		*/
		// -----------------------------------------------------------------------------
		public Int32 Update()
        {
			Int32 i, result, n_samples, n_hw_gates;
			float[] coordinate_samples_line = null;
			float[] x_coordinate_entry_point_line = null;
			float[] z_coordinate_entry_point_line = null;
			float[] angle_entry_point_line = null;
			CGraph_AScan.T_GateConfig[] gate_config = null;

			//if (bscan_ == null) return 0;
			if ((n_samples = UTSCOPE.GetAScanDataNumber()) <= 0) return -1;
			if ((n_ascan_ = UTSCOPE.GetScanLinesTrigger()) <= 0) return -1;
			if ((n_lines_aux_ = UTSCOPE.GetScanLinesAuxiliar()) <= 0) return -1;

			coordinate_samples_line = new float[n_samples];
			x_coordinate_entry_point_line = Enumerable.Repeat((float)0, n_ascan_).ToArray();
			z_coordinate_entry_point_line = Enumerable.Repeat((float)0, n_ascan_).ToArray();
			angle_entry_point_line = Enumerable.Repeat((float)0, n_ascan_).ToArray();

			if ((result = UTSCOPE.GetSamplesDistance(ref coordinate_samples_line)) < 0) return result;
			if ((result = UTSCOPE.GetTriggerEntryPoint(ref x_coordinate_entry_point_line)) < 0) return result;

			n_samples_ = coordinate_samples_line.Length;
			n_bscan_lines_ = x_coordinate_entry_point_line.Length;

			if (ascan_v_ != null)
			{
				Array.Resize(ref ascan_data_, n_samples_);
				if ((result = ascan_v_.Config(UTSCOPE.RangeMinSignalAmplitude(),
											UTSCOPE.RangeMaxSignalAmplitude(),
											UTSCOPE.RangeMinSignalAmplitude_FSH(),
											UTSCOPE.RangeMaxSignalAmplitude_FSH(),
											acq_start_time_,
											acq_start_distance_,
											acq_end_time_,
											acq_end_distance_,
											coordinate_samples_line)) < 0)
					return result;
				if ((result = ascan_v_.ConfigLine(0, 100, 0, UTSCOPE.GetAcqTime())) < 0) return result;

				n_hw_gates = UTSCOPE.RangeHWGatesNumber();
				gate_config = new CGraph_AScan.T_GateConfig[n_hw_gates];
				for (i=0; i< gate_config.Length; i++)
				{
					gate_config[i].color = Color.Red;
					gate_config[i].pen_width = 1;
					gate_config[i].start_gate.X = UTSCOPE.GetHWGateStartSamples(i);
					gate_config[i].start_gate.Y = UTSCOPE.GetHWGateThresholdAD(i);
					gate_config[i].end_gate.X = UTSCOPE.GetHWGateStartSamples(i) + UTSCOPE.GetHWGateWidthSamples(i);
					gate_config[i].end_gate.Y = UTSCOPE.GetHWGateThresholdAD(i);
					if (xml_ != null)
						xml_.GetControl_AppOptions(String.Format("{0} {1}", TOOLS.Constants.app_HW_GATE, i), out gate_config[i].color, out gate_config[i].pen_width);
				}
				ascan_v_.Config_HWGates(gate_config);
			}
			if (ascan_h_ != null)
			{
				Array.Resize(ref ascan_data_, n_samples_);
				if ((result = ascan_h_.Config(UTSCOPE.RangeMinSignalAmplitude(),
											UTSCOPE.RangeMaxSignalAmplitude(),
											UTSCOPE.RangeMinSignalAmplitude_FSH(),
											UTSCOPE.RangeMaxSignalAmplitude_FSH(),
											acq_start_time_,
											acq_start_distance_,
											acq_end_time_,
											acq_end_distance_,
											coordinate_samples_line)) < 0)
					return result;
				if ((result = ascan_h_.ConfigLine(0, 100, 0, UTSCOPE.GetAcqTime())) < 0) return result;

				n_hw_gates = UTSCOPE.RangeHWGatesNumber();
				gate_config = new CGraph_AScan.T_GateConfig[n_hw_gates];
				for (i = 0; i < gate_config.Length; i++)
				{
					gate_config[i].color = Color.Red;
					gate_config[i].pen_width = 1;
					gate_config[i].start_gate.X = UTSCOPE.GetHWGateStartSamples(i);
					gate_config[i].start_gate.Y = UTSCOPE.GetHWGateThresholdAD(i);
					gate_config[i].end_gate.X = UTSCOPE.GetHWGateStartSamples(i) + UTSCOPE.GetHWGateWidthSamples(i);
					gate_config[i].end_gate.Y = UTSCOPE.GetHWGateThresholdAD(i);
					if (xml_ != null)
						xml_.GetControl_AppOptions(String.Format("{0} {1}", TOOLS.Constants.app_HW_GATE, i), out gate_config[i].color, out gate_config[i].pen_width);
				}
				ascan_h_.Config_HWGates(gate_config);
			}
			if (bscan_ != null)
			{
				Array.Resize(ref bscan_data_, n_samples_ * n_bscan_lines_);
				if ((result = bscan_.Config(UTSCOPE.RangeMinSignalAmplitude_FSH(),
											UTSCOPE.RangeMaxSignalAmplitude_FSH(),
											x_coordinate_entry_point_line,
											z_coordinate_entry_point_line,
											angle_entry_point_line,
											coordinate_samples_line,
											UTGraph.Constants.SCAN_Square)) < 0)
					return result;
				bscan_.SetSignalAmplitude(UTSCOPE.RangeMinSignalAmplitude(), UTSCOPE.RangeMaxSignalAmplitude());
			}
			if (cscan_ != null)
			{
				Array.Resize(ref cscan_data_, n_lines_aux_ * n_bscan_lines_);
				if ((result = cscan_.Config(UTSCOPE.RangeMinSignalAmplitude_FSH(),
											UTSCOPE.RangeMaxSignalAmplitude_FSH(),
											x_coordinate_entry_point_line,
											z_coordinate_entry_point_line,
											angle_entry_point_line,
											coordinate_samples_line,
											UTGraph.Constants.SCAN_Square)) < 0)
					return result;
				cscan_.SetSignalAmplitude(UTSCOPE.RangeMinSignalAmplitude(), UTSCOPE.RangeMaxSignalAmplitude());
			}

			Clear();
			return 0;
        }
		// -----------------------------------------------------------------------------
		/**

        */
		// -----------------------------------------------------------------------------
		public Int32 Paint()
        {
		Int32 i, j, result, idx_ascan = 0;
		UInt32 index_trigger=0, index_auxiliar=0, n_data = 0;
			
			if (bscan_ != null)
			{
				if (!end_acquisition_)
				{
					if (bscan_data_ != null && bscan_ != null && bscan_data_.Length > 0)
					{
						if ((result = UTSCOPE.GetBufferBScanData(ref bscan_data_, ref n_data)) < 0)
							return result;
					}

					//bscan_.Title = String.Format("Acquisition {0}/{1} - Focal Law {2}/{3}", idx_acq_paint_ + 1, n_prf_acq_, fl_paint + 1, n_fl_);
					bscan_.Render(bscan_data_, n_bscan_lines_, n_samples_);
					bscan_.Paint();
				}

				idx_ascan = bscan_.PositionSelected_X;
			}

			if (ascan_data_ != null && ascan_data_.Length > 0 && idx_ascan >= 0 && (ascan_v_ != null || ascan_h_ != null))
			{
				if ((result = UTSCOPE.GetBufferAScanLastData(ref ascan_data_, ref n_data, ref index_trigger, ref index_auxiliar)) < 0)//(ref bscan_data_, ref n_data)) < 0)
					return result;

				if (ascan_v_ != null)
				{
					ascan_v_.Title = String.Format("A-Scan {0}/{1}", idx_ascan + 1, UTSCOPE.GetScanLinesTrigger());
					ascan_v_.Render(ascan_data_);
					ascan_v_.Paint();
				}
				if (ascan_h_ != null)
				{
					ascan_h_.Title = String.Format("A-Scan {0}/{1}", idx_ascan + 1, UTSCOPE.GetScanLinesTrigger());
					ascan_h_.Render(ascan_data_);
					ascan_h_.Paint();
				}
			}
			return 0;
        }

		#endregion public Methods
	}
}

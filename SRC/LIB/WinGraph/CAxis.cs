using System;
using System.Collections.Generic;
using System.ComponentModel;
using System.Drawing;
using System.Drawing.Imaging;
using System.Linq;
using System.Text;
using System.Threading.Tasks;
using System.Windows.Forms;
using UTGraph.TOOLS;

namespace UTGraph
{
    class CAxis
    {
        #region Fields

        public PictureBox picture_box_ = null;
        public Bitmap image_ = null;
        Graphics graph_ = null;

        private Int32 label_max_x_ = 0;
        private Int32 label_max_y_ = 0;
        private Int32 n_marks_auto_ = 0;

        private Int32 type_ = Constants.AXIS_VERTICAL;
        private Int32 n_marks_ = 10;
        private Int32 offset_start_ = 0;
        private Int32 offset_end_ = 0;
		private Int32 start_position_ = 0; 
		private Int32 end_position_ = 0;
		private Int32 offset_label_ = 0;
        private Int32 size_mark_ = 5;
        private float start_value_ = 0;
        private float end_value_ = 10;
        private Pen pen_legend_ = new Pen(Color.Black, 1);
        private Pen pen_mark_ = new Pen(Color.Black, 1);
        private Font font_ = new Font("Arial", 10, FontStyle.Regular, GraphicsUnit.Pixel);
		private bool vertical_legend_right_ = true;
		private bool horizontal_legend_up_ = true;
		private Int32 decimal_places_ = -1;
		private String format_ = "{0:F1}";
		private String unit_ = "";
		private bool legend_start_up_ = false;

		private List<Label> label_ = null;
		private List<Int32> label_position_ = null;
		private Label label_unit_ = null;

		#endregion Fields

		#region Properties

		public Int32 Width { get => picture_box_.Width - 1; }
        public Int32 OffsetStart { get => offset_start_; }
		public Int32 StartPosition { get => start_position_; }
		public Int32 EndPosition { get => end_position_; }
		public bool VerticalLegendRight { get => vertical_legend_right_;  set => vertical_legend_right_ = value; }
		public bool HorizontalLegendUp { get => horizontal_legend_up_; set => horizontal_legend_up_ = value; }
		public bool LegendStartUp { get => legend_start_up_; set => legend_start_up_ = value; }
		public String Unit { get => unit_; }
		public Int32 DecimalPlaces { get => decimal_places_; }
		public List<Label> Label { get => label_; }
		public List<Int32> LabelPosition { get => label_position_; }

		#endregion Properties

		#region Public Methods

		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		public CAxis(Panel panel_image, Int32 type)
        {
            type_ = type;

            picture_box_ = new PictureBox
            {
                SizeMode = PictureBoxSizeMode.AutoSize,
                Dock = DockStyle.Fill,
                Name = "picture_box_",
                BackColor = Color.White,
                TabIndex = 0,
                TabStop = false
            };
            ((ISupportInitialize)(picture_box_)).BeginInit();
            ((ISupportInitialize)(picture_box_)).EndInit();
			//picture_box_.Paint += new PaintEventHandler(PictureBox_Paint);
			panel_image.Controls.Add(picture_box_);

            label_ = new List<Label>();
			label_position_ = new List<Int32>();
			Config(start_value_, end_value_, n_marks_);
        }
		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		public void SetDecimalPlaces(Int32 data)
		{
			decimal_places_ = data;
			format_ = String.Format("{{0:F{0}}}", decimal_places_);
		}
		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		public void SetUnit(String data)
		{
			unit_ = data;
			if (label_unit_ != null) label_unit_.Text = unit_;
			if (type_ == Constants.AXIS_VERTICAL && label_unit_ == null)
			{
				label_unit_ = new Label
				{
					Text = unit_,
					Font = font_,
					AutoSize = true,
					Margin = new Padding(0, 0, 0, 0),
					Padding = new Padding(0, 0, 0, 0),
					TextAlign = ContentAlignment.MiddleRight,
					BackColor = Color.Transparent
				};
				picture_box_.Controls.Add(label_unit_);
			}
			Resize(true);
		}
		// -----------------------------------------------------------------------------
		/**
			 
		*/
		// -----------------------------------------------------------------------------
		public void Paint()
        {
            picture_box_.Invalidate();
        }
		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		public void Set(float start_value, float end_value, int n_marks)
		{
			float value_inc, value;
			Int32 i;

			n_marks = n_marks < 2 ? 2 : n_marks;
			value_inc = (end_value - start_value) / n_marks;
			if (decimal_places_ < 0)
			{
				if (format_ == "{0:F1}" && value_inc >= 1.5) format_ = "{0:F0}";
				else if (format_ == "{0:F0}" && value_inc <= 0.5) format_ = "{0:F1}";
			}
			//if (n_marks_ + 1 != label_.Count)
			{ 
				picture_box_.Controls.Clear();
                label_.Clear();
                for (i = 0, value = start_value, label_max_x_ = label_max_y_ = 0; i <= n_marks; i++, value += value_inc)
				{
					label_.Add(new Label
					{
						Name = String.Format("CAxisLabel_{0}", i),
						Text = String.Format(format_, value),
						Font = font_,
						AutoSize = true,
						Margin = new Padding(0, 0, 0, 0),
						Padding = new Padding(0, 0, 0, 0),
						TextAlign = ContentAlignment.MiddleRight,
						BackColor = Color.Transparent
					});
					picture_box_.Controls.Add(label_[i]);
					if (i == 0 && Unit != "")
					{
						if (type_ == Constants.AXIS_HORIZONTAL) label_[i].Text += (" " + unit_);
						else if (label_unit_ != null) picture_box_.Controls.Add(label_unit_);
					}

					if (label_[i].Width > label_max_x_) label_max_x_ = label_[i].Width;
					if (label_[i].Height > label_max_y_) label_max_y_ = label_[i].Height;
				}
			}
			//else
   //         {
   //             for (i = 0, value = start_value, label_max_x_ = label_max_y_ = 0; i <= n_marks; i++, value += value_inc)
   //             {
   //                 if (i == 0 && Unit != "" && type_ == Constants.AXIS_HORIZONTAL) label_[i].Text += (" " + unit_);
   //                 if (label_[i].Width > label_max_x_) label_max_x_ = label_[i].Width;
   //                 if (label_[i].Height > label_max_y_) label_max_y_ = label_[i].Height;
   //             }
   //         }
            switch (type_)
            {
                case Constants.AXIS_VERTICAL:
                    if (picture_box_.Parent.Width != label_max_x_ + size_mark_ + offset_label_)
						picture_box_.Parent.Width = label_max_x_ + size_mark_ + offset_label_;
                    break;
                default:
                    offset_label_ = 3;
                    picture_box_.Parent.Height = label_max_y_ + size_mark_ + offset_label_;
                    break;
            }
        }
        // -----------------------------------------------------------------------------
        /**
         
        */
        // -----------------------------------------------------------------------------
        public void Config (float start_value, float end_value, int n_marks=10)
        {
			//if (start_value_ != start_value || end_value_ != end_value || n_marks_ != n_marks)
			{
				if (n_marks < 2) return;
				n_marks_ = n_marks < 2 ? 2 : n_marks;
				n_marks_auto_ = n_marks_;
				start_value_ = start_value;
				end_value_ = end_value;
				AutoMarksNumber(true);
                Set(start_value_, end_value_, n_marks_auto_);
                Resize(true);
			}
        }
        // -----------------------------------------------------------------------------
        /**
         
        */
        // -----------------------------------------------------------------------------
        public Int32 AutoMarksNumber(bool update)
        {
            Int32 n_marks_auto, legend_length;

			switch (type_)
            {
                case Constants.AXIS_VERTICAL:
					legend_length = end_position_ <= 0 ? picture_box_.Height - start_position_ - offset_end_ : end_position_ - start_position_;
					if (legend_length < 0) legend_length = 0;
                    if (label_max_y_ * (n_marks_ + 1) * 2 > legend_length)
                    {
                        n_marks_auto = Convert.ToInt32(Convert.ToSingle(legend_length) / Convert.ToSingle(label_max_y_ * 5 / 2));
                        if (n_marks_auto != n_marks_auto_)
                        {
                            Set(start_value_, end_value_, n_marks_auto);
                            n_marks_auto_ = n_marks_auto < 2 ? 2 : n_marks_auto;
                        }
                    }
                    else if (update || n_marks_ != n_marks_auto_)
                    {
                        Set(start_value_, end_value_, n_marks_);
                        n_marks_auto_ = n_marks_ < 2 ? 2 : n_marks_;
                    }
                    break;
                default:
					//legend_length = picture_box_.Width - offset_start_ - offset_end_ - start_position_ - end_position_;
					//legend_length = end_position_ - start_position_;
					legend_length = end_position_ <= 0 ? picture_box_.Width - start_position_ - offset_end_ : end_position_ - start_position_;
					if (legend_length < 0) legend_length = 0;
                    if ((label_max_x_ * n_marks_ * 3 / 2) > (legend_length))
                    {
                        n_marks_auto = Convert.ToInt32(Convert.ToSingle(((legend_length) * 2) / Convert.ToSingle(label_max_x_ * 3)));
                        n_marks_auto = n_marks_auto < 2 ? 2 : n_marks_auto;
                        if (n_marks_auto != n_marks_auto_)
                        {
                            Set(start_value_, end_value_, n_marks_auto);
                            n_marks_auto_ = n_marks_auto < 2 ? 2 : n_marks_auto;
                        }
                    }
                    else if (update || n_marks_ != n_marks_auto_)
                    {
                        Set(start_value_, end_value_, n_marks_);
                        n_marks_auto_ = n_marks_ < 2 ? 2 : n_marks_;
                    }
                    break;
            }
			return legend_length;
        }
		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		public void SetPosition (Int32 start_position, Int32 end_position)
		{
			if (start_position != start_position_ || end_position != end_position_)
			{
				start_position_ = start_position + offset_start_;
				end_position_ = end_position - offset_end_;
				Resize(true);
			}
		}
		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		public void SetOffset(Int32 offset_start, Int32 offset_end = -1)
		{
			if (offset_start != offset_start_ || (offset_end >= 0 && offset_end != offset_end_))
			{
				start_position_ = start_position_ - offset_start_;
				if (offset_end > 0) end_position_ = end_position_ + offset_end_;
				offset_start_ = offset_start;
				if (offset_end > 0) offset_end_ = offset_end;
				start_position_ = start_position_ + offset_start_;
				if (offset_end > 0) end_position_ = end_position_ - offset_end_;
				Resize(true);
			}
		}
		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		public void SetOffsetStart(Int32 offset_start)
		{
			if (offset_start >= 0 && offset_start != offset_start_)
			{
				start_position_ = start_position_ - offset_start_;
				offset_start_ = offset_start;
				start_position_ = start_position_ + offset_start_;
				Resize(true);
			}
		}
		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		public void SetStartPosition(Int32 start_position, Int32 offset_start)
		{
			if ((start_position >= 0 && start_position != start_position_) || (offset_start >= 0 && offset_start != offset_start_))
			{
				if (start_position >= 0 && offset_start >= 0)
				{
					start_position_ = start_position + offset_start;
					offset_start_ = offset_start;
				}
				else if (start_position >= 0) start_position_ = start_position + offset_start_;
				else
				{
					start_position_ = start_position_ + offset_start;
					offset_start_ = offset_start;
				}
				Resize(true);
			}
		}
		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		public void SetPosition(Int32 start_position, Int32 end_position, Int32 offset_start, Int32 offset_end)
		{
			if (	(start_position >= 0 && start_position != start_position_) ||
					(end_position >= 0 && end_position != end_position_) ||
					(offset_start >= 0 && offset_start != offset_start_) ||
					(offset_end >= 0 && offset_end != offset_end_))
			{
				if (start_position >= 0 && offset_start >= 0)
				{
					start_position_ = start_position + offset_start;
					offset_start_ = offset_start;
				}
				else if (start_position >= 0) start_position_ = start_position + offset_start_;
				else
				{
					start_position_ = start_position_ + offset_start;
					offset_start_ = offset_start;
				}

				if (end_position >= 0 && offset_end >= 0)
				{
					end_position_ = end_position + offset_end;
					offset_end_ = offset_end;
				}
				else if (end_position >= 0) end_position_ = end_position + offset_end_;
				else
				{
					end_position_ = end_position_ + offset_end;
					offset_end_ = offset_end;
				}

				if (type_ == Constants.AXIS_HORIZONTAL) end_position_ += offset_start_;// start_position_;

				Resize(true);
			}
		}

		#endregion Public Methods

		#region Private Methods

		// -----------------------------------------------------------------------------
		/**
 
        */
		// -----------------------------------------------------------------------------
		public void Resize(bool update=false)
        {
			Int32 i, i_label, label_pos_x, label_pos_y, position, legend_length;
			float mark_inc, mark_pos;
			bool disabled_event = false;

			try
            {               
				if (picture_box_.Width <= 0 || picture_box_.Height <= 0) return;
				//if (image_ != null && (picture_box_.Width == image_.Width && picture_box_.Height == image_.Height)) return;
				disabled_event = true;
				picture_box_.Paint -= PictureBox_Paint;

				if (update || image_ == null || image_.Width != picture_box_.Width || image_.Height != picture_box_.Height)
				{
					image_ = new Bitmap(picture_box_.Width, picture_box_.Height, PixelFormat.Format32bppArgb);
					graph_ = Graphics.FromImage(image_);

					switch (type_)
					{
						case Constants.AXIS_VERTICAL:

							AutoMarksNumber(update);
							legend_length = end_position_ <= 0 ? picture_box_.Height - start_position_ - offset_end_ : end_position_ - start_position_;
							mark_inc = Convert.ToSingle((legend_length)) / Convert.ToSingle(n_marks_auto_);

							if (vertical_legend_right_)
								graph_.DrawLine(pen_mark_, picture_box_.Width - 1, 1, picture_box_.Width - 1, picture_box_.Height - 1);
							else
								graph_.DrawLine(pen_mark_, 1, 1, 1, picture_box_.Height - 1);

							label_position_.Clear();
							for (i = 0, mark_pos = picture_box_.Height - start_position_; i < label_.Count; i++, mark_pos -= mark_inc)
							{
								if (legend_start_up_) i_label = label_.Count - i - 1;
								else i_label = i;
								position = Convert.ToInt32(mark_pos);
								position = position >= picture_box_.Height ? picture_box_.Height - 1 : position;
								position = position <= 1 ? 1 : position;
								label_position_.Add(position);

								if (vertical_legend_right_)
									graph_.DrawLine(pen_mark_, picture_box_.Width - size_mark_, position, picture_box_.Width - 1, position);
								else
									graph_.DrawLine(pen_mark_, 1, position, size_mark_, position);

								if (vertical_legend_right_)
								{
									if ((label_pos_x = picture_box_.Width - size_mark_ - label_[i_label].Width - offset_label_) < 0) label_pos_x = 0;
								}
								else
								{
									if ((label_pos_x = size_mark_ + offset_label_) < 0) label_pos_x = 0;
								}
								if ((label_pos_y = Convert.ToInt32(position - label_[i_label].Height / 2)) < 0) label_pos_y = 0;
								if (label_pos_y + label_[i_label].Height > picture_box_.Height) label_pos_y = picture_box_.Height - label_[i_label].Height;

								label_[i_label].Location = new Point(label_pos_x, label_pos_y);
								if (vertical_legend_right_) label_[i_label].TextAlign = ContentAlignment.MiddleLeft;
								else label_[i_label].TextAlign = ContentAlignment.MiddleRight;

								if ((legend_start_up_ && i_label == 0 || !legend_start_up_ && i_label == label_.Count - 1) && Unit != "" && label_unit_ != null)
								{
									label_unit_.Location = new Point(label_pos_x, label_pos_y + label_[i_label].Height - 2);
									if (vertical_legend_right_) label_unit_.TextAlign = ContentAlignment.MiddleLeft;
									else label_unit_.TextAlign = ContentAlignment.MiddleRight;
								}
							}
							break;
						default:
                            AutoMarksNumber(update);
                            legend_length = end_position_ <= 0 ? picture_box_.Width - start_position_ - offset_end_ : end_position_ - start_position_;
							mark_inc = Convert.ToSingle((legend_length)) / Convert.ToSingle(n_marks_auto_);

							if (horizontal_legend_up_)
								graph_.DrawLine(pen_mark_, offset_start_, 1, picture_box_.Width - 1, 1);
							else
								graph_.DrawLine(pen_mark_, offset_start_, picture_box_.Height - 1, picture_box_.Width - 1, picture_box_.Height - 1);

							label_position_.Clear();
                            for (i = 0, mark_pos = start_position_; i < label_.Count; i++, mark_pos += mark_inc)
							{
								if (legend_start_up_) i_label = label_.Count - i - 1;
								else i_label = i;
								position = Convert.ToInt32(mark_pos);
								position = position >= picture_box_.Width ? picture_box_.Width - 1 : position;
								position = position <= 1 ? 1 : position;
								label_position_.Add(position);

								graph_.DrawLine(pen_mark_, position, 1, position, 1 + size_mark_);

								if ((label_pos_x = Convert.ToInt32(mark_pos - label_[i_label].Width / 2)) < 0) label_pos_x = 0;
								if ((label_pos_y = size_mark_ + offset_label_) < 0) label_pos_y = 0;
								if (label_pos_x + label_[i_label].Width > picture_box_.Width)
								{
									label_pos_x = picture_box_.Width - label_[i_label].Width;
									label_[i_label].TextAlign = ContentAlignment.MiddleCenter;
								}
								if (label_pos_y + label_[i_label].Height > picture_box_.Height) label_pos_y = picture_box_.Height - label_[i_label].Height;
                                label_[i_label].Location = new Point(label_pos_x, label_pos_y);
                            }
                            break;
					}
				}
            }
            finally
            {
				if (disabled_event) picture_box_.Paint += new PaintEventHandler(PictureBox_Paint);
            }
        }
		// -----------------------------------------------------------------------------
		/**
         
        */
		// -----------------------------------------------------------------------------
		private void PictureBox_Paint(object sender, PaintEventArgs e)
		{
			//Resize();
			e.Graphics.DrawImage(image_, 0, 0);
		}

		#endregion Private Methods

	}
}

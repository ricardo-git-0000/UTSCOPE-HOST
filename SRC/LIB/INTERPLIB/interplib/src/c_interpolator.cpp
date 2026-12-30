// _____________________________________________________________________________
// ------ L I B R E R I A S   P R O P I A S   D E L   C O M P I L A D O R
// ============================================================================

#include <limits>

// ____________________________________________________________________________
// ------ L I B R E R I A S   P R O P I A S   D E L   P R O Y E C T O
// =============================================================================

#include "c_interpolator.h"
#include "interpolator_error_code.h"
#include "log.h"
#include "utils.h"

// _____________________________________________________________________________
// ------ V A R I A B L E S   G L O B A L E S
// =============================================================================

// _____________________________________________________________________________
// ------ CInterpolator class Methods
// _____________________________________________________________________________
// =============================================================================

// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
CInterpolator::CInterpolator(bool size_ratio, bool orthogonal_data_format_orientation, bool data_format_rows)
{
int i, result;

   handle_ = -1;
   interpolator_updated_ = false;
   enabled_ = false;
   interpolate_ = false;
   zoomed_ = false;
   horizontal_mirror_ = false;
   vertical_mirror_ = false;
   image_filter_mean_ = false;
   image_filter_median_ = false;
   image_filter_median_mean_ = false;
   image_filter_mean_kernel_x_ = 2;
   image_filter_mean_kernel_y_ = 2;
   image_filter_median_kernel_x_ = 2;
   image_filter_median_kernel_y_ = 2;

   a_ = (float)0.004;
   b_ = (float)0;
   sw_gain_ = (float)1;
   signed_data_ = true;
   n_ascan_ = 0, 
   n_samples_ = 0;
   start_range_ = 0;
   zoomed_factor_ = 0;
   zoomed_factor_delta_ = 2;// 0.5;
   x_pixel_center_ = 0;
   y_pixel_center_ = 0;
   x_size_canvas_ = 0;
   y_size_canvas_ = 0;

   interpolator_updated_ = false;
   image_.start_paint_line = 0;
   image_.end_paint_line = n_ascan_ - 1;
   image_.start_paint_sample = 0;
   image_.end_paint_sample = n_samples_ - 1;
   image_.n_paint_lines = image_.end_paint_line - image_.start_paint_line + 1;
   image_.n_paint_samples = image_.end_paint_sample - image_.start_paint_sample + 1;

   image_zoomed_.start_paint_line = 0;
   image_zoomed_.end_paint_line = n_ascan_ - 1;
   image_zoomed_.start_paint_sample = 0;
   image_zoomed_.end_paint_sample = n_samples_ - 1;
   image_zoomed_.n_paint_lines = image_.end_paint_line - image_.start_paint_line + 1;
   image_zoomed_.n_paint_samples = image_.end_paint_sample - image_.start_paint_sample + 1;

   move_image_x_ = 0;
   move_image_y_ = 0;
   last_move_x_ = 0;
   last_move_y_ = 0;

   n_parallel_lines_block_ = 1;

   //SetParallelLines(8, 2);
   SetBeamformer(1, 0);
   
   entry_point_axis_line_.resize(n_ascan_);
   for (i=0; i<(int)entry_point_axis_line_.size(); i++) entry_point_axis_line_[i] = (float)i;
   
   entry_point_axis_data_.resize(n_ascan_);;
   for (i=0; i<(int)entry_point_axis_data_.size(); i++) entry_point_axis_data_[i] = (float)0;
   
   entry_point_angle_.resize(n_ascan_);
   for (i=0; i<entry_point_angle_.size(); i++) entry_point_angle_[i] = (float)0;
   type_ = INTERPOLATOR_SQUARE;

   samples_distance_.resize(n_samples_);   
   for (i=0; i<samples_distance_.size(); i++) samples_distance_[i] = (float)i;

   if ((result = Config (size_ratio, orthogonal_data_format_orientation, data_format_rows)) < 0) 
      {RLOG(result);}

   if ((result = UpdateResizeCanvas()) < 0)
      {RLOG(result);}

   if ((result = UpdateResizeData()) < 0) {RLOG(result);}
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CInterpolator::SetLineToPosition(unsigned short *data, int n_data)
{
   line_to_position_.assign(&data[0], &data[n_data]);
   return EINTP_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CInterpolator::DelPinToChannel(void)
{
   line_to_position_.clear();
   return EINTP_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CInterpolator::Config (bool size_ratio, bool orthogonal_data_format_orientation, bool data_format_rows)
{
   aspect_ratio_ = size_ratio;
   orthogonal_data_format_orientation_ = orthogonal_data_format_orientation;
   data_format_rows_ = data_format_rows;
   return EINTP_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
void CInterpolator::SetInterpolate (bool data)
{
   interpolate_ = data;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CInterpolator::UpdateResizeCanvas (void)
{
int i;
T_Point default_point = {-1, -1};

   image_.updated = false;
   image_zoomed_.updated = false;

   bitmap_.resize(x_size_canvas_ * y_size_canvas_, 0);

   if (!zoomed_)
   {
      if (image_.pixel_to_position_size_1 != x_size_canvas_ || image_.pixel_to_position_size_2 != y_size_canvas_) 
      {
         image_.pixel_to_position.resize(x_size_canvas_);
         for (i=0; i<x_size_canvas_; i++)
         {
            image_.pixel_to_position[i].resize(y_size_canvas_);
            image_.pixel_to_position[i].assign(y_size_canvas_,default_point);
         }
         image_.pixel_to_position_size_1 = x_size_canvas_;
         image_.pixel_to_position_size_2 = y_size_canvas_;
      }
   }
   else
   {
      if (image_zoomed_.pixel_to_position_size_1 != x_size_canvas_ || image_zoomed_.pixel_to_position_size_2 != y_size_canvas_)
      {
         image_zoomed_.pixel_to_position.resize(x_size_canvas_);
         for (i=0; i<x_size_canvas_; i++)
         {
            image_zoomed_.pixel_to_position[i].resize(y_size_canvas_);
            image_zoomed_.pixel_to_position[i].assign(y_size_canvas_,default_point);
         }
         image_zoomed_.pixel_to_position_size_1 = x_size_canvas_;
         image_zoomed_.pixel_to_position_size_2 = y_size_canvas_;
      }
   }

   return EINTP_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CInterpolator::ResizeCanvas (int x_size_canvas, int y_size_canvas)
{
int result;

   x_size_canvas_ = x_size_canvas;
   y_size_canvas_ = y_size_canvas;

   interpolator_updated_ = false;
   if (!enabled_) return EINTP_NONE; 

   if ((result = UpdateResizeCanvas()) < 0) return RLOG(result);

   if (zoomed_)
   {
      if (orthogonal_data_format_orientation_)
      {
         if ((result = InterpolateZoom (image_zoomed_.start_paint_sample, image_zoomed_.end_paint_sample, image_zoomed_.start_paint_line, image_zoomed_.end_paint_line)) < 0)            
            return RLOG(result);
      }
      else
      {
         if ((result = InterpolateZoom (image_zoomed_.start_paint_line, image_zoomed_.end_paint_line, image_zoomed_.start_paint_sample, image_zoomed_.end_paint_sample)) < 0)
            return RLOG(result);
      }      
   }
   else    
   {
      if ((result = InterpolateImage()) < 0) return RLOG(result);
   }
   interpolator_updated_ = true;
   return EINTP_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CInterpolator::MoveImage(int x, int y)
{
int result, diff_x, diff_y, start_x, start_y, end_x, end_y, size_x, size_y, position_x, position_y;
bool flg_change = false;

   if (zoomed_)
   {
      if (x == last_move_x_ && y == last_move_y_) return EINTP_NONE;
      if ((result = GetPixelToPosition(x, y, &position_x, &position_y)) < 0) return RLOG(result);
      diff_x = move_image_x_ - position_x;
      diff_y = move_image_y_ - position_y;
      if (orthogonal_data_format_orientation_)
      {
         if ((start_x = image_zoomed_.start_paint_sample + diff_x) < 0) start_x = 0;
         size_x = image_zoomed_.end_paint_sample - image_zoomed_.start_paint_sample;
         end_x = start_x + size_x;
         if (end_x >= n_samples_)
         {
            end_x = n_samples_ - 1;
            start_x = n_samples_ - size_x - 1;
         }
         if (image_zoomed_.start_paint_sample != start_x)
         {
            flg_change = true;
            image_zoomed_.start_paint_sample = start_x;
         }
         if (image_zoomed_.end_paint_sample != end_x)
         {
            flg_change = true;
            image_zoomed_.end_paint_sample = end_x;
         }

         if ((start_y = image_zoomed_.start_paint_line + diff_y) < 0) start_y = 0;
         size_y = image_zoomed_.end_paint_line - image_zoomed_.start_paint_line;
         end_y = start_y + size_y;
         if (end_y >= n_ascan_)
         {
            end_y = n_ascan_ - 1;
            start_y = n_ascan_ - size_y - 1;
         }
         if (image_zoomed_.start_paint_line != start_y)
         {
            flg_change = true;
            image_zoomed_.start_paint_line = start_y;
         }
         if (image_zoomed_.end_paint_line != end_y)
         {
            flg_change = true;
            image_zoomed_.end_paint_line = end_y;
         }
      }
      else
      {
         if ((start_y = image_zoomed_.start_paint_sample + diff_y) < 0) start_y = 0;
         size_y = image_zoomed_.end_paint_sample - image_zoomed_.start_paint_sample;
         end_y = start_y + size_y;
         if (end_y >= n_samples_)
         {
            end_y = n_samples_ - 1;
            start_y = n_samples_ - size_y - 1;
         }
         if (image_zoomed_.start_paint_sample != start_y)
         {
            flg_change = true;
            image_zoomed_.start_paint_sample = start_y;
         }
         if (image_zoomed_.end_paint_sample != end_y)
         {
            flg_change = true;
            image_zoomed_.end_paint_sample = end_y;
         }

         if ((start_x = image_zoomed_.start_paint_line + diff_x) < 0) start_x = 0;
         size_x = image_zoomed_.end_paint_line - image_zoomed_.start_paint_line;
         end_x = start_x + size_x;
         if (end_x >= n_ascan_)
         {
            end_x = n_ascan_ - 1;
            start_x = n_ascan_ - size_x - 1;
         }
         if (image_zoomed_.start_paint_line != start_x)
         {
            flg_change = true;
            image_zoomed_.start_paint_line = start_x;
         }
         if (image_zoomed_.end_paint_line != end_x)
         {
            flg_change = true;
            image_zoomed_.end_paint_line = end_x;
         }
      }
      if (flg_change)
      {
         if ((result = InterpolateZoom(start_x, end_x, start_y, end_y)) < 0)
            return RLOG(result);
         move_image_x_ = position_x;
         move_image_y_ = position_y;
      }
      last_move_x_ = x;
      last_move_y_ = y;
   }
   return EINTP_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CInterpolator::StartMoveImage(int move_image_x, int move_image_y)
{
   int result;

   if (zoomed_)
   {
      if ((result = GetPixelToPosition(move_image_x, move_image_y, &move_image_x_, &move_image_y_)) < 0) return RLOG(result);
   }
   return EINTP_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CInterpolator::SetSizeData (int n_samples, int n_lines, float start_range, float *entry_point_axis_line, float *entry_point_axis_data, float *entry_point_angle, float *samples_distance)
{
int i;
float data_float;

   if (n_samples > 0 && n_lines > 0)
   {
      zoomed_ = false;
      zoomed_factor_ = 1;

      n_samples_ = n_samples;
      n_ascan_ = n_lines;
      n_data_image_ = n_ascan_ * n_samples_;
      entry_point_axis_line_.assign(&entry_point_axis_line[0], &entry_point_axis_line[n_ascan_]);
      entry_point_axis_data_.assign(&entry_point_axis_data[0], &entry_point_axis_data[n_ascan_]);
      entry_point_angle_.assign(&entry_point_angle[0], &entry_point_angle[n_ascan_]);

      type_ = INTERPOLATOR_SQUARE;
      if (entry_point_angle_.size() > 0)
      {
         if ((data_float=entry_point_angle_[0]) != 0) type_ = INTERPOLATOR_ANGULAR_SQUARE;
         for (data_float=entry_point_angle_[0] ,i=0; type_ != INTERPOLATOR_ANGULAR && i<entry_point_angle_.size(); i++)
         {
            if (data_float != entry_point_angle_[i]) type_ = INTERPOLATOR_ANGULAR;
         }
      }

      start_range_ = start_range;

      samples_distance_.assign(&samples_distance[0], &samples_distance[n_samples_]);
      samples_distance_canvas_.resize(n_ascan_);
      for (i=0; i<samples_distance_canvas_.size(); i++) samples_distance_canvas_[i].resize(n_samples_);
      switch (type_)
      {
         case INTERPOLATOR_ANGULAR:
            entry_point_angle_sin_.resize(entry_point_angle_.size());
            entry_point_angle_cos_.resize(entry_point_angle_.size());
            for (i=0; i<entry_point_angle_.size(); i++)
            {
               entry_point_angle_sin_[i] = (float)sin(entry_point_angle_[i]);
               entry_point_angle_cos_[i] = (float)cos(entry_point_angle_[i]);
            }
            break;

         case INTERPOLATOR_ANGULAR_SQUARE:
            sqr_entry_point_angle_sin_ = (float)sin(entry_point_angle_[0]);
            sqr_entry_point_angle_cos_ = (float)cos(entry_point_angle_[0]);
            sqr_entry_point_axis_data_ = entry_point_axis_data_[0];
            break;
      }
   }
   else return ELOG(charEINTP_Parameter, EINTP_Parameter);

   return EINTP_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CInterpolator::SetSizeData (int n_samples, int n_lines, float start_samples_axis, float resolution_samples_axis, float start_lines_axis, float resolution_lines_axis)
{
int i;

   zoomed_ = false;
   zoomed_factor_ = 1;

   n_samples_ = n_samples;
   n_ascan_ = n_lines;
   n_data_image_ = n_ascan_ * n_samples_;
   entry_point_axis_line_.resize(n_ascan_);
   for (i=0; i<n_ascan_; i++) entry_point_axis_line_[i] = i * resolution_lines_axis + start_lines_axis;
   entry_point_axis_data_.resize(n_ascan_, 0);
   entry_point_angle_.resize(n_ascan_, 0);
   type_ = INTERPOLATOR_SQUARE;
   start_range_ = start_samples_axis;
   samples_distance_.resize(n_samples_);
   for (i=0; i<n_samples_; i++) samples_distance_[i] = i * resolution_samples_axis + start_samples_axis;
   return EINTP_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CInterpolator::UpdateResizeData (void)
{
int i;
T_Interpolator *img = NULL;

   if (sqr_samples_distance_canvas_.size() != n_samples_) sqr_samples_distance_canvas_.resize(n_samples_);

   if (hi.size() != n_ascan_)
   {
      hi.resize(n_ascan_);
      vi.resize(n_ascan_);
      hf.resize(n_ascan_);
      vf.resize(n_ascan_);

      a.resize(n_ascan_);
      b.resize(n_ascan_);

      ai.resize(n_ascan_);
      af.resize(n_ascan_);
      bi.resize(n_ascan_);
      bf.resize(n_ascan_);
      ap.resize(n_ascan_);
   }

   if (!zoomed_) img = &image_;
   else img = &image_zoomed_;

   if (img != NULL)
   {
      if (!orthogonal_data_format_orientation_)
      {
         if (img->position_to_pixel_xy_size_1 != n_ascan_ || img->position_to_pixel_xy_size_2 != n_samples_) 
         {
            img->position_to_pixel_xy.resize(n_ascan_);
            for (i=0; i<n_ascan_; i++) img->position_to_pixel_xy[i].resize(n_samples_);
            img->position_to_pixel_xy_size_1 = n_ascan_;
            img->position_to_pixel_xy_size_2 = n_samples_;
         }

         if (img->position_to_pixel_yx_size_1 != n_samples_ || img->position_to_pixel_yx_size_2 != n_ascan_) 
         {
            img->position_to_pixel_yx.resize(n_samples_);
            for (i=0; i<n_samples_; i++) img->position_to_pixel_yx[i].resize(n_ascan_);
            img->position_to_pixel_yx_size_1 = n_samples_;
            img->position_to_pixel_yx_size_2 = n_ascan_;
         }
      }
      else
      {
         if (img->position_to_pixel_xy_size_1 != n_samples_ || img->position_to_pixel_xy_size_2 != n_ascan_) 
         {
            img->position_to_pixel_xy.resize(n_samples_);
            for (i=0; i<n_samples_; i++) img->position_to_pixel_xy[i].resize(n_ascan_);
            img->position_to_pixel_xy_size_1 = n_samples_;
            img->position_to_pixel_xy_size_2 = n_ascan_;
         }

         if (img->position_to_pixel_yx_size_1 != n_ascan_ || img->position_to_pixel_yx_size_2 != n_samples_) 
         {
            img->position_to_pixel_yx.resize(n_ascan_);
            for (i=0; i<n_ascan_; i++) img->position_to_pixel_yx[i].resize(n_samples_);
            img->position_to_pixel_yx_size_1 = n_ascan_;
            img->position_to_pixel_yx_size_2 = n_samples_;
         }
      }
   }
   return EINTP_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CInterpolator::ResizeData (int n_samples, int n_lines, float start_range, float *entry_point_axis_line, float *entry_point_axis_data, float *entry_point_angle, float *samples_distance)
{
int result;

   if ((result = SetSizeData (n_samples, n_lines, start_range, entry_point_axis_line, entry_point_axis_data, entry_point_angle, samples_distance)) < 0)
      return RLOG(result);

   interpolator_updated_ = false;
   if (!enabled_) return EINTP_NONE; 
   //if ((result = UpdateResizeData ()) < 0) return RLOG(result);
   if ((result = SetBeamformer(n_parallel_lines_, n_beamformers_)) < 0) return RLOG(result);
   //if ((result = InterpolateImage()) < 0) return RLOG(result);
   if (zoomed_)
   {
      if (orthogonal_data_format_orientation_)
      {
         if ((result = InterpolateZoom(image_zoomed_.start_paint_sample, image_zoomed_.end_paint_sample, image_zoomed_.start_paint_line, image_zoomed_.end_paint_line)) < 0)
            return RLOG(result);
      }
      else
      {
         if ((result = InterpolateZoom(image_zoomed_.start_paint_line, image_zoomed_.end_paint_line, image_zoomed_.start_paint_sample, image_zoomed_.end_paint_sample)) < 0)
            return RLOG(result);
      }
   }
   else
   {
      if ((result = InterpolateImage()) < 0) return RLOG(result);
   }
   interpolator_updated_ = true;
   return EINTP_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CInterpolator::ResizeData (int n_samples, int n_lines, float start_samples_axis, float resolution_samples_axis, float start_lines_axis, float resolution_lines_axis)
{
int result;

   if ((result = SetSizeData (n_samples, n_lines, start_samples_axis, resolution_samples_axis, start_lines_axis, resolution_lines_axis)) < 0)
      return RLOG(result);

   interpolator_updated_ = false;
   if (!enabled_) return EINTP_NONE; 
   //if ((result = UpdateResizeData ()) < 0) return RLOG(result);
   if ((result = SetBeamformer(n_parallel_lines_, n_beamformers_)) < 0) return RLOG(result);
   //if ((result = InterpolateImage()) < 0) return RLOG(result);
   if (zoomed_)
   {
      if (orthogonal_data_format_orientation_)
      {
         if ((result = InterpolateZoom(image_zoomed_.start_paint_sample, image_zoomed_.end_paint_sample, image_zoomed_.start_paint_line, image_zoomed_.end_paint_line)) < 0)
            return RLOG(result);
      }
      else
      {
         if ((result = InterpolateZoom(image_zoomed_.start_paint_line, image_zoomed_.end_paint_line, image_zoomed_.start_paint_sample, image_zoomed_.end_paint_sample)) < 0)
            return RLOG(result);
      }
   }
   else
   {
      if ((result = InterpolateImage()) < 0) return RLOG(result);
   }
   interpolator_updated_ = true;
   return EINTP_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CInterpolator::Zoom (int x_pixel_center, int y_pixel_center, float zoomed_factor)
{
int result = EINTP_NONE, change_zoom = 0, n_paint_samples, n_paint_ascan, x_start_position, x_end_position, y_start_position, y_end_position, data_int;
T_Point position_center;

	if (zoomed_factor > 1)
	{
      if ((n_paint_samples = Round32(n_samples_ / (float)(zoomed_factor))) < 2) n_paint_samples = 2;// return EINTP_NONE;
		if ((n_paint_ascan = Round32(n_ascan_ / (float)(zoomed_factor))) < 1) n_paint_samples = 1; //return EINTP_NONE;
      if (!zoomed_) change_zoom = 1;
	}
	else
	{
      zoomed_factor_ = 1;
      if (zoomed_) change_zoom = 1;
      zoomed_ = false;
      return EINTP_NONE;
	}

	x_pixel_center = x_pixel_center < 0 ? x_size_canvas_ / 2 : x_pixel_center;
	y_pixel_center = y_pixel_center < 0 ? y_size_canvas_ / 2 : y_pixel_center;

   if (zoomed_)
   {
      if (x_pixel_center >= image_zoomed_.pixel_to_position.size() || y_pixel_center >= image_zoomed_.pixel_to_position[x_pixel_center].size())
         return EINTP_NONE;
      if (x_pixel_center >= image_zoomed_.pixel_to_position.size() || y_pixel_center >= image_zoomed_.pixel_to_position[x_pixel_center].size())
         return EINTP_NONE;
      position_center = image_zoomed_.pixel_to_position[x_pixel_center][y_pixel_center];
   }
   else
   {
      if (x_pixel_center >= image_.pixel_to_position.size() || y_pixel_center >= image_.pixel_to_position[x_pixel_center].size())
         return EINTP_NONE;
      if (x_pixel_center >= image_.pixel_to_position.size() || y_pixel_center >= image_.pixel_to_position[x_pixel_center].size())
         return EINTP_NONE;
      position_center = image_.pixel_to_position[x_pixel_center][y_pixel_center];
   }

	if (orthogonal_data_format_orientation_)
   {
      if (change_zoom == 0)
      {
         position_center.y += image_zoomed_.start_paint_line;
         position_center.x += image_zoomed_.start_paint_sample;
      }

      data_int = position_center.y - Round32((float)n_paint_ascan / (float)2);
	   if (change_zoom == 1) y_start_position = data_int < 0 ? 0 : data_int;
      else y_start_position = data_int < 0 ? image_zoomed_.start_paint_line : data_int;
      if (change_zoom == 1) y_start_position = y_start_position < n_ascan_ ? y_start_position : n_ascan_ - 1;
      else y_start_position = y_start_position < n_ascan_ ? y_start_position : image_zoomed_.end_paint_line;

	   data_int = position_center.x - Round32((float)n_paint_samples / (float)2);
	   if (change_zoom == 1) x_start_position = data_int < 0 ? 0 : data_int;
      else x_start_position = data_int < 0 ? image_zoomed_.start_paint_sample : data_int;
      if (change_zoom == 1) x_start_position = x_start_position < n_samples_ ? x_start_position : n_samples_ - 1;
      else x_start_position = x_start_position < n_samples_ ? x_start_position : image_zoomed_.end_paint_sample;

	   data_int = y_start_position + n_paint_ascan;
	   if (change_zoom == 1) y_end_position = data_int < 0 || data_int >= n_ascan_ || data_int <= y_start_position ? n_ascan_ - 1 : data_int;
      else y_end_position = data_int < 0 || data_int >= n_ascan_ || data_int <= y_start_position ? image_zoomed_.end_paint_line : data_int;
      if (change_zoom == 1) y_end_position = y_end_position < n_ascan_ ? y_end_position : n_ascan_ - 1;
      else y_end_position = y_end_position < n_ascan_ ? y_end_position : image_zoomed_.end_paint_line;

	   data_int = x_start_position + n_paint_samples;
	   if (change_zoom == 1) x_end_position = data_int < 0 || data_int >= n_samples_ || data_int <= x_start_position ? n_samples_ - 1 : data_int;
      else x_end_position = data_int < 0 || data_int >= n_samples_ || data_int <= x_start_position ? image_zoomed_.end_paint_sample : data_int;
      if (change_zoom == 1) x_end_position = x_end_position < n_samples_ ? x_end_position : n_samples_ - 1;
      else x_end_position = x_end_position < n_samples_ ? x_end_position : image_zoomed_.end_paint_sample;
   }
   else
   {
      if (change_zoom == 0)
      {
         position_center.x += image_zoomed_.start_paint_line;
         position_center.y += image_zoomed_.start_paint_sample;
      }

      data_int = position_center.x - Round32((float)n_paint_ascan / (float)2);
	   if (change_zoom == 1) x_start_position = data_int < 0 ? 0 : data_int;
      else x_start_position = data_int < 0 ? image_zoomed_.start_paint_line : data_int;
      if (change_zoom == 1) x_start_position = x_start_position < n_ascan_ ? x_start_position : n_ascan_ - 1;
      else x_start_position = x_start_position < n_ascan_ ? x_start_position : image_zoomed_.end_paint_line;

	   data_int = position_center.y - Round32((float)n_paint_samples / (float)2);
	   if (change_zoom == 1) y_start_position = data_int < 0 ? 0 : data_int;
      else y_start_position = data_int < 0 ? image_zoomed_.start_paint_sample : data_int;
      if (change_zoom == 1) y_start_position = y_start_position < n_samples_ ? y_start_position : n_samples_ - 1;
      else y_start_position = y_start_position < n_samples_ ? y_start_position : image_zoomed_.end_paint_sample;

	   data_int = x_start_position + n_paint_ascan;
	   if (change_zoom == 1) x_end_position = data_int < 0 || data_int >= n_ascan_ || data_int <= x_start_position ? n_ascan_ - 1 : data_int;
      else x_end_position = data_int < 0 || data_int >= n_ascan_ || data_int <= x_start_position ? image_zoomed_.end_paint_line : data_int;
      if (change_zoom == 1) x_end_position = x_end_position < n_ascan_ ? x_end_position : n_ascan_ - 1;
      else x_end_position = x_end_position < n_ascan_ ? x_end_position : image_zoomed_.end_paint_line;

	   data_int = y_start_position + n_paint_samples;
	   if (change_zoom == 1) y_end_position = data_int < 0 || data_int >= n_samples_ || data_int <= y_start_position ? n_samples_ - 1 : data_int;
      else y_end_position = data_int < 0 || data_int >= n_samples_ || data_int <= y_start_position ? image_zoomed_.end_paint_sample : data_int;
      if (change_zoom == 1) y_end_position = y_end_position < n_samples_ ? y_end_position : n_samples_ - 1;
      else y_end_position = y_end_position < n_samples_ ? y_end_position : image_zoomed_.end_paint_sample;
   }

   zoomed_factor_ = zoomed_factor;
   zoomed_ = true;

   if ((result = UpdateResizeData()) < 0) return RLOG(result);

   if ((result = InterpolateZoom (x_start_position, x_end_position, y_start_position, y_end_position)) < 0)
      return RLOG(result);

   return change_zoom;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CInterpolator::ZoomIn (int x_pixel_center, int y_pixel_center)
{
int result = EINTP_NONE;
   
   if (x_pixel_center > x_pixel_min_ && x_pixel_center < x_pixel_max_ && y_pixel_center > y_pixel_min_ && y_pixel_center < y_pixel_max_)
   {
      if ((result = Zoom (x_pixel_center, y_pixel_center, zoomed_factor_ + zoomed_factor_delta_)) < 0)
         return RLOG(result);
      x_pixel_center_ = x_pixel_center;
      y_pixel_center_ = y_pixel_center;
   }
   return result;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CInterpolator::Zoom(int x_start_position, int x_end_position, int y_start_position, int y_end_position)
{
   int result = EINTP_NONE;

   zoomed_ = true;

   //if ((result = UpdateResizeData()) < 0) return RLOG(result);

   if ((result = InterpolateZoom(x_start_position, x_end_position, y_start_position, y_end_position)) < 0)
      return RLOG(result);

   return EINTP_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CInterpolator::Zoom_X(int x_start_position, int x_end_position)
{
   int y_start_position, y_end_position, result = EINTP_NONE;

   y_start_position = orthogonal_data_format_orientation_ ? image_.start_paint_line : image_.start_paint_sample;
   y_end_position = orthogonal_data_format_orientation_ ? image_.end_paint_line : image_.end_paint_sample;

   zoomed_ = true;

   //if ((result = UpdateResizeData()) < 0) return RLOG(result);

   if ((result = InterpolateZoom(x_start_position, x_end_position, y_start_position, y_end_position)) < 0)
      return RLOG(result);

   return EINTP_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CInterpolator::Zoom_Y(int y_start_position, int y_end_position)
{
   int x_start_position, x_end_position, result = EINTP_NONE;

   x_start_position = orthogonal_data_format_orientation_ ? image_.start_paint_sample : image_.start_paint_line;
   x_end_position = orthogonal_data_format_orientation_ ? image_.end_paint_sample : image_.end_paint_line;

   zoomed_ = true;

   //if ((result = UpdateResizeData()) < 0) return RLOG(result);

   if ((result = InterpolateZoom(x_start_position, x_end_position, y_start_position, y_end_position)) < 0)
      return RLOG(result);

   return EINTP_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CInterpolator::Zoom_XY(int x_start_position, int x_end_position, int y_start_position, int y_end_position)
{
   //int y_start_position, y_end_position, result = EINTP_NONE;
   int result = EINTP_NONE;

   //y_start_position = orthogonal_data_format_orientation_ ? image_.start_paint_line : image_.start_paint_sample;
   //y_end_position = orthogonal_data_format_orientation_ ? image_.end_paint_line : image_.end_paint_sample;

   zoomed_ = true;

   //if ((result = UpdateResizeData()) < 0) return RLOG(result);

   if ((result = InterpolateZoom(x_start_position, x_end_position, y_start_position, y_end_position)) < 0)
      return RLOG(result);

   return EINTP_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CInterpolator::ZoomOut (int x_pixel_center, int y_pixel_center)
{
int result = 1;

    if (zoomed_factor_ > zoomed_factor_delta_)
    {
        if (x_pixel_center > x_pixel_min_ && x_pixel_center < x_pixel_max_ && y_pixel_center > y_pixel_min_ && y_pixel_center < y_pixel_max_)
        {
            if ((result = Zoom(x_pixel_center, y_pixel_center, zoomed_factor_ - zoomed_factor_delta_)) < 0)
                return RLOG(result);
            x_pixel_center_ = x_pixel_center;
            y_pixel_center_ = y_pixel_center;
            if (!zoomed_ && !image_.updated)
            {
                if ((result = InterpolateImage()) < 0) return RLOG(result);
            }
        }

    }
    return result;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CInterpolator::ZoomReset (void)
{
int result;

   zoomed_ = false;
   zoomed_factor_ = 1;
   if (!image_.updated)
   {
      if ((result = InterpolateImage()) < 0) return RLOG(result);
   }
   return EINTP_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CInterpolator::SetHorizontalMirror (bool data)
{
int result;

   horizontal_mirror_ = data;
   image_.updated = false;
   image_zoomed_.updated = false;
   if (zoomed_)
   {
      if (orthogonal_data_format_orientation_)
      {
         if ((result = InterpolateZoom (image_zoomed_.start_paint_sample, image_zoomed_.end_paint_sample, image_zoomed_.start_paint_line, image_zoomed_.end_paint_line)) < 0)            
            return RLOG(result);
      }
      else
      {
         if ((result = InterpolateZoom (image_zoomed_.start_paint_line, image_zoomed_.end_paint_line, image_zoomed_.start_paint_sample, image_zoomed_.end_paint_sample)) < 0)
            return RLOG(result);
      }      
   }
   else
   {
      if ((result = InterpolateImage()) < 0) return RLOG(result);
   }
   return EINTP_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CInterpolator::SetVerticalMirror (bool data)
{
int result;

vertical_mirror_ = data;// !vertical_mirror_;
   image_.updated = false;
   image_zoomed_.updated = false;
   if (zoomed_)
   {
      if (orthogonal_data_format_orientation_)
      {
         if ((result = InterpolateZoom (image_zoomed_.start_paint_sample, image_zoomed_.end_paint_sample, image_zoomed_.start_paint_line, image_zoomed_.end_paint_line)) < 0)            
            return RLOG(result);
      }
      else
      {
         if ((result = InterpolateZoom (image_zoomed_.start_paint_line, image_zoomed_.end_paint_line, image_zoomed_.start_paint_sample, image_zoomed_.end_paint_sample)) < 0)
            return RLOG(result);
      }      
   }
   else
   {
      if ((result = InterpolateImage()) < 0) return RLOG(result);
   }
   return EINTP_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CInterpolator::SetAspectRatio (bool data)
{
int result;

   aspect_ratio_ = data;
   if (zoomed_)
   {
      if (orthogonal_data_format_orientation_)
      {
         if ((result = InterpolateZoom (image_zoomed_.start_paint_sample, image_zoomed_.end_paint_sample, image_zoomed_.start_paint_line, image_zoomed_.end_paint_line)) < 0)            
            return RLOG(result);
      }
      else
      {
         if ((result = InterpolateZoom (image_zoomed_.start_paint_line, image_zoomed_.end_paint_line, image_zoomed_.start_paint_sample, image_zoomed_.end_paint_sample)) < 0)
            return RLOG(result);
      }      
   }
   else
   {
      if ((result = InterpolateImage()) < 0) return RLOG(result);
   }
   return EINTP_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CInterpolator::SetOrthogonalDataOrientation (bool data)
{
int result;

   orthogonal_data_format_orientation_ = data;   
   //if ((result = UpdateResizeData()) < 0) return RLOG(result);
   if (zoomed_)
   {
      if (orthogonal_data_format_orientation_)
      {
         if ((result = InterpolateZoom (image_zoomed_.start_paint_sample, image_zoomed_.end_paint_sample, image_zoomed_.start_paint_line, image_zoomed_.end_paint_line)) < 0)            
            return RLOG(result);
      }
      else
      {
         if ((result = InterpolateZoom (image_zoomed_.start_paint_line, image_zoomed_.end_paint_line, image_zoomed_.start_paint_sample, image_zoomed_.end_paint_sample)) < 0)
            return RLOG(result);
      }      
   }
   else
   {
      if ((result = InterpolateImage()) < 0) return RLOG(result);
   }
   return EINTP_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CInterpolator::HorizontalMirror (T_Interpolator *img)
{
int i;

   if (img == NULL) return ELOG(charEINTP_PtrAccess_NULL, EINTP_PtrAccess_NULL);
   horizontal_mirror_ = true;
   for (i=0; i<img->interpolator.size(); i++) img->interpolator[i].x = x_size_canvas_ - img->interpolator[i].x;
   x_pixel_center_ = x_size_canvas_ - x_pixel_center_;
   return EINTP_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CInterpolator::VerticalMirror (T_Interpolator *img)
{
int i;

   if (img == NULL) return ELOG(charEINTP_PtrAccess_NULL, EINTP_PtrAccess_NULL);
   vertical_mirror_ = true;
   for (i=0; i<img->interpolator.size(); i++) img->interpolator[i].y = y_size_canvas_ - img->interpolator[i].y;
   y_pixel_center_ = y_size_canvas_ - y_pixel_center_;
   return EINTP_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CInterpolator::HorizontalVerticalMirror (T_Interpolator *img)
{
int i;

   if (img == NULL) return ELOG(charEINTP_PtrAccess_NULL, EINTP_PtrAccess_NULL);
   horizontal_mirror_ = true;
   vertical_mirror_ = true;
   for (i=0; i<img->interpolator.size(); i++)
   {
      img->interpolator[i].x = x_size_canvas_ - img->interpolator[i].x;
      img->interpolator[i].y = y_size_canvas_ - img->interpolator[i].y;
   }
   x_pixel_center_ = x_size_canvas_ - x_pixel_center_;
   y_pixel_center_ = y_size_canvas_ - y_pixel_center_;
   return EINTP_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CInterpolator::GetData (  vector<TDatosInterpoladorGenerico> &interpolator,
                              vector<vector<T_Point> > &pixel_to_position,
                              vector<vector<T_Point> > &position_to_pixel_xy,
                              vector<vector<T_Point> > &position_to_pixel_yx)
{
int i;

   interpolator.assign(image_.interpolator.begin(), image_.interpolator.end());

   pixel_to_position.clear();
   pixel_to_position.resize(image_.pixel_to_position.size());
   for (i=0; i<pixel_to_position.size() && i<image_.pixel_to_position.size(); i++)
      pixel_to_position[i].assign(image_.pixel_to_position[i].begin(), image_.pixel_to_position[i].end());

   position_to_pixel_xy.clear();
   position_to_pixel_xy.resize(image_.position_to_pixel_xy.size());
   for (i=0; i<position_to_pixel_xy.size() && i<image_.position_to_pixel_xy.size(); i++)
      position_to_pixel_xy[i].assign(image_.position_to_pixel_xy[i].begin(), image_.position_to_pixel_xy[i].end());

   position_to_pixel_yx.clear();
   position_to_pixel_yx.resize(image_.position_to_pixel_yx.size());
   for (i=0; i<position_to_pixel_yx.size() && i<image_.position_to_pixel_yx.size(); i++)
      position_to_pixel_yx[i].assign(image_.position_to_pixel_yx[i].begin(), image_.position_to_pixel_yx[i].end());
   return EINTP_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CInterpolator::InterpolateImage (void)
{
int result;

   interpolator_updated_ = false;
   if (!enabled_) return EINTP_NONE; 
   image_.start_paint_line = 0;
   image_.end_paint_line = n_ascan_ - 1;
   image_.start_paint_sample = 0;
   image_.end_paint_sample = n_samples_ - 1;
   image_.n_paint_lines = image_.end_paint_line - image_.start_paint_line  + 1;
   image_.n_paint_samples = image_.end_paint_sample - image_.start_paint_sample + 1;

   if (orthogonal_data_format_orientation_)
   {
      if ((result = Interpolator_Orthogonal(&image_)) < 0) return RLOG(result);
   }
   else
   {
      if ((result = Interpolator_NonOrthogonal(&image_)) < 0) return RLOG(result);
   }
   interpolator_updated_ = true;
   return EINTP_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CInterpolator::InterpolateZoom (int x_start_position, int x_end_position, int y_start_position, int y_end_position)
{
int result;

   if (orthogonal_data_format_orientation_)
   {
      image_zoomed_.start_paint_line = y_start_position;
      image_zoomed_.end_paint_line = y_end_position;
      image_zoomed_.start_paint_sample = x_start_position;
      image_zoomed_.end_paint_sample = x_end_position;
   }
   else
   {
      image_zoomed_.start_paint_line = x_start_position;
      image_zoomed_.end_paint_line = x_end_position;
      image_zoomed_.start_paint_sample = y_start_position;
      image_zoomed_.end_paint_sample = y_end_position;
   }
   image_zoomed_.n_paint_lines = image_zoomed_.end_paint_line - image_zoomed_.start_paint_line + 1;
   image_zoomed_.n_paint_samples = image_zoomed_.end_paint_sample - image_zoomed_.start_paint_sample + 1;

   if (orthogonal_data_format_orientation_)
   {
      if ((result = Interpolator_Orthogonal(&image_zoomed_)) < 0) return RLOG(result);
   }
   else
   {
      if ((result = Interpolator_NonOrthogonal(&image_zoomed_)) < 0) return RLOG(result);
   }
   return EINTP_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CInterpolator::PixelPosition_NonOrthogonal (T_Interpolator *img)
{
int i, x, y;
T_Point default_point = {-1, -1};

   if (img == NULL) return ELOG(charEINTP_PtrAccess_NULL, EINTP_PtrAccess_NULL);
   
   if (img->pixel_to_position_size_1 != x_size_canvas_ || img->pixel_to_position_size_2 != y_size_canvas_)
   {
      img->pixel_to_position.resize(x_size_canvas_);
      for (i=0; i<x_size_canvas_; i++)
         img->pixel_to_position[i].resize(y_size_canvas_);
      img->pixel_to_position_size_1 = x_size_canvas_;
      img->pixel_to_position_size_2 = y_size_canvas_;
   }
   for (i=0; i<img->pixel_to_position.size(); i++)
      img->pixel_to_position[i].assign(y_size_canvas_,default_point);

   for (i=0; i<img->interpolator.size(); i++)
   {
      x = img->interpolator[i].x;
      y = img->interpolator[i].y;
      if (x < img->pixel_to_position.size() && y < img->pixel_to_position[x].size())
      {
         img->pixel_to_position[x][y].y = img->interpolator[i].sample - img->start_paint_sample;
         if (y == y_size_canvas_ - 1) img->pixel_to_position[x][y].y++;
         if (img->pixel_to_position[x][y].y >= n_samples_) img->pixel_to_position[x][y].y = n_samples_ - 1;

         img->pixel_to_position[x][y].x = img->interpolator[i].line - img->start_paint_line;
         if (x == x_size_canvas_ - 1) img->pixel_to_position[x][y].x++;
         if (img->pixel_to_position[x][y].x >= n_ascan_) img->pixel_to_position[x][y].x = n_ascan_ - 1;
      }
   }

	return EINTP_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CInterpolator::PixelPosition_Orthogonal (T_Interpolator *img)
{
int i, x, y;
T_Point default_point = {-1, -1};

   if (img == NULL) return ELOG(charEINTP_PtrAccess_NULL, EINTP_PtrAccess_NULL);

   if (img->pixel_to_position_size_1 != x_size_canvas_ || img->pixel_to_position_size_2 != y_size_canvas_)
   {
      img->pixel_to_position.resize(x_size_canvas_);
      for (i=0; i<x_size_canvas_; i++)
         img->pixel_to_position[i].resize(y_size_canvas_);
      img->pixel_to_position_size_1 = x_size_canvas_;
      img->pixel_to_position_size_2 = y_size_canvas_;
   }
   for (i=0; i<img->pixel_to_position.size(); i++)
      img->pixel_to_position[i].assign(y_size_canvas_,default_point);

   for (i=0; i<img->interpolator.size(); i++)
   {      
      x = img->interpolator[i].x;
      y = img->interpolator[i].y;
      if (x < img->pixel_to_position.size() && y < img->pixel_to_position[x].size())
      {
         img->pixel_to_position[x][y].x = img->interpolator[i].sample - img->start_paint_sample;
         if (x == x_size_canvas_ - 1) img->pixel_to_position[x][y].x++;
         if (img->pixel_to_position[x][y].x >= n_samples_) img->pixel_to_position[x][y].x = n_samples_ - 1;

         img->pixel_to_position[x][y].y = img->interpolator[i].line - img->start_paint_line;
         if (y == y_size_canvas_ - 1) img->pixel_to_position[x][y].y++;
         if (img->pixel_to_position[x][y].y >= n_ascan_) img->pixel_to_position[x][y].y = n_ascan_ - 1;
      }
   }
	return EINTP_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CInterpolator::PositionPixel (T_Interpolator *img)
{ 
   if (img == NULL) return ELOG(charEINTP_PtrAccess_NULL, EINTP_PtrAccess_NULL);
   if (horizontal_mirror_ && vertical_mirror_) PositionPixel_HorizontalVerticalMirror(img);
   else if (horizontal_mirror_) PositionPixel_HorizontalMirror(img);
   else if (vertical_mirror_) PositionPixel_VerticalMirror(img);
	return EINTP_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CInterpolator::PositionPixel_HorizontalMirror (T_Interpolator *img)
{
int i, j, i_line, i_sample;

   if (img == NULL) return ELOG(charEINTP_PtrAccess_NULL, EINTP_PtrAccess_NULL);

   if (orthogonal_data_format_orientation_)
   {
      for (i_sample = img->start_paint_sample, j = 0; j < img->n_paint_samples && i_sample < n_samples_; j++, i_sample++)
      {
         for (i_line = img->end_paint_line, i = img->n_paint_lines - 1; i >= 0 && i_line >= 0; i--, i_line--)
         {
            img->position_to_pixel_xy[j][i].x = x_size_canvas_ - img->position_to_pixel_xy[j][i].x;
            img->position_to_pixel_yx[i][j].x = x_size_canvas_ - img->position_to_pixel_yx[i][j].x;
         }
      }
   }
   else
   {
      for (i_sample = img->start_paint_sample, j = 0; j < img->n_paint_samples && i_sample < n_samples_; j++, i_sample++)
      {
         for (i_line = img->end_paint_line, i = img->n_paint_lines - 1; i >= 0 && i_line >= 0; i--, i_line--)
         {
            img->position_to_pixel_xy[i][j].x = x_size_canvas_ - img->position_to_pixel_xy[i][j].x;
            img->position_to_pixel_yx[j][i].x = x_size_canvas_ - img->position_to_pixel_yx[j][i].x;
         }
      }
   }
	return EINTP_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CInterpolator::PositionPixel_VerticalMirror(T_Interpolator* img)
{
   int i, j, i_line, i_sample;

   if (img == NULL) return ELOG(charEINTP_PtrAccess_NULL, EINTP_PtrAccess_NULL);

   if (orthogonal_data_format_orientation_)
   {
      for (i_sample = img->end_paint_sample, j = img->n_paint_samples - 1; j >= 0 && i_sample >= 0; j--, i_sample--)
      {
         for (i_line = img->start_paint_line, i = 0; i < img->n_paint_lines && i_line < n_ascan_; i++, i_line++)
         {
            img->position_to_pixel_xy[j][i].y = y_size_canvas_ - img->position_to_pixel_xy[j][i].y;
               img->position_to_pixel_yx[i][j].y = y_size_canvas_ - img->position_to_pixel_yx[i][j].y;
         }
      }
   }
   else
   {
      for (i_sample=img->end_paint_sample, j=img->n_paint_samples-1; j>=0 && i_sample>=0; j--, i_sample--)
      {
         for (i_line=img->start_paint_line, i=0; i<img->n_paint_lines && i_line<n_ascan_; i++, i_line++)
         {
            img->position_to_pixel_xy[i][j].y = y_size_canvas_ - img->position_to_pixel_xy[i][j].y;
            img->position_to_pixel_yx[j][i].y = y_size_canvas_ - img->position_to_pixel_yx[j][i].y;
         }
      }
   }
	return EINTP_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CInterpolator::PositionPixel_HorizontalVerticalMirror (T_Interpolator *img)
{
int i, j, i_line, i_sample;

   if (img == NULL) return ELOG(charEINTP_PtrAccess_NULL, EINTP_PtrAccess_NULL);

   if (orthogonal_data_format_orientation_)
   {
      for (i_sample = img->start_paint_sample, j = 0; j < img->n_paint_samples && i_sample < n_samples_; j++, i_sample++)
      {
         for (i_line = img->start_paint_line, i = 0; i < img->n_paint_lines && i_line < n_ascan_; i++, i_line++)
         {
            img->position_to_pixel_xy[j][i].x = x_size_canvas_ - img->position_to_pixel_xy[j][i].x;
            img->position_to_pixel_xy[j][i].y = y_size_canvas_ - img->position_to_pixel_xy[j][i].y;
            img->position_to_pixel_yx[i][j].x = x_size_canvas_ - img->position_to_pixel_yx[i][j].x;
            img->position_to_pixel_yx[i][j].y = y_size_canvas_ - img->position_to_pixel_yx[i][j].y;
         }
      }
   }
   else
   {
      for (i_sample = img->end_paint_sample, j = img->n_paint_samples - 1; j >= 0 && i_sample >= 0; j--, i_sample--)
      {
         for (i_line = img->end_paint_line, i = img->n_paint_lines - 1; i >= 0 && i_line >= 0; i--, i_line--)
         {
            img->position_to_pixel_xy[i][j].x = x_size_canvas_ - img->position_to_pixel_xy[i][j].x;
            img->position_to_pixel_xy[i][j].y = y_size_canvas_ - img->position_to_pixel_xy[i][j].y;
            img->position_to_pixel_yx[j][i].x = x_size_canvas_ - img->position_to_pixel_yx[j][i].x;
            img->position_to_pixel_yx[j][i].y = y_size_canvas_ - img->position_to_pixel_yx[j][i].y;
         }
      }
   }
	return EINTP_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
//int CInterpolator::PositionPixel_Orthogonal (T_Interpolator *img)
//{
//   int i;
//
//   if (img == NULL) return ELOG(charEINTP_PtrAccess_NULL, EINTP_PtrAccess_NULL);
//   if (horizontal_mirror_ && vertical_mirror_) PositionPixel_HorizontalVerticalMirror(img);
//   else if (horizontal_mirror_) PositionPixel_HorizontalMirror(img);
//   else if (vertical_mirror_) PositionPixel_VerticalMirror(img);
//	return EINTP_NONE;
//}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CInterpolator::GetSampleIndex (int sample, int line)
{
int i_block, i_line_block, result = 0;

   if (line < 0) return 0;
   if (line_to_position_.size() >= n_ascan_ && line < line_to_position_.size()) 
      line = line_to_position_[line];
   line = line < n_ascan_ ? line : n_ascan_ - 1;
   if (data_format_rows_)
   {      
      if (n_bf_parallel_lines_block_ > 1 && n_lines_block_.size() > 0)
      {
         i_line_block = line % n_bf_parallel_lines_block_;
         if ((i_block = line / n_bf_parallel_lines_block_) < n_lines_block_.size())
            result = sample * n_lines_block_[i_block] + i_line_block;
         else
            result = sample * n_bf_parallel_lines_block_ + i_line_block;
         i_block--;

         if (i_block >= 0 && i_block < offset_block_.size())
         {
            if (i_block < offset_block_.size() - 1) result += offset_block_[i_block];
         }
      }
      else if (n_lines_block_.size() == 0)
      {
         if (n_ascan_ > n_parallel_lines_block_)
         {
            i_line_block = line / n_parallel_lines_block_;
            result = sample * n_parallel_lines_block_ + line + i_line_block * n_parallel_lines_block_ * (n_samples_ - 1);
         }
         else result = sample * n_ascan_ + line;
      }
      else result = line * n_samples_ + sample;
   }
   else result = line * n_samples_ + sample;
   return result;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CInterpolator::SetBeamformer (int n_parallel_lines, int n_beamformers)
{
int i, i_block, n_lines_last_block;
unsigned long n_blocks, size_blocks = 0;

   if (n_beamformers == 0)
   {
      n_beamformers_ = 0;
      n_parallel_lines_ = 1;
      n_bf_parallel_lines_block_ = 1;
      n_lines_block_.clear();
      return EINTP_NONE;
   }
   if (n_parallel_lines < 1) return ELOG(charEINTP_Parameter, EINTP_Parameter);
   if (n_parallel_lines != 1 && n_parallel_lines % 2 != 0) return ELOG(charEINTP_Parameter, EINTP_Parameter);
   if (n_beamformers < 1) return ELOG(charEINTP_Parameter, EINTP_Parameter);
   if (n_beamformers != 1 && n_beamformers % 2 != 0) return ELOG(charEINTP_Parameter, EINTP_Parameter);
   n_beamformers_ = n_beamformers;
   n_parallel_lines_ = n_parallel_lines;
   n_bf_parallel_lines_block_ = n_parallel_lines_ == 1 ? 1 : n_parallel_lines_ / n_beamformers_;
   n_blocks = Round32u((float)n_ascan_ / (float)n_bf_parallel_lines_block_ + (float)0.5);

   n_lines_block_.clear();
   n_lines_last_block = n_ascan_ % n_bf_parallel_lines_block_;
   n_lines_last_block = n_lines_last_block != 0 ? n_lines_last_block : n_bf_parallel_lines_block_;
   for (i_block=0; i_block<n_blocks-1; i_block++)
      n_lines_block_.push_back(n_bf_parallel_lines_block_);
   n_lines_block_.push_back(n_lines_last_block);

   offset_block_.clear();
   for (i=0; i<n_lines_block_.size(); i++)
   {
      size_blocks += (n_lines_block_[i] * n_samples_);
      offset_block_.push_back(size_blocks);
   }
   return EINTP_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CInterpolator::Interpolator_Orthogonal (T_Interpolator *img)
{
int result, i, data_int;
float data_float;

   if ((result = Interpolator(img, y_size_canvas_, x_size_canvas_)) < 0) return RLOG(result);

   for (i=0; i<img->interpolator.size(); i++)
   {
      data_int = img->interpolator[i].x;
      img->interpolator[i].x = img->interpolator[i].y;
      img->interpolator[i].y = data_int;
   }

   data_int = y_pixel_min_;
   y_pixel_min_ = x_pixel_min_;
   x_pixel_min_ = data_int;

   data_int = y_pixel_max_;
   y_pixel_max_ = x_pixel_max_;
   x_pixel_max_ = data_int;

   data_float = img->offset_x;
   img->offset_x = img->offset_y;
   img->offset_y = data_float;

   data_float = img->factor_x;
   img->factor_x = img->factor_y;
   img->factor_y = data_float;
  
   if (horizontal_mirror_ && vertical_mirror_) HorizontalVerticalMirror(img);
   else if (horizontal_mirror_) HorizontalMirror(img);
   else if (vertical_mirror_) VerticalMirror(img);

   if ((result = PixelPosition_Orthogonal(img)) < 0) return RLOG(result);
   if ((result = PositionPixel(img)) < 0) return RLOG(result);
	return EINTP_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CInterpolator::Interpolator_NonOrthogonal (T_Interpolator *img)
{
int result;

   if ((result = Interpolator(img, x_size_canvas_, y_size_canvas_)) < 0) return RLOG(result);

   if (horizontal_mirror_ && vertical_mirror_) HorizontalVerticalMirror(img);
   else if (horizontal_mirror_) HorizontalMirror(img);
   else if (vertical_mirror_) VerticalMirror(img);

   if ((result = PixelPosition_NonOrthogonal(img)) < 0) return RLOG(result);
   if ((result = PositionPixel(img)) < 0) return RLOG(result);
	return EINTP_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CInterpolator::Interpolator (T_Interpolator *img, int x_size_canvas, int y_size_canvas)
{
int result;

    if ((result = UpdateResizeData()) < 0) { RLOG(result); }

   switch (type_)
   {
   case INTERPOLATOR_ANGULAR:
      if ((result = Interpolator_Angular (img, x_size_canvas, y_size_canvas)) < 0) return RLOG(result);
      break;
   case INTERPOLATOR_ANGULAR_SQUARE:
      if ((result = Interpolator_SquareAngular (img, x_size_canvas, y_size_canvas)) < 0) return RLOG(result);
      break;
   case INTERPOLATOR_SQUARE:
      if ((result = Interpolator_Square (img, x_size_canvas, y_size_canvas)) < 0) return RLOG(result);
      break;
   }
   img->updated = true;
   //timer->Stop();
   //double t = timer->ElapsedTime_ms();
   return EINTP_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CInterpolator::Interpolator_Angular (T_Interpolator *img, int x_size_canvas, int y_size_canvas)
{
int i, j, s, i_line, i_sample;
float data_float, d;
int pre_sample_i = 0;
int pre_sample_d = 0;
float auxsin, auxcos;
float abs_Fv=0, abs_Fh=0;
int v, h, x, y;
bool primero;
int lin_ant=0, lin=0;
unsigned short lini=0, lind=0;//Líneas de la izq y la dcha
int first_cutting_horizontal_canvas_line;
int last_cutting_horizontal_canvas_line;
float vMi=0, hMi=0, vMd=0, hMd=0, Di=0, Dd=0;
float Dpi=0, Dpd=0, pPi=0, pPd=0, Dli=0, Dld=0, start_distance, end_distance;
int start_paint_line, end_paint_line, n_paint_lines, start_paint_sample, end_paint_sample, n_paint_samples;
int h_inc = 1;
bool flag = false, flag_end = false;

	//Compruebo las dimensiones de los vectores
   if (img == NULL) return ELOG(charEINTP_PtrAccess_NULL, EINTP_PtrAccess_NULL);
	if (img->n_paint_lines <= 0) return ELOG(charEINTP_Parameter,EINTP_Parameter);
	if (img->n_paint_lines >  entry_point_axis_data_.size() || img->n_paint_lines > entry_point_angle_.size())
      return ELOG(charEINTP_Parameter,EINTP_Parameter);

   // Variables de optimización de código
   n_paint_lines = img->n_paint_lines;
   n_paint_samples = img->n_paint_samples;
   start_paint_line = img->start_paint_line;
	end_paint_line = img->end_paint_line;
   start_paint_sample = img->start_paint_sample;
	end_paint_sample = img->end_paint_sample;

// BUSCA LOS CUATRO PUNTOS EXTREMOS DE LA IMAGEN

   img->min_axis_line = numeric_limits<float>::max();
   img->max_axis_line = numeric_limits<float>::max() * -1;
   img->min_axis_data = numeric_limits<float>::max() * -1;
   img->max_axis_data = numeric_limits<float>::max();

   //OBTENGO LOS LIMITES DE LA IMAGEN
   //Puntos iniciales de cada ascan.
   img->start_axis_line.resize(n_paint_lines);
   img->start_axis_data.resize(n_paint_lines);
   //Puntos finales de cada ascan
   img->end_axis_line.resize(n_paint_lines);
   img->end_axis_data.resize(n_paint_lines);

   start_distance = start_range_ + samples_distance_[start_paint_sample];
   end_distance = start_range_ + samples_distance_[end_paint_sample];
   for (j=0, i=start_paint_line; i<=end_paint_line && i<n_ascan_; i++, j++)
   {
      data_float = entry_point_axis_line_[i] + start_distance * entry_point_angle_sin_[i];
      if(data_float < img->min_axis_line) img->min_axis_line = data_float;
      if(data_float > img->max_axis_line) img->max_axis_line = data_float;
      img->start_axis_line[j] = data_float;

      data_float = entry_point_axis_data_[i] - start_distance * entry_point_angle_cos_[i];
      if(data_float < img->max_axis_data) img->max_axis_data = data_float;
      if(data_float > img->min_axis_data) img->min_axis_data = data_float;
      img->start_axis_data[j] = data_float;

      data_float = entry_point_axis_line_[i] + end_distance * entry_point_angle_sin_[i];
      if(data_float < img->min_axis_line) img->min_axis_line = data_float;
      if(data_float > img->max_axis_line) img->max_axis_line = data_float;
      img->end_axis_line[j] = data_float;

      data_float = entry_point_axis_data_[i] - end_distance * entry_point_angle_cos_[i];
      if(data_float < img->max_axis_data) img->max_axis_data = data_float;
      if(data_float > img->min_axis_data) img->min_axis_data = data_float;
      img->end_axis_data[j] = data_float;
   }

// 3. CONVIERTO LOS PIXELES AL SISTEMA DE COORDENADAS DE LA IMAGEN

   // 3.1 ANALIZO LA RELACION DE ASPECTO

   if (img->max_axis_line - img->min_axis_line == 0) img->factor_x = 1;
   else img->factor_x = (float)x_size_canvas / (img->max_axis_line - img->min_axis_line);

   if (img->max_axis_data - img->min_axis_data == 0) img->factor_y = 1;
   else img->factor_y = (float)y_size_canvas / (img->max_axis_data - img->min_axis_data);

   abs_Fv = (float)fabs(img->factor_y);
   abs_Fh = (float)fabs(img->factor_x);

   if (!aspect_ratio_)
   {
// 3. SISTEMA DE COORDENADAS - CAMBIOS DE VARIABLE
//    Hago la conversión al paso mínimo entre el paso horizontal y el vertical

// 3.1 NO MANTENGO LA RELACION DE ASPECTO
//     Calcula los extremos de la imagen
      //Se puede optimizar, estoy recalculando hi, vi, hf y vf
      for (i_line=start_paint_line,i=0; i<n_paint_lines && i_line < n_ascan_; i++, i_line++)
      {
         hi[i] = (img->start_axis_line[i] - img->min_axis_line) * img->factor_x;     // ec 16
         vi[i] = (img->start_axis_data[i] - img->min_axis_data) * img->factor_y; // ec 17
         hf[i] = (img->end_axis_line[i] - img->min_axis_line) * img->factor_x;       // ec 18
         vf[i] = (img->end_axis_data[i] - img->min_axis_data) * img->factor_y;   // ec 19

         data_float = (float)sqrt(abs_Fh * entry_point_angle_sin_[i_line] * abs_Fh * entry_point_angle_sin_[i_line] + abs_Fv * entry_point_angle_cos_[i_line] * abs_Fv * entry_point_angle_cos_[i_line]);

         if (i < samples_distance_canvas_.size())
         {
            for (s=0; s<n_paint_samples; s++)
               samples_distance_canvas_[i][s] = samples_distance_[s] * data_float;
         }
      }

      img->offset_x = 0;
      img->offset_y = 0;

      y_pixel_min_ = Round32(img->offset_y);
      y_pixel_max_ = y_size_canvas - Round32(img->offset_y) - 1;
      x_pixel_min_ = Round32(img->offset_x);
      x_pixel_max_ = x_size_canvas - Round32(img->offset_x) - 1;

      if (orthogonal_data_format_orientation_)
      {
         for (i_sample = start_paint_sample, j = 0; j < n_paint_samples && i_sample < n_samples_; j++, i_sample++)
         {
            for (i_line = start_paint_line, i = 0; i < n_paint_lines && i_line < n_ascan_; i++, i_line++)
            {
               x = Round32(((img->start_axis_line[i] + (samples_distance_[i_sample] - samples_distance_[start_paint_sample]) * entry_point_angle_sin_[i_line]) - img->min_axis_line) * img->factor_x);
               y = Round32(((img->start_axis_data[i] - (samples_distance_[i_sample] - samples_distance_[start_paint_sample]) * entry_point_angle_cos_[i_line]) - img->min_axis_data) * img->factor_y);
               img->position_to_pixel_xy[j][i].y = x;
               img->position_to_pixel_xy[j][i].x = y;
               img->position_to_pixel_yx[i][j].y = x;
               img->position_to_pixel_yx[i][j].x = y;
            }
         }
      }
      else
      {
         for (i_sample = start_paint_sample, j = 0; j < n_paint_samples && i_sample < n_samples_; j++, i_sample++)
         {
            for (i_line = start_paint_line, i = 0; i < n_paint_lines && i_line < n_ascan_; i++, i_line++)
            {
               //x = Round32(((img->start_axis_line[i] + samples_distance_[i_sample] * entry_point_angle_sin_[i_line]) - img->min_axis_line) * img->factor_x);
               //y = Round32(((img->start_axis_data[i] - samples_distance_[i_sample] * entry_point_angle_cos_[i_line]) - img->min_axis_data) * img->factor_y);
               x = Round32(((img->start_axis_line[i] + (samples_distance_[i_sample] - samples_distance_[start_paint_sample]) * entry_point_angle_sin_[i_line]) - img->min_axis_line) * img->factor_x);
               y = Round32(((img->start_axis_data[i] - (samples_distance_[i_sample] - samples_distance_[start_paint_sample]) * entry_point_angle_cos_[i_line]) - img->min_axis_data) * img->factor_y);
               img->position_to_pixel_xy[i][j].x = x;
               img->position_to_pixel_xy[i][j].y = y;
               img->position_to_pixel_yx[j][i].x = x;
               img->position_to_pixel_yx[j][i].y = y;
            }
         }
      }
   }
   else//La relación de aspecto habilitada (ESTO SOLO ESTABA EN SITAU)
   {
      //%3.2 MANTENGO LA RELACION DE ASPECTO
      img->factor_min = abs_Fv;    // %ec 21
      if (img->factor_min > img->factor_x) img->factor_min = img->factor_x;

      img->offset_x = (x_size_canvas - img->factor_min * (img->max_axis_line - img->min_axis_line)) / 2; //%ec 27
      img->offset_y = (y_size_canvas + img->factor_min * (img->max_axis_data - img->min_axis_data)) / 2; //%ec 28

      y_pixel_min_ = INT_MAX;
      y_pixel_max_ = INT_MIN;
      x_pixel_min_ = INT_MAX;
      x_pixel_max_ = INT_MIN;

      for (i=0; i<n_paint_lines; i++)
      {
         hi[i] = (img->start_axis_line[i] - img->min_axis_line) * img->factor_min + img->offset_x;  //%ec 23
         vi[i] = (img->min_axis_data - img->start_axis_data[i]) * img->factor_min + img->offset_y;  //%ec 24
         hf[i] = (img->end_axis_line[i] - img->min_axis_line) * img->factor_min + img->offset_x;  //%ec 25
         vf[i] = (img->min_axis_data - img->end_axis_data[i]) * img->factor_min + img->offset_y;  //ec 26
         if (vi[i] < y_pixel_min_) y_pixel_min_ = Round32((float)floor(vi[i] + (float)0.5));
         if (vf[i] < y_pixel_min_) y_pixel_min_ = Round32((float)floor(vf[i] + (float)0.5));
         if (vi[i] > y_pixel_max_) y_pixel_max_ = Round32((float)floor(vi[i] + (float)0.5));
         if (vf[i] > y_pixel_max_) y_pixel_max_ = Round32((float)floor(vf[i] + (float)0.5));
         if (hi[i] < x_pixel_min_) x_pixel_min_ = Round32((float)floor(hi[i] + (float)0.5));
         if (hf[i] < x_pixel_min_) x_pixel_min_ = Round32((float)floor(hf[i] + (float)0.5));
         if (hi[i] > x_pixel_max_) x_pixel_max_ = Round32((float)floor(hi[i] + (float)0.5));
         if (hf[i] > x_pixel_max_) x_pixel_max_ = Round32((float)floor(hf[i] + (float)0.5));

         if (i < samples_distance_canvas_.size())
         {
            for (s=0; s<n_paint_samples; s++)
               samples_distance_canvas_[i][s] = img->factor_min * samples_distance_[s];
         }
      }

      if (orthogonal_data_format_orientation_)
      {
         for (i_sample = start_paint_sample, j = 0; j < n_paint_samples && i_sample < n_samples_; j++, i_sample++)
         {
            for (i_line = start_paint_line, i = 0; i < n_paint_lines && i_line < n_ascan_; i++, i_line++)
            {
               x = Round32(((img->start_axis_line[i] + (samples_distance_[i_sample] - samples_distance_[start_paint_sample]) * entry_point_angle_sin_[i_line]) - img->min_axis_line) * img->factor_min + img->offset_x);
               y = Round32((img->min_axis_data - (img->start_axis_data[i] - (samples_distance_[i_sample] - samples_distance_[start_paint_sample]) * entry_point_angle_cos_[i_line])) * img->factor_min + img->offset_y);
               img->position_to_pixel_xy[j][i].y = x;
               img->position_to_pixel_xy[j][i].x = y;
               img->position_to_pixel_yx[i][j].y = x;
               img->position_to_pixel_yx[i][j].x = y;
            }
         }
      }
      else
      {
         for (i_sample = start_paint_sample, j = 0; j < n_paint_samples && i_sample < n_samples_; j++, i_sample++)
         {
            for (i_line = start_paint_line, i = 0; i < n_paint_lines && i_line < n_ascan_; i++, i_line++)
            {
               x = Round32(((img->start_axis_line[i] + (samples_distance_[i_sample] - samples_distance_[start_paint_sample]) * entry_point_angle_sin_[i_line]) - img->min_axis_line) * img->factor_min + img->offset_x);
               y = Round32((img->min_axis_data - (img->start_axis_data[i] - (samples_distance_[i_sample] - samples_distance_[start_paint_sample]) * entry_point_angle_cos_[i_line])) * img->factor_min + img->offset_y);
               img->position_to_pixel_xy[i][j].x = x;
               img->position_to_pixel_xy[i][j].y = y;
               img->position_to_pixel_yx[j][i].x = x;
               img->position_to_pixel_yx[j][i].y = y;
            }
         }
      }
   }
// 4. CALCULOS PREVIOS – ECUACIONES DE LAS RECTAS
// 4.1. Todos los cálculos que siguen se basan en consideraciones geométricas, y
//      por lo tanto es conveniente expresar las líneas del barrido en la forma

   for (i=0; i<n_paint_lines; i++)
   {
      a[i] = (hf[i] - hi[i]) / (vf[i] - vi[i] + (float)DBL_EPSILON);  // ec 30
      b[i] = hi[i] - a[i] * vi[i];                             // ec 31
   }

// 4.2. Además se necesitan las ecuaciones de las rectas que unen los puntos
//      extremos entre lineas del barrido
   for (i=1; i<n_paint_lines; i++)
   {
      ai[i-1] = (hi[i] - hi[i-1]) / (vi[i] - vi[i-1] + (float)DBL_EPSILON);            //%ec 32
      bi[i-1] = hi[i] - ai[i-1] * vi[i];   //%ec 33
      af[i-1] = (hf[i] - hf[i-1]) / (vf[i]- vf[i-1] + (float)DBL_EPSILON);            //%ec 34
      bf[i-1] = hf[i] - af[i-1] * vf[i];   //%ec 35
      // Además guardo los coeficientes de las rectas perpendiculares a las
      // bisectrices entre lineas.
      if (a[i-1] != 0 && a[i-1] == a[i])
         ap[i-1] = -1 / a[i-1];
      else 
         ap[i-1] = -2 / (a[i-1] + a[i] + (float)DBL_EPSILON);   //%ecs. 41 y 42
   }

   img->interpolator.clear();
   //position_to_pixel_samples_lines_.clear();

   first_cutting_vertical_line_.resize(y_size_canvas);
   last_cutting_vertical_line_.resize(y_size_canvas);
   lines_cutting_ascan.resize(n_paint_lines);
   h_inc = entry_point_angle_sin_.back() - entry_point_angle_sin_.front() > 0 ? 1 : -1;

   for (v=0; v<y_size_canvas; v++) // Coordenada y de cada pixel
   {
      //%5. CORTO LOS ASCAN CON RECTAS VERICALES
      for (i=0; i<n_paint_lines; i++)
         lines_cutting_ascan[i] = Round32(a[i] * v + b[i]);      //%ec 36

      first_cutting_vertical_line_[v] = lines_cutting_ascan[0];//.front();
      last_cutting_vertical_line_[v] = lines_cutting_ascan[n_paint_lines-1];//.back();
         
      primero = true; //%bandera para tratar al primer punto de forma distinta
      flag_end = false;
      if (h_inc > 0)
      {
         h = lin_ant = lin = 0;
         flag_end = h >= x_size_canvas;
      }
      else
      {
         h = lin_ant = lin = x_size_canvas - 1;
         flag_end = h < 0;
      }
      while (!flag_end)
      {
         //%Solo calculo si estoy dentro de la zona del barrido
         if (h_inc > 0) flag = h >= first_cutting_vertical_line_[v] && h <= last_cutting_vertical_line_[v] && v >= y_pixel_min_ && v <= y_pixel_max_;
         else flag = h <= first_cutting_vertical_line_[v] && h >= last_cutting_vertical_line_[v] && v >= y_pixel_min_ && v <= y_pixel_max_;
         if (flag)
         {
// 5. DETERMINACION DE LAS LINEAS ADYACENTES

            interpolator_data.x = h;
            interpolator_data.y = v;

            if (primero)
            {// Si es el primero de la fila, busco cual es la linea que tiene a la izquierda
               lin = 0;
               if (h_inc > 0) flag = lin < n_paint_lines&& lines_cutting_ascan[lin] <= h;
               else flag = lin < n_paint_lines&& lines_cutting_ascan[lin] >= h;
               while (flag) // ec 37: recorro las lineas del barrido hasta que encuento la que está a la derecha
               {
                  lin++;
                  if (h_inc > 0) flag = lin < n_paint_lines&& lines_cutting_ascan[lin] <= h;
                  else flag = lin < n_paint_lines&& lines_cutting_ascan[lin] >= h;
               }
               //while (lin < n_paint_lines && lines_cutting_ascan[lin] >= h) // ec 37: recorro las lineas del barrido hasta que encuento la que está a la derecha
               //   lin++;
               if (lin > 0) lin--;
               primero = false;
            }
            else
            {
               lin = lin_ant;
               if (h_inc > 0) flag = lin < n_paint_lines&& lines_cutting_ascan[lin] <= h;
               else flag = lin < n_paint_lines&& lines_cutting_ascan[lin] >= h;
               while (flag) // ec 37: comparo con la siguiente linea
               {
                  lin++;
                  if (h_inc > 0) flag = lin < n_paint_lines&& lines_cutting_ascan[lin] <= h;
                  else flag = lin < n_paint_lines&& lines_cutting_ascan[lin] >= h;
               }
               //while (lin < n_paint_lines && lines_cutting_ascan[lin] >= h) // ec 37: comparo con la siguiente linea
               //   lin++;
               if (lin > 0) lin--;
            }

            lin_ant = lin;
            interpolator_data.b_lin = lin + start_paint_line;
            
            lini = lin;     // Indice a la linea izquierda
            lind = lin + 1;   // Indice a la linea derecha

            if (lind < 0 || lind >= samples_distance_canvas_.size()) lind = 0;
            if (lini < 0 || lini >= samples_distance_canvas_.size()) lini = 0;
            if ((unsigned short)n_paint_lines <= lini) lini = (unsigned short)n_paint_lines - 1;
            if ((unsigned short)n_paint_lines <= lind) lind = (unsigned short)n_paint_lines - 1;

            if (vi[lini] == vi[lind]) //%esto es solo para tratar el caso de barrido angular sin suela y R0=0
               first_cutting_horizontal_canvas_line = Round32u(vi[lini]);
            else if (lin >= 0 && lin < n_paint_lines-1)
               first_cutting_horizontal_canvas_line = Round32u((h - bi[lin]) / (ai[lin] + (float)DBL_EPSILON)); //%ec. 39 Corte a la izquierda
            
            if (vf[lini] == vf[lind]) //%esto es solo para tratar el caso de barrido angular sin suela y R0=0
               last_cutting_horizontal_canvas_line = Round32u(vf[lini]);
            else if (lin >= 0 && lin < n_paint_lines-1)
               last_cutting_horizontal_canvas_line = Round32u((h - bf[lin]) / (af[lin] + (float)DBL_EPSILON)); //%ec. 40 Corte a la derecha

            if (v < first_cutting_horizontal_canvas_line || v > last_cutting_horizontal_canvas_line) //%ec. 38
               lin_ant = 0;
            else
            {
// 6. BUSCO LAS 4 MUESTRAS MAS PROXIMAS

// 6.1. CORTE CON LA PERPENDICULAR A LA BISECTRIZ

               //%corte con la recta izquierda
               if (lini < n_paint_lines-1)
               {
                  if (a[lini] == 0)
                  {
                     vMi = (int)v;
                     hMi = hi[lini];
                  }
                  else
                  {
                     vMi = (h - ap[lini] * v - b[lini]) / (a[lini] - ap[lini] + (float)DBL_EPSILON);  // ec (47) con k = lin
                     hMi = a[lini] * vMi + b[lini];                              // ec (48) con k = lin
                  }

                  if (vMi > vf[lini]) // estoy fuera del barrido
                  {
                     vMi = vf[lini];
                     hMi = hf[lini];
                  }
                  if (vMi < vi[lini]) // estoy fuera del barrido
                  {
                     vMi = vi[lini];
                     hMi = hi[lini];
                  }
               }
               if (lini < n_paint_lines-1 && lind < n_paint_lines)
               {
                  // corte con la recta derecha
                  if (a[lini] == 0)
                  {
                     vMd = (int)v;
                     hMd = hi[lind];;
                  }
                  else
                  {
                     vMd = (h - ap[lini] * v - b[lind]) / (a[lind] - ap[lini] + (float)DBL_EPSILON);  // ec (47) con k = lin+1
                     hMd = a[lind] * vMd + b[lind];                              // ec (48) con k = lin+1
                  }

                  if (vMd > vf[lind]) // estoy fuera del barrido
                  {
                     vMd = vf[lind];
                     hMd = hf[lind];
                  }
                  if (vMd < vi[lind])
                  {
                     vMd = vi[lind];
                     hMd = hi[lind];
                  }
               }

// 6.2. REDONDEO A LAS MUESTRAS MÁS PROXIMAS
               // Distancia al origen, izquierda
               auxsin = vMi - vi[lini];
               auxcos = hMi - hi[lini];
               Di = (float)sqrt(auxsin * auxsin + auxcos * auxcos) + samples_distance_canvas_[lini][0];				// ec (49) con k=lin

               // Redondeo a la muestra, izquierda
               interpolator_data.mMi1 = FindLowerData (samples_distance_canvas_[lini], pre_sample_i, Di);
               if (interpolator_data.mMi1 > n_paint_samples - 2) interpolator_data.mMi1 = n_paint_samples - 2;
               pre_sample_i = interpolator_data.mMi1;

               // Distancia al origen, derecha
               auxsin = vMd - vi[lind];
               auxcos = hMd - hi[lind];
               Dd = (float)sqrt(auxsin * auxsin + auxcos * auxcos) + samples_distance_canvas_[lind][0];   			// ec (49) con k=lin+1

               // Redondeo a la muestra, derecha
               interpolator_data.mMd1 = FindLowerData (samples_distance_canvas_[lind], pre_sample_d, Dd);
               if (interpolator_data.mMd1 > n_paint_samples - 2) interpolator_data.mMd1 = n_paint_samples - 2;
               pre_sample_d = interpolator_data.mMd1;

// 7. INTERPOLACION BILINEAL

// 7.1 INTERPOLACION SOBRE LA PERPENDICULAR

               // Distancias
               auxsin = vMi - v;
               auxcos = hMi - h;
               Dpi = (float)sqrt(auxsin * auxsin + auxcos * auxcos); // ec. 53 para la linea izquierda
               auxsin = vMd - v;
               auxcos = hMd - h;
               Dpd = (float)sqrt(auxsin * auxsin + auxcos * auxcos); // ec. 53 para la linea derecha

               // Pesos
               if (Dpi + Dpd > 0) pPi = Dpd / (Dpi + Dpd + (float)DBL_EPSILON);   // ec 54
               else pPi = 1;
               pPd = 1 - pPi;             // ec 55

// 7.2 INTERPOLACION SOBRE LAS LINEAS DEL BARRIDO

               // Distancias
               if (interpolator_data.mMi1 < n_paint_samples)
               {
                  d = samples_distance_canvas_[lini][interpolator_data.mMi1+1] - samples_distance_canvas_[lini][interpolator_data.mMi1];
                  Dli = (float)fabs(Di - samples_distance_canvas_[lini][interpolator_data.mMi1]) / (d + (float)DBL_EPSILON);  // ec (56) para la linea izquierda
               }
               else Dli = (float)fabs(Di - samples_distance_canvas_[lini][interpolator_data.mMi1]);      // ec (56) para la linea izquierda

               if (interpolator_data.mMd1 < n_paint_samples)
               {
                  d = samples_distance_canvas_[lind][interpolator_data.mMd1+1] - samples_distance_canvas_[lind][interpolator_data.mMd1];
                  Dld = (float)fabs(Dd - samples_distance_canvas_[lind][interpolator_data.mMd1]) / (d + (float)DBL_EPSILON);  // ec (56) para la linea derecha
               }
               else Dld = (float)fabs(Dd - samples_distance_canvas_[lind][interpolator_data.mMd1]);      // ec (56) para la linea izquierda

               interpolator_data.mMi1 += start_paint_sample;
               interpolator_data.mMd1 += start_paint_sample;
               if (interpolator_data.mMd1 > n_samples_ - 2) interpolator_data.mMd1 = n_samples_ - 2;
// 7.3 CALCULO DE LOS PESOS

               interpolator_data.mPi1 = pPi * (1 - Dli);  // ec 58
               interpolator_data.mPi2 = pPi * Dli;        // ec 59
               interpolator_data.mPd1 = pPd * (1 - Dld);  // ec 60
               interpolator_data.mPd2 = pPd * Dld;        // ec 61

               interpolator_data.pd1 = interpolator_data.mPi1;
               interpolator_data.pd2 = interpolator_data.mPi2;
               interpolator_data.pd3 = interpolator_data.mPd1;
               interpolator_data.pd4 = interpolator_data.mPd2;

               interpolator_data.id1 = GetSampleIndex(interpolator_data.mMi1, interpolator_data.b_lin);
               interpolator_data.id2 = GetSampleIndex(interpolator_data.mMi1+1, interpolator_data.b_lin);
               interpolator_data.id3 = GetSampleIndex(interpolator_data.mMd1, interpolator_data.b_lin+1);
               interpolator_data.id4 = GetSampleIndex(interpolator_data.mMd1+1, interpolator_data.b_lin+1);

               //if (data_format_rows_)
               //{                
               //   interpolator_data.id1 = interpolator_data.mMi1 * n_ascan_ + interpolator_data.b_lin;
               //   interpolator_data.id2 = interpolator_data.id1 + n_ascan_;
               //   interpolator_data.id3 = interpolator_data.mMd1 * n_ascan_ + interpolator_data.b_lin + 1;
               //   interpolator_data.id4 = interpolator_data.id3 + n_ascan_;
               //}
               //else
               //{
               //   interpolator_data.id1 = interpolator_data.b_lin * n_samples_ + interpolator_data.mMi1;
               //   interpolator_data.id2 = interpolator_data.id1 + 1;
               //   interpolator_data.id3 = (interpolator_data.b_lin + 1) * n_samples_ + interpolator_data.mMd1;
               //   interpolator_data.id4 = interpolator_data.id3 + 1;
               //}

               if ((unsigned int)interpolator_data.id1 >= n_data_image_) interpolator_data.id1 = n_data_image_ - 1;
               if ((unsigned int)interpolator_data.id2 >= n_data_image_) interpolator_data.id2 = n_data_image_ - 1;
               if ((unsigned int)interpolator_data.id3 >= n_data_image_) interpolator_data.id3 = n_data_image_ - 1;
               if ((unsigned int)interpolator_data.id4 >= n_data_image_) interpolator_data.id4 = n_data_image_ - 1;

// 7.4 VECINO MAS PROXIMO
               if (pPd > 0.5) interpolator_data.b_lin++;

               if (interpolator_data.pd1 + interpolator_data.pd2 > interpolator_data.pd3 + interpolator_data.pd4)
               {
                  if (interpolator_data.pd1 > interpolator_data.pd2) 
                  {
                     interpolator_data.idv = interpolator_data.id1;
                     interpolator_data.sample = interpolator_data.mMi1;
                     interpolator_data.line = interpolator_data.b_lin;
                  }
                  else 
                  {
                     interpolator_data.idv = interpolator_data.id2;
                     interpolator_data.sample = interpolator_data.mMi1+1;
                     interpolator_data.line = interpolator_data.b_lin;
                  }
               }
               else
               {
                  if (interpolator_data.pd3 > interpolator_data.pd4) 
                  {
                     interpolator_data.idv = interpolator_data.id3;
                     interpolator_data.sample = interpolator_data.mMd1;
                     interpolator_data.line = interpolator_data.b_lin;
                  }
                  else 
                  {
                     interpolator_data.idv = interpolator_data.id4;
                     interpolator_data.sample = interpolator_data.mMd1+1;
                     interpolator_data.line = interpolator_data.b_lin;
                  }
               }
               if ((unsigned int)interpolator_data.idv >= n_data_image_) interpolator_data.idv = n_data_image_ - 1;

               img->interpolator.push_back(interpolator_data);
            }
         }
         h += h_inc;
         if (h_inc > 0) flag_end = h >= x_size_canvas;
         else flag_end = h < 0;
      }
   }
	return EINTP_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CInterpolator::Interpolator_SquareAngular (T_Interpolator *img, int x_size_canvas, int y_size_canvas)
{
int i, j, s, i_sample;
float data_float, d, start_distance, end_distance;
int pre_sample_i = 0;
int pre_sample_d = 0;
float auxsin, auxcos;
float abs_Fv=0, abs_Fh=0;
unsigned short v, h, x, y;
bool primero;
int lin_ant=0, lin=0;
unsigned short lini=0, lind=0;//Líneas de la izq y la dcha
float hci=0, hcf=0, vMi=0, hMi=0, vMd=0, hMd=0, Di=0, Dd=0;
float Dpi=0, Dpd=0, pPi=0, pPd=0, Dli=0, Dld=0;//Variables necesarias para el cálculo de los pesos
int start_paint_line, end_paint_line, n_paint_lines, start_paint_sample, end_paint_sample, n_paint_samples;

	//Compruebo las dimensiones de los vectores
   if (img == NULL) return ELOG(charEINTP_PtrAccess_NULL, EINTP_PtrAccess_NULL)
	if (img->n_paint_lines <= 0) return ELOG(charEINTP_Parameter,EINTP_Parameter);
	if (img->n_paint_lines >  entry_point_axis_data_.size() || img->n_paint_lines > entry_point_angle_.size())
      return ELOG(charEINTP_Parameter,EINTP_Parameter);

   // Variables de optimización de código
   n_paint_lines = img->n_paint_lines;
   n_paint_samples = img->n_paint_samples;
   start_paint_line = img->start_paint_line;
	end_paint_line = img->end_paint_line;
   start_paint_sample = img->start_paint_sample;
	end_paint_sample = img->end_paint_sample;

// BUSCA LOS CUATRO PUNTOS EXTREMOS DE LA IMAGEN

   img->min_axis_line = numeric_limits<float>::max();
   img->max_axis_line = numeric_limits<float>::max() * -1;
   img->min_axis_data = numeric_limits<float>::max() * -1;
   img->max_axis_data = numeric_limits<float>::max();

   //OBTENGO LOS LIMITES DE LA IMAGEN
   //Puntos iniciales de cada ascan.
   img->start_axis_line.resize(img->n_paint_lines);

   //Puntos finales de cada ascan
   img->end_axis_line.resize(img->n_paint_lines);

   //Simultáneamente calculo los límites absolutos de mi imagen
   // Limites de la imagen adquirida dentro del tamaño de la pantalla donde se va a pintar 
   start_distance = start_range_ + samples_distance_[start_paint_sample];
   end_distance = start_range_ + samples_distance_[end_paint_sample];

   img->min_axis_data = sqr_start_axis_data_ = sqr_entry_point_axis_data_ - start_distance * sqr_entry_point_angle_cos_;
   img->max_axis_data = sqr_end_axis_data_ = sqr_entry_point_axis_data_ - end_distance * sqr_entry_point_angle_cos_;

   for (i=start_paint_line, j=0; i<=end_paint_line && j<n_paint_lines; i++, j++)
   {
      data_float = entry_point_axis_line_[i] + start_distance * sqr_entry_point_angle_sin_;
      if(data_float < img->min_axis_line) img->min_axis_line = data_float;
      if(data_float > img->max_axis_line) img->max_axis_line = data_float;
      img->start_axis_line[j] = data_float;

      data_float = entry_point_axis_line_[i] + end_distance * sqr_entry_point_angle_sin_;
      if(data_float < img->min_axis_line) img->min_axis_line = data_float;
      if(data_float > img->max_axis_line) img->max_axis_line = data_float;
      img->end_axis_line[j] = data_float;
   }

// 3. CONVIERTO LOS PIXELES AL SISTEMA DE COORDENADAS DE LA IMAGEN

   // 3.1 ANALIZO LA RELACION DE ASPECTO

   //sqr_samples_distance_canvas_.resize(n_paint_samples);

   if (img->max_axis_line - img->min_axis_line == 0) img->factor_x = 1;
   else img->factor_x = (float)x_size_canvas / (img->max_axis_line - img->min_axis_line);

   if (img->max_axis_data - img->min_axis_data == 0) img->factor_y = 1;
   else img->factor_y = (float)y_size_canvas / (img->max_axis_data - img->min_axis_data);

   abs_Fv = (float)fabs(img->factor_y);
   abs_Fh = (float)fabs(img->factor_x);

   if (!aspect_ratio_)
   {
// 3. SISTEMA DE COORDENADAS - CAMBIOS DE VARIABLE
//    Hago la conversión al paso mínimo entre el paso horizontal y el vertical

// 3.1 NO MANTENGO LA RELACION DE ASPECTO
//     Calcula los extremos de la imagen
      //Se puede optimizar, estoy recalculando hi, vi, hf y vf
      sqr_vi = (sqr_start_axis_data_ - img->min_axis_data) * img->factor_y; // ec 17
      sqr_vf = (sqr_end_axis_data_ - img->min_axis_data) * img->factor_y;   // ec 19
      for (i=0; i<n_paint_lines; i++)
      {
         hi[i] = (img->start_axis_line[i] - img->min_axis_line) * img->factor_x;     // ec 16
         hf[i] = (img->end_axis_line[i] - img->min_axis_line) * img->factor_x;       // ec 18
      }
      data_float = (float)sqrt(abs_Fh * sqr_entry_point_angle_sin_ * abs_Fh * sqr_entry_point_angle_sin_ + abs_Fv * sqr_entry_point_angle_cos_ * abs_Fv * sqr_entry_point_angle_cos_);
      for (s=0; s<n_paint_samples; s++)
         sqr_samples_distance_canvas_[s] = samples_distance_[s] * data_float;

      img->offset_x = 0;
      img->offset_y = 0;

      //%Indices a los limites de la imagen en pixeles (en este caso toda la imagen)
      y_pixel_min_ = Round32(img->offset_y);
      y_pixel_max_ = y_size_canvas - Round32(img->offset_y) - 1;
      x_pixel_min_ = Round32(img->offset_x);
      x_pixel_max_ = x_size_canvas - Round32(img->offset_x) - 1;

      if (orthogonal_data_format_orientation_)
      {
         for (i_sample = start_paint_sample, j = 0; j < n_paint_samples && i_sample < n_samples_; j++, i_sample++)
         {
            for (i = 0; i < n_paint_lines; i++)
            {
               x = Round32(((img->start_axis_line[i] + (samples_distance_[i_sample] - samples_distance_[start_paint_sample]) * sqr_entry_point_angle_sin_) - img->min_axis_line) * img->factor_x);
               y = Round32(((sqr_start_axis_data_ - (samples_distance_[i_sample] - samples_distance_[start_paint_sample]) * sqr_entry_point_angle_cos_) - img->min_axis_data) * img->factor_y);
               img->position_to_pixel_xy[j][i].y = x;
               img->position_to_pixel_xy[j][i].x = y;
               img->position_to_pixel_yx[i][j].y = x;
               img->position_to_pixel_yx[i][j].x = y;
            }
         }
      }
      else
      {
         for (i_sample = start_paint_sample, j = 0; j < n_paint_samples && i_sample < n_samples_; j++, i_sample++)
         {
            for (i = 0; i < n_paint_lines; i++)
            {
               x = Round32(((img->start_axis_line[i] + (samples_distance_[i_sample] - samples_distance_[start_paint_sample]) * sqr_entry_point_angle_sin_) - img->min_axis_line) * img->factor_x);
               y = Round32(((sqr_start_axis_data_ - (samples_distance_[i_sample] - samples_distance_[start_paint_sample]) * sqr_entry_point_angle_cos_) - img->min_axis_data) * img->factor_y);
               img->position_to_pixel_xy[i][j].x = x;
               img->position_to_pixel_xy[i][j].y = y;
               img->position_to_pixel_yx[j][i].x = x;
               img->position_to_pixel_yx[j][i].y = y;
            }
         }
      }
   }
   else//La relación de aspecto habilitada (ESTO SOLO ESTABA EN SITAU)
   {
      //%3.2 MANTENGO LA RELACION DE ASPECTO
      img->factor_min = abs_Fv;    // %ec 21
      if (img->factor_min > img->factor_x) img->factor_min = img->factor_x;

      img->offset_x = (x_size_canvas - img->factor_min * (img->max_axis_line - img->min_axis_line)) / 2; //%ec 27
      img->offset_y = (y_size_canvas + img->factor_min * (img->max_axis_data - img->min_axis_data)) / 2; //%ec 28
      //%Indices a los limites de la imagen en pixeles (dependerá del centrado)
      //Los inicializo para buscar los máximos y los mínimos a la vez que ejecuto el bucle
      x_pixel_min_ = INT_MAX;
      x_pixel_max_ = INT_MIN;
      sqr_vi= (img->min_axis_data - sqr_start_axis_data_) * img->factor_min + img->offset_y;  //%ec 24
      sqr_vf = (img->min_axis_data - sqr_end_axis_data_) * img->factor_min + img->offset_y;  //ec 26
      y_pixel_min_ = Round32((float)floor(sqr_vi + (float)0.5));
      y_pixel_max_ = Round32((float)floor(sqr_vf + (float)0.5));

      for (i=0; i<n_paint_lines; i++)
      {
         hi[i] = (img->start_axis_line[i] - img->min_axis_line) * img->factor_min + img->offset_x;  //%ec 23
         hf[i] = (img->end_axis_line[i] - img->min_axis_line) * img->factor_min + img->offset_x;  //%ec 25
         if (hi[i] < x_pixel_min_) x_pixel_min_ = Round32((float)floor(hi[i] + (float)0.5));
         if (hf[i] < x_pixel_min_) x_pixel_min_ = Round32((float)floor(hf[i] + (float)0.5));
         if (hi[i] > x_pixel_max_) x_pixel_max_ = Round32((float)floor(hi[i] + (float)0.5));
         if (hf[i] > x_pixel_max_) x_pixel_max_ = Round32((float)floor(hf[i] + (float)0.5));
      }
      for (s=0; s<n_paint_samples; s++)
         sqr_samples_distance_canvas_[s] = img->factor_min * samples_distance_[s];

      if (orthogonal_data_format_orientation_)
      {
         for (i_sample = start_paint_sample, j = 0; j < n_paint_samples && i_sample < n_samples_; j++, i_sample++)
         {
            for (i = 0; i < n_paint_lines; i++)
            {
               x = Round32(((img->start_axis_line[i] + (samples_distance_[i_sample] - samples_distance_[start_paint_sample]) * sqr_entry_point_angle_sin_) - img->min_axis_line) * img->factor_min + img->offset_x);
               y = Round32((img->min_axis_data - (sqr_start_axis_data_ - (samples_distance_[i_sample] - samples_distance_[start_paint_sample]) * sqr_entry_point_angle_cos_)) * img->factor_min + img->offset_y);
               img->position_to_pixel_xy[j][i].y = x;
               img->position_to_pixel_xy[j][i].x = y;
               img->position_to_pixel_yx[i][j].y = x;
               img->position_to_pixel_yx[i][j].x = y;
            }
         }
      }
      else
      {
         for (i_sample = start_paint_sample, j = 0; j < n_paint_samples && i_sample < n_samples_; j++, i_sample++)
         {
            for (i = 0; i < n_paint_lines; i++)
            {
               x = Round32(((img->start_axis_line[i] + (samples_distance_[i_sample] - samples_distance_[start_paint_sample]) * sqr_entry_point_angle_sin_) - img->min_axis_line) * img->factor_min + img->offset_x);
               y = Round32((img->min_axis_data - (sqr_start_axis_data_ - (samples_distance_[i_sample] - samples_distance_[start_paint_sample]) * sqr_entry_point_angle_cos_)) * img->factor_min + img->offset_y);
               img->position_to_pixel_xy[i][j].x = x;
               img->position_to_pixel_xy[i][j].y = y;
               img->position_to_pixel_yx[j][i].x = x;
               img->position_to_pixel_yx[j][i].y = y;
            }
         }
      }
   }
// 4. CALCULOS PREVIOS – ECUACIONES DE LAS RECTAS
// 4.1. Todos los cálculos que siguen se basan en consideraciones geométricas, y
//      por lo tanto es conveniente expresar las líneas del barrido en la forma

   sqr_a = (hf[0] - hi[0]) / (sqr_vf - sqr_vi + (float)DBL_EPSILON);  // ec 30
   data_float = sqr_a * sqr_vi;
   for (i=0; i<n_paint_lines; i++) b[i] = hi[i] - data_float;                             // ec 31

// 4.2. Además se necesitan las ecuaciones de las rectas que unen los puntos
//      extremos entre lineas del barrido
   sqr_ap = -1 / (sqr_a + (float)DBL_EPSILON);   //%ecs. 41 y 42

   img->interpolator.clear();
   lines_cutting_ascan.resize(n_paint_lines);

   for (v=0; v<y_size_canvas; v++) // Coordenada y de cada pixel
   {
      //%5. CORTO LOS ASCAN CON RECTAS VERICALES
      data_float = sqr_a * v;
      for (i=0; i<n_paint_lines; i++) lines_cutting_ascan[i] = Round32(data_float + b[i]);      //%ec 36    

      sqr_first_cutting_vertical_line_ = lines_cutting_ascan[0];//.front();
      sqr_last_cutting_vertical_line_ = lines_cutting_ascan[n_paint_lines-1];//.back();
     
      primero = true; //%bandera para tratar al primer punto de forma distinta
      for (h=lin_ant=lin=0; h<x_size_canvas; h++)//Coordenada x de cada pixel
      {
         //%Solo calculo si estoy dentro de la zona del barrido
         if (h >= sqr_first_cutting_vertical_line_ && h <= sqr_last_cutting_vertical_line_  && v >= y_pixel_min_ && v <= y_pixel_max_ )
         {
// 5. DETERMINACION DE LAS LINEAS ADYACENTES
            interpolator_data.x = h;
            interpolator_data.y = v;

            if (primero)
            {// Si es el primero de la fila, busco cual es la linea que tiene a la izquierda
               lin = 0;
               float hi_ant = -1;
               int idx = lin;
               while (idx < n_paint_lines && lines_cutting_ascan[idx] <= h) // ec 37: recorro las lineas del barrido hasta que encuento la que está a la derecha
               {
                   if (hi_ant != lines_cutting_ascan[idx]) lin = idx;
                   hi_ant = lines_cutting_ascan[idx];
                   idx++;
               }
               //while (lin < n_paint_lines && lines_cutting_ascan[lin] <= h) // ec 37: recorro las lineas del barrido hasta que encuento la que está a la derecha
               //   lin++;
               //lin--;
               primero = false;
            }
            else
            {
               lin = lin_ant;
               float hi_ant = -1;
               int idx = lin;
               while (idx < n_paint_lines && lines_cutting_ascan[idx] <= h) // ec 37: recorro las lineas del barrido hasta que encuento la que está a la derecha
               {
                   if (hi_ant != lines_cutting_ascan[idx]) lin = idx;
                   hi_ant = lines_cutting_ascan[idx];
                   idx++;
               }
               //while (lin < n_paint_lines && lines_cutting_ascan[lin] <= h) // ec 37: comparo con la siguiente linea
               //   lin++;
               //lin--;
            }
            
            lin_ant = lin;
            interpolator_data.b_lin = lin + start_paint_line;
            
            lini = lin;     // Indice a la linea izquierda
            lind = lin + 1;   // Indice a la linea derecha

            if (lind < 0) lind = 0;
            if (lini < 0) lini = 0;
            if ((unsigned short)n_paint_lines <= lini) lini = (unsigned short)n_paint_lines - 1;
            if ((unsigned short)n_paint_lines <= lind) lind = (unsigned short)n_paint_lines - 1;

            if (v < sqr_vi && v > sqr_vf) //%ec. 38
            {
               lin_ant = 0;
            }
            else
            {
// 6. BUSCO LAS 4 MUESTRAS MAS PROXIMAS

// 6.1. CORTE CON LA PERPENDICULAR A LA BISECTRIZ

               //%corte con la recta izquierda
               if (lini < n_paint_lines-1)
               {
                  vMi = (h - sqr_ap * v - b[lini]) / (sqr_a - sqr_ap + (float)DBL_EPSILON);  // ec (47) con k = lin
                  hMi = sqr_a * vMi + b[lini];                              // ec (48) con k = lin
                  if (vMi > sqr_vf) // estoy fuera del barrido
                  {
                     vMi = sqr_vf;
                     hMi = hf[lini];
                  }
                  if (vMi < sqr_vi) // estoy fuera del barrido
                  {
                     vMi = sqr_vi;
                     hMi = hi[lini];
                  } 
               }
               if (lini < n_paint_lines-1 && lind < n_paint_lines)
               {
                  // corte con la recta derecha
                  vMd = (h - sqr_ap * v - b[lind]) / (sqr_a - sqr_ap + (float)DBL_EPSILON);  // ec (47) con k = lin+1
                  hMd = sqr_a * vMd + b[lind];                              // ec (48) con k = lin+1
                  if (vMd > sqr_vf) // estoy fuera del barrido
                  {
                     vMd = sqr_vf;
                     hMd = hf[lind];
                  }
                  if (vMd < sqr_vi)
                  {
                     vMd = sqr_vi;
                     hMd = hi[lind];
                  }
               }

// 6.2. REDONDEO A LAS MUESTRAS MÁS PROXIMAS
               // Distancia al origen, izquierda
               auxsin = vMi - sqr_vi;
               auxcos = hMi - hi[lini];
               Di = (float)sqrt(auxsin * auxsin + auxcos * auxcos) + sqr_samples_distance_canvas_[0];				// ec (49) con k=lin

               // Redondeo a la muestra, izquierda
               interpolator_data.mMi1 = FindLowerData (sqr_samples_distance_canvas_, pre_sample_i, Di);
               if (interpolator_data.mMi1 > n_paint_samples - 2) interpolator_data.mMi1 = n_paint_samples - 2;
               pre_sample_i = interpolator_data.mMi1;

               // Distancia al origen, derecha
               auxsin = vMd - sqr_vi;
               auxcos = hMd - hi[lind];
               Dd = (float)sqrt(auxsin * auxsin + auxcos * auxcos) + sqr_samples_distance_canvas_[0];   			// ec (49) con k=lin+1

               // Redondeo a la muestra, derecha
               interpolator_data.mMd1 = FindLowerData (sqr_samples_distance_canvas_, pre_sample_d, Dd);
               if (interpolator_data.mMd1 > n_paint_samples - 2) interpolator_data.mMd1 = n_paint_samples - 2;
               pre_sample_d = interpolator_data.mMd1;

// 7. INTERPOLACION BILINEAL

// 7.1 INTERPOLACION SOBRE LA PERPENDICULAR

               // Distancias
               auxsin = vMi - v;
               auxcos = hMi - h;
               Dpi = (float)sqrt(auxsin * auxsin + auxcos * auxcos); // ec. 53 para la linea izquierda
               auxsin = vMd - v;
               auxcos = hMd - h;
               Dpd = (float)sqrt(auxsin * auxsin + auxcos * auxcos); // ec. 53 para la linea derecha

               // Pesos
               if (Dpi + Dpd > 0) pPi = Dpd / (Dpi + Dpd + (float)DBL_EPSILON);   // ec 54
               else pPi = 1;
               pPd = 1 - pPi;             // ec 55

// 7.2 INTERPOLACION SOBRE LAS LINEAS DEL BARRIDO

               // Distancias
               if (interpolator_data.mMi1 < n_paint_samples)
               {
                  d = sqr_samples_distance_canvas_[interpolator_data.mMi1+1] - sqr_samples_distance_canvas_[interpolator_data.mMi1];
                  Dli = (float)fabs(Di - sqr_samples_distance_canvas_[interpolator_data.mMi1]) / (d + (float)DBL_EPSILON);  // ec (56) para la linea izquierda
               }
               else Dli = (float)fabs(Di - sqr_samples_distance_canvas_[interpolator_data.mMi1]);      // ec (56) para la linea izquierda

               if (interpolator_data.mMd1 < n_paint_samples)
               {
                  d = sqr_samples_distance_canvas_[interpolator_data.mMd1+1] - sqr_samples_distance_canvas_[interpolator_data.mMd1];
                  Dld = (float)fabs(Dd - sqr_samples_distance_canvas_[interpolator_data.mMd1]) / (d + (float)DBL_EPSILON);  // ec (56) para la linea derecha
               }
               else Dld = (float)fabs(Dd - sqr_samples_distance_canvas_[interpolator_data.mMd1]);      // ec (56) para la linea izquierda

               interpolator_data.mMi1 += img->start_paint_sample;
               interpolator_data.mMd1 += img->start_paint_sample;
               if (interpolator_data.mMd1 > n_samples_ - 2) interpolator_data.mMd1 = n_samples_ - 2;
// 7.3 CALCULO DE LOS PESOS

               interpolator_data.mPi1 = pPi * (1 - Dli);  // ec 58
               interpolator_data.mPi2 = pPi * Dli;        // ec 59
               interpolator_data.mPd1 = pPd * (1 - Dld);  // ec 60
               interpolator_data.mPd2 = pPd * Dld;        // ec 61

               interpolator_data.pd1 = interpolator_data.mPi1;
               interpolator_data.pd2 = interpolator_data.mPi2;
               interpolator_data.pd3 = interpolator_data.mPd1;
               interpolator_data.pd4 = interpolator_data.mPd2;

               interpolator_data.id1 = GetSampleIndex(interpolator_data.mMi1, interpolator_data.b_lin);
               interpolator_data.id2 = GetSampleIndex(interpolator_data.mMi1+1, interpolator_data.b_lin);
               interpolator_data.id3 = GetSampleIndex(interpolator_data.mMd1, interpolator_data.b_lin+1);
               interpolator_data.id4 = GetSampleIndex(interpolator_data.mMd1+1, interpolator_data.b_lin+1);

               //if (data_format_rows_)
               //{
               //   //data_format_blocks_ = 2;
               //   interpolator_data.id1 = interpolator_data.b_lin + interpolator_data.mMi1 * n_ascan_;
               //   interpolator_data.id3 = interpolator_data.id1 + 1;
               //   interpolator_data.id2 = interpolator_data.id1 + n_ascan_;
               //   interpolator_data.id4 = interpolator_data.id2 + 1;
               //}
               //else
               //{
               //   interpolator_data.id1 = interpolator_data.b_lin * n_samples_ + interpolator_data.mMi1;
               //   interpolator_data.id2 = interpolator_data.id1 + 1;
               //   interpolator_data.id3 = (interpolator_data.b_lin + 1) * n_samples_ + interpolator_data.mMd1;
               //   interpolator_data.id4 = interpolator_data.id3 + 1;
               //}
               if ((unsigned int)interpolator_data.id1 >= n_data_image_) interpolator_data.id1 = n_data_image_ - 1;
               if ((unsigned int)interpolator_data.id2 >= n_data_image_) interpolator_data.id2 = n_data_image_ - 1;
               if ((unsigned int)interpolator_data.id3 >= n_data_image_) interpolator_data.id3 = n_data_image_ - 1;
               if ((unsigned int)interpolator_data.id4 >= n_data_image_) interpolator_data.id4 = n_data_image_ - 1;

// 7.4 VECINO MAS PROXIMO
               if (pPd > 0.5) interpolator_data.b_lin++;

               if (interpolator_data.pd1 + interpolator_data.pd2 > interpolator_data.pd3 + interpolator_data.pd4)
               {
                  if (interpolator_data.pd1 > interpolator_data.pd2) 
                  {
                     interpolator_data.idv = interpolator_data.id1;
                     interpolator_data.sample = interpolator_data.mMi1;
                     interpolator_data.line = interpolator_data.b_lin;
                  }
                  else 
                  {
                     interpolator_data.idv = interpolator_data.id2;
                     interpolator_data.sample = interpolator_data.mMi1+1;
                     interpolator_data.line = interpolator_data.b_lin;
                  }
               }
               else
               {
                  if (interpolator_data.pd3 > interpolator_data.pd4) 
                  {
                     interpolator_data.idv = interpolator_data.id3;
                     interpolator_data.sample = interpolator_data.mMd1;
                     interpolator_data.line = interpolator_data.b_lin;
                  }
                  else 
                  {
                     interpolator_data.idv = interpolator_data.id4;
                     interpolator_data.sample = interpolator_data.mMd1+1;
                     interpolator_data.line = interpolator_data.b_lin;
                  }
               }
               if ((unsigned int)interpolator_data.idv >= n_data_image_) interpolator_data.idv = n_data_image_ - 1;
               img->interpolator.push_back(interpolator_data);
            }
         }
      }
   }
	return EINTP_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CInterpolator::Interpolator_Square (T_Interpolator *img, int x_size_canvas, int y_size_canvas)
{
int i, j, s;
float d, start_distance, end_distance;
int pre_sample_i = 0;
int pre_sample_d = 0;
float abs_Fv=0, abs_Fh=0;
unsigned short v, h, x, y;
bool primero;
int lin_ant=0, lin=0;
unsigned short lini=0, lind=0;//Líneas de la izq y la dcha
float hci=0, hcf=0, vMi=0, hMi=0, vMd=0, hMd=0, Di=0, Dd=0;
float Dpi=0, Dpd=0, pPi=0, pPd=0, Dli=0, Dld=0;//Variables necesarias para el cálculo de los pesos
int start_paint_line, end_paint_line, n_paint_lines, start_paint_sample, end_paint_sample, n_paint_samples;

	//Compruebo las dimensiones de los vectores
   if (img == NULL) return ELOG(charEINTP_PtrAccess_NULL, EINTP_PtrAccess_NULL)
	if (img->n_paint_lines <= 0) return ELOG(charEINTP_Parameter,EINTP_Parameter);
	if (img->n_paint_lines >  entry_point_axis_data_.size() || img->n_paint_lines > entry_point_angle_.size())
      return ELOG(charEINTP_Parameter,EINTP_Parameter);

   // Variables de optimización de código
   n_paint_lines = img->n_paint_lines;
   n_paint_samples = img->n_paint_samples;
   start_paint_line = img->start_paint_line;
	end_paint_line = img->end_paint_line;
   start_paint_sample = img->start_paint_sample;
	end_paint_sample = img->end_paint_sample;

// BUSCA LOS CUATRO PUNTOS EXTREMOS DE LA IMAGEN

   //Simultáneamente calculo los límites absolutos de mi imagen
   // Limites de la imagen adquirida dentro del tamaño de la pantalla donde se va a pintar
   sqr_entry_point_axis_data_ = entry_point_axis_data_[start_paint_line];
   
   start_distance = start_range_ + samples_distance_[start_paint_sample];
   end_distance = start_range_ + samples_distance_[end_paint_sample];

   img->min_axis_data = sqr_start_axis_data_ = sqr_entry_point_axis_data_ - start_distance;
   img->max_axis_data = sqr_end_axis_data_ = sqr_entry_point_axis_data_ - end_distance;
   img->min_axis_line = entry_point_axis_line_[start_paint_line];
   img->max_axis_line = entry_point_axis_line_[end_paint_line];

// 3. CONVIERTO LOS PIXELES AL SISTEMA DE COORDENADAS DE LA IMAGEN

   // 3.1 ANALIZO LA RELACION DE ASPECTO

   //sqr_samples_distance_canvas_.resize(n_paint_samples);

   if (img->max_axis_line - img->min_axis_line == 0) img->factor_x = 1;
   else img->factor_x = (float)x_size_canvas / (img->max_axis_line - img->min_axis_line);

   if (img->max_axis_data - img->min_axis_data == 0) img->factor_y = 1;
   else img->factor_y = (float)y_size_canvas / (img->max_axis_data - img->min_axis_data);

   abs_Fv = (float)fabs(img->factor_y);
   abs_Fh = (float)fabs(img->factor_x);

   if (!aspect_ratio_)
   {
// 3. SISTEMA DE COORDENADAS - CAMBIOS DE VARIABLE
//    Hago la conversión al paso mínimo entre el paso horizontal y el vertical

// 3.1 NO MANTENGO LA RELACION DE ASPECTO
//     Calcula los extremos de la imagen
      sqr_vi = (sqr_start_axis_data_ - img->min_axis_data) * img->factor_y; // ec 17
      sqr_vf = (sqr_end_axis_data_ - img->min_axis_data) * img->factor_y;   // ec 19
      for (i=start_paint_line, j=0; i<=end_paint_line && j<n_paint_lines; i++, j++)
      {
         hi[j] = Round32((entry_point_axis_line_[i] - img->min_axis_line) * img->factor_x);     // ec 16
      }
      for (s=0; s<n_paint_samples; s++)
         sqr_samples_distance_canvas_[s] = samples_distance_[s] * abs_Fv;

      img->offset_x = 0;
      img->offset_y = 0;

      //%Indices a los limites de la imagen en pixeles (en este caso toda la imagen)
      y_pixel_min_ = Round32(img->offset_y);
      y_pixel_max_ = y_size_canvas - Round32(img->offset_y) - 1;
      x_pixel_min_ = Round32(img->offset_x);
      x_pixel_max_ = x_size_canvas - Round32(img->offset_x) - 1;

      if (orthogonal_data_format_orientation_)
      {
         for (j = 0; j < n_samples_; j++)
         {
            if (j < start_paint_sample) y = 0;
            else y = Round32(((sqr_start_axis_data_ - (samples_distance_[j] - samples_distance_[start_paint_sample])) - img->min_axis_data) * img->factor_y);
            for (i = 0; i < n_ascan_; i++)
            {
               if (i < start_paint_line) x = 0;
               else x = Round32((entry_point_axis_line_[i] - img->min_axis_line) * img->factor_x);
               img->position_to_pixel_xy[j][i].y = x;
               img->position_to_pixel_xy[j][i].x = y;
               img->position_to_pixel_yx[i][j].y = x;
               img->position_to_pixel_yx[i][j].x = y;
            }
         }
         //for (i_sample = start_paint_sample, j = 0; j < n_paint_samples && i_sample < n_samples_; j++, i_sample++)
         //{
         //   y = Round32(((sqr_start_axis_data_ - (samples_distance_[i_sample] - samples_distance_[start_paint_sample])) - img->min_axis_data) * img->factor_y);
         //   for (i_line = start_paint_line, i = 0; i < n_paint_lines && i_line < n_ascan_; i++, i_line++)
         //   {
         //      x = Round32((entry_point_axis_line_[i_line] - img->min_axis_line) * img->factor_x);
         //      img->position_to_pixel_xy[j][i].y = x;
         //      img->position_to_pixel_xy[j][i].x = y;
         //      img->position_to_pixel_yx[i][j].y = x;
         //      img->position_to_pixel_yx[i][j].x = y;
         //   }
         //}
      }
      else
      {
         for (j = 0; j < n_samples_; j++)
         {
            if (j < start_paint_sample) y = 0;
            else y = Round32(((sqr_start_axis_data_ - (samples_distance_[j] - samples_distance_[start_paint_sample])) - img->min_axis_data) * img->factor_y);
            for (i = 0; i < n_ascan_; i++)
            {
               if (i < start_paint_line) x = 0;
               else x = Round32((entry_point_axis_line_[i] - img->min_axis_line) * img->factor_x);
               img->position_to_pixel_xy[i][j].x = x;
               img->position_to_pixel_xy[i][j].y = y;
               img->position_to_pixel_yx[j][i].x = x;
               img->position_to_pixel_yx[j][i].y = y;
            }
         }
         //for (i_sample = start_paint_sample, j = 0; j < n_paint_samples && i_sample < n_samples_; j++, i_sample++)
         //{
         //   y = Round32(((sqr_start_axis_data_ - (samples_distance_[i_sample] - samples_distance_[start_paint_sample])) - img->min_axis_data) * img->factor_y);
         //   for (i_line = start_paint_line, i = 0; i < n_paint_lines && i_line < n_ascan_; i++, i_line++)
         //   {
         //      x = Round32((entry_point_axis_line_[i_line] - img->min_axis_line) * img->factor_x);
         //      img->position_to_pixel_xy[i][j].x = x;
         //      img->position_to_pixel_xy[i][j].y = y;
         //      img->position_to_pixel_yx[j][i].x = x;
         //      img->position_to_pixel_yx[j][i].y = y;
         //   }
         //}
      }
   }
   else//La relación de aspecto habilitada (ESTO SOLO ESTABA EN SITAU)
   {
      //%3.2 MANTENGO LA RELACION DE ASPECTO
      img->factor_min = abs_Fv;    // %ec 21
      if (img->factor_min > img->factor_x) img->factor_min = img->factor_x;

      img->offset_x = (x_size_canvas - img->factor_min * (img->max_axis_line - img->min_axis_line)) / 2; //%ec 27
      img->offset_y = (y_size_canvas + img->factor_min * (img->max_axis_data - img->min_axis_data)) / 2; //%ec 28
      //%Indices a los limites de la imagen en pixeles (dependerá del centrado)
      //Los inicializo para buscar los máximos y los mínimos a la vez que ejecuto el bucle
      sqr_vi = (img->min_axis_data - sqr_start_axis_data_) * img->factor_min + img->offset_y;  //%ec 24
      sqr_vf = (img->min_axis_data - sqr_end_axis_data_) * img->factor_min + img->offset_y;  //ec 26
      y_pixel_min_ = Round32((float)floor(sqr_vi + (float)0.5));
      y_pixel_max_ = Round32((float)floor(sqr_vf + (float)0.5));

      for (i=start_paint_line, j=0; i<=end_paint_line && j<n_paint_lines; i++, j++)
         hi[j] = Round32((entry_point_axis_line_[i] - img->min_axis_line) * img->factor_min + img->offset_x);  //%ec 23
      x_pixel_min_ = hi[0];
      x_pixel_max_ = hi[n_paint_lines-1];

      for (s=0; s<n_paint_samples; s++)
         sqr_samples_distance_canvas_[s] = img->factor_min * samples_distance_[s];

      if (orthogonal_data_format_orientation_)
      {
         for (j = 0; j < n_samples_; j++)
         {
            if (j < start_paint_sample) y = 0;
            else y = Round32((img->min_axis_data - (sqr_start_axis_data_ - (samples_distance_[j] - samples_distance_[start_paint_sample]))) * img->factor_min + img->offset_y);              
            for (i = 0; i < n_ascan_; i++)
            {
               if (i < start_paint_line) x = 0;
               else x = Round32((entry_point_axis_line_[i] - img->min_axis_line) * img->factor_min + img->offset_x);
               img->position_to_pixel_xy[j][i].y = x;
               img->position_to_pixel_xy[j][i].x = y;
               img->position_to_pixel_yx[i][j].y = x;
               img->position_to_pixel_yx[i][j].x = y;
            }
         }
         //for (i_sample = start_paint_sample, j = 0; j < n_paint_samples && i_sample < n_samples_; j++, i_sample++)
         //{
         //   y = Round32((img->min_axis_data - (sqr_start_axis_data_ - (samples_distance_[i_sample] - samples_distance_[start_paint_sample]))) * img->factor_min + img->offset_y);
         //   for (i_line = start_paint_line, i = 0; i < n_paint_lines && i_line < n_ascan_; i++, i_line++)
         //   {
         //      x = Round32((entry_point_axis_line_[i_line] - img->min_axis_line) * img->factor_min + img->offset_x);
         //      img->position_to_pixel_xy[j][i].y = x;
         //      img->position_to_pixel_xy[j][i].x = y;
         //      img->position_to_pixel_yx[i][j].y = x;
         //      img->position_to_pixel_yx[i][j].x = y;
         //   }
         //}
      }
      else
      {
         for (j = 0; j < n_samples_; j++)
         {
            if (j < start_paint_sample) y = 0;
            else y = Round32((img->min_axis_data - (sqr_start_axis_data_ - (samples_distance_[j] - samples_distance_[start_paint_sample]))) * img->factor_min + img->offset_y);
            for (i = 0; i < n_ascan_; i++)
            {
               if (i < start_paint_line) x = 0;
               else x = Round32((entry_point_axis_line_[i] - img->min_axis_line) * img->factor_min + img->offset_x);
               img->position_to_pixel_xy[i][j].x = x;
               img->position_to_pixel_xy[i][j].y = y;
               img->position_to_pixel_yx[j][i].x = x;
               img->position_to_pixel_yx[j][i].y = y;
            }
         }
         //for (i_sample = start_paint_sample, j = 0; j < n_paint_samples && i_sample < n_samples_; j++, i_sample++)
         //{
         //   y = Round32((img->min_axis_data - (sqr_start_axis_data_ - (samples_distance_[i_sample] - samples_distance_[start_paint_sample]))) * img->factor_min + img->offset_y);
         //   for (i_line = start_paint_line, i = 0; i < n_paint_lines && i_line < n_ascan_; i++, i_line++)
         //   {
         //      x = Round32((entry_point_axis_line_[i_line] - img->min_axis_line) * img->factor_min + img->offset_x);
         //      img->position_to_pixel_xy[i][j].x = x;
         //      img->position_to_pixel_xy[i][j].y = y;
         //      img->position_to_pixel_yx[j][i].x = x;
         //      img->position_to_pixel_yx[j][i].y = y;
         //   }
         //}
      }
   }

   img->interpolator.clear();
   sqr_first_cutting_vertical_line_ = Round32(hi[0]);
   sqr_last_cutting_vertical_line_ = Round32(hi[n_paint_lines-1]);

   for (v=0; v<y_size_canvas; v++) // Coordenada y de cada pixel
   {    
      primero = true; //%bandera para tratar al primer punto de forma distinta
      for (h=lin_ant=lin=0; h<x_size_canvas; h++)//Coordenada x de cada pixel
      {
         if (h >= sqr_first_cutting_vertical_line_ && h <= sqr_last_cutting_vertical_line_  && v >= y_pixel_min_ && v <= y_pixel_max_ )
         {
// 5. DETERMINACION DE LAS LINEAS ADYACENTES
            interpolator_data.x = h;
            interpolator_data.y = v;

            if (primero)
            {// Si es el primero de la fila, busco cual es la linea que tiene a la izquierda
               lin = 0;
               float hi_ant = -1;
               int idx = lin;
               while (idx < n_paint_lines && hi[idx] <= h) // ec 37: recorro las lineas del barrido hasta que encuento la que está a la derecha
               {
                   if (hi_ant != hi[idx]) lin = idx;
                   hi_ant = hi[idx];
                   idx++;
               }
               //lin--;
               primero = false;
            }
            else
            {
               lin = lin_ant;
               float hi_ant = -1;
               int idx = lin;
               while (idx < n_paint_lines && hi[idx] <= h) // ec 37: comparo con la siguiente linea
               {
                   if (hi_ant != hi[idx]) lin = idx;
                   hi_ant = hi[idx];
                   idx++;
               }
               //lin--;
            }
            
            lin_ant = lin;
            interpolator_data.b_lin = lin + start_paint_line;
            
            lini = lin;     // Indice a la linea izquierda
            lind = lin + 1;   // Indice a la linea derecha

            if (lind < 0) lind = 0;
            if (lini < 0) lini = 0;
            if ((unsigned short)n_paint_lines <= lini) lini = (unsigned short)n_paint_lines - 1;
            if ((unsigned short)n_paint_lines <= lind) lind = (unsigned short)n_paint_lines - 1;

            if (v < sqr_vi && v > sqr_vf) 
               lin_ant = 0;//%ec. 38
            else
            {
// 6. BUSCO LAS 4 MUESTRAS MAS PROXIMAS

// 6.2. REDONDEO A LAS MUESTRAS MÁS PROXIMAS
               // Distancia al origen, izquierda
               Di = v - sqr_vi + sqr_samples_distance_canvas_[0];				// ec (49) con k=lin

               // Redondeo a la muestra, izquierda
               interpolator_data.mMi1 = FindLowerData (sqr_samples_distance_canvas_, pre_sample_i, Di);
               if (interpolator_data.mMi1 > n_paint_samples - 2) interpolator_data.mMi1 = n_paint_samples - 2;
               pre_sample_i = interpolator_data.mMi1;

               // Distancia al origen, derecha
               Dd = v - sqr_vi + sqr_samples_distance_canvas_[0];				// ec (49) con k=lin

               // Redondeo a la muestra, derecha
               interpolator_data.mMd1 = FindLowerData (sqr_samples_distance_canvas_, pre_sample_d, Dd);
               if (interpolator_data.mMd1 > n_paint_samples - 2) interpolator_data.mMd1 = n_paint_samples - 2;
               pre_sample_d = interpolator_data.mMd1;

// 7. INTERPOLACION BILINEAL

// 7.1 INTERPOLACION SOBRE LA PERPENDICULAR

               // Distancias
               Dpi = (float)fabs((float)(hi[lini] - h));
               Dpd = (float)fabs((float)(hi[lind] - h));

               // Pesos
               if (Dpi + Dpd > 0) pPi = Dpd / (Dpi + Dpd);   // ec 54
               else pPi = 1;
               pPd = 1 - pPi;             // ec 55

// 7.2 INTERPOLACION SOBRE LAS LINEAS DEL BARRIDO

               // Distancias
               if (interpolator_data.mMi1 < n_paint_samples)
               {
                  d = sqr_samples_distance_canvas_[interpolator_data.mMi1+1] - sqr_samples_distance_canvas_[interpolator_data.mMi1];
                  Dli = (float)fabs(Di - sqr_samples_distance_canvas_[interpolator_data.mMi1]) / (d + (float)DBL_EPSILON);  // ec (56) para la linea izquierda
               }
               else Dli = (float)fabs(Di - sqr_samples_distance_canvas_[interpolator_data.mMi1]);      // ec (56) para la linea izquierda

               if (interpolator_data.mMd1 < n_paint_samples)
               {
                  d = sqr_samples_distance_canvas_[interpolator_data.mMd1+1] - sqr_samples_distance_canvas_[interpolator_data.mMd1];
                  Dld = (float)fabs(Dd - sqr_samples_distance_canvas_[interpolator_data.mMd1]) / (d + (float)DBL_EPSILON);  // ec (56) para la linea derecha
               }
               else Dld = (float)abs(Dd - sqr_samples_distance_canvas_[interpolator_data.mMd1]);      // ec (56) para la linea izquierda

               interpolator_data.mMi1 += img->start_paint_sample;
               interpolator_data.mMd1 += img->start_paint_sample;
               if (interpolator_data.mMd1 > n_samples_ - 2) interpolator_data.mMd1 = n_samples_ - 2;
// 7.3 CALCULO DE LOS PESOS

               interpolator_data.mPi1 = pPi * (1 - Dli);  // ec 58
               interpolator_data.mPi2 = pPi * Dli;        // ec 59
               interpolator_data.mPd1 = pPd * (1 - Dld);  // ec 60
               interpolator_data.mPd2 = pPd * Dld;        // ec 61

               interpolator_data.pd1 = interpolator_data.mPi1;
               interpolator_data.pd2 = interpolator_data.mPi2;
               interpolator_data.pd3 = interpolator_data.mPd1;
               interpolator_data.pd4 = interpolator_data.mPd2;

               interpolator_data.id1 = GetSampleIndex(interpolator_data.mMi1, interpolator_data.b_lin);
               interpolator_data.id2 = GetSampleIndex(interpolator_data.mMi1+1, interpolator_data.b_lin);
               interpolator_data.id3 = GetSampleIndex(interpolator_data.mMd1, interpolator_data.b_lin+1);
               interpolator_data.id4 = GetSampleIndex(interpolator_data.mMd1+1, interpolator_data.b_lin+1);

               //if (data_format_rows_)
               //{
               //   //data_format_blocks_ = 2;
               //   interpolator_data.id1 = interpolator_data.b_lin + interpolator_data.mMi1 * n_ascan_;
               //   interpolator_data.id3 = interpolator_data.id1 + 1;
               //   interpolator_data.id2 = interpolator_data.id1 + n_ascan_;
               //   interpolator_data.id4 = interpolator_data.id2 + 1;
               //}
               //else
               //{
               //   interpolator_data.id1 = interpolator_data.b_lin * n_samples_ + interpolator_data.mMi1;
               //   interpolator_data.id2 = interpolator_data.id1 + 1;
               //   interpolator_data.id3 = (interpolator_data.b_lin + 1) * n_samples_ + interpolator_data.mMd1;
               //   interpolator_data.id4 = interpolator_data.id3 + 1;
               //}
               if ((unsigned int)interpolator_data.id1 >= n_data_image_) interpolator_data.id1 = n_data_image_ - 1;
               if ((unsigned int)interpolator_data.id2 >= n_data_image_) interpolator_data.id2 = n_data_image_ - 1;
               if ((unsigned int)interpolator_data.id3 >= n_data_image_) interpolator_data.id3 = n_data_image_ - 1;
               if ((unsigned int)interpolator_data.id4 >= n_data_image_) interpolator_data.id4 = n_data_image_ - 1;

// 7.4 VECINO MAS PROXIMO
               if (pPd > 0.5) interpolator_data.b_lin++;

               if (interpolator_data.pd1 + interpolator_data.pd2 > interpolator_data.pd3 + interpolator_data.pd4)
               {
                  if (interpolator_data.pd1 > interpolator_data.pd2) 
                  {
                     interpolator_data.idv = interpolator_data.id1;
                     interpolator_data.sample = interpolator_data.mMi1;
                     interpolator_data.line = interpolator_data.b_lin;
                  }
                  else 
                  {
                     interpolator_data.idv = interpolator_data.id2;
                     interpolator_data.sample = interpolator_data.mMi1+1;
                     interpolator_data.line = interpolator_data.b_lin;
                  }
               }
               else
               {
                  if (interpolator_data.pd3 > interpolator_data.pd4) 
                  {
                     interpolator_data.idv = interpolator_data.id3;
                     interpolator_data.sample = interpolator_data.mMd1;
                     interpolator_data.line = interpolator_data.b_lin;
                  }
                  else 
                  {
                     interpolator_data.idv = interpolator_data.id4;
                     interpolator_data.sample = interpolator_data.mMd1+1;
                     interpolator_data.line = interpolator_data.b_lin;
                  }
               }
               if ((unsigned int)interpolator_data.idv >= n_data_image_) interpolator_data.idv = n_data_image_ - 1;

               img->interpolator.push_back(interpolator_data);
            }
         }
      }
   }
	return EINTP_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CInterpolator::PrintData (char *file_name, vector<TDatosInterpoladorGenerico> &data)
{
char str[250], file[250];
FILE *f = NULL;
int data_int;

   if (file_name != NULL) sprintf (str, file_name);
   else sprintf (str, "INTERPOLATOR");

   sprintf (file, "%s_x.DAT",str);
   if ((f = fopen(file, "wb")) == NULL) return ELOG(charEINTP_PathFile, EINTP_PathFile);
   data_int = (int)data.size();
   fwrite(&data_int, sizeof(int), 1, f);
   for (int i=0; i<data.size(); i++) fwrite(&data[i].x, sizeof(int), 1, f);
   fclose(f);

   sprintf (file, "%s_y.DAT",str);
   if ((f = fopen(file, "wb")) == NULL) return ELOG(charEINTP_PathFile, EINTP_PathFile);
   data_int = (int)data.size();
   fwrite(&data_int, sizeof(int), 1, f);
   for (int i=0; i<data.size(); i++) fwrite(&data[i].y, sizeof(int), 1, f);
   fclose(f);

   sprintf (file, "%s_mMi1.DAT",str);
   if ((f = fopen(file, "wb")) == NULL) return ELOG(charEINTP_PathFile, EINTP_PathFile);
   data_int = (int)data.size();
   fwrite(&data_int, sizeof(int), 1, f);
   for (int i=0; i<data.size(); i++) fwrite(&data[i].mMi1, sizeof(int), 1, f);
   fclose(f);

   sprintf (file, "%s_mMd1.DAT",str);
   if ((f = fopen(file, "wb")) == NULL) return ELOG(charEINTP_PathFile, EINTP_PathFile);
   data_int = (int)data.size();
   fwrite(&data_int, sizeof(int), 1, f);
   for (int i=0; i<data.size(); i++) fwrite(&data[i].mMd1, sizeof(int), 1, f);
   fclose(f);

   sprintf (file, "%s_idv.DAT",str);
   if ((f = fopen(file, "wb")) == NULL) return ELOG(charEINTP_PathFile, EINTP_PathFile);
   data_int = (int)data.size();
   fwrite(&data_int, sizeof(int), 1, f);
   for (int i=0; i<data.size(); i++) fwrite(&data[i].idv, sizeof(int), 1, f);
   fclose(f);

   sprintf (file, "%s_id1.DAT",str);
   if ((f = fopen(file, "wb")) == NULL) return ELOG(charEINTP_PathFile, EINTP_PathFile);
   data_int = (int)data.size();
   fwrite(&data_int, sizeof(int), 1, f);
   for (int i=0; i<data.size(); i++) fwrite(&data[i].id1, sizeof(int), 1, f);
   fclose(f);

   sprintf (file, "%s_id2.DAT",str);
   if ((f = fopen(file, "wb")) == NULL) return ELOG(charEINTP_PathFile, EINTP_PathFile);
   data_int = (int)data.size();
   fwrite(&data_int, sizeof(int), 1, f);
   for (int i=0; i<data.size(); i++) fwrite(&data[i].id2, sizeof(int), 1, f);
   fclose(f);

   sprintf (file, "%s_id3.DAT",str);
   if ((f = fopen(file, "wb")) == NULL) return ELOG(charEINTP_PathFile, EINTP_PathFile);
   data_int = (int)data.size();
   fwrite(&data_int, sizeof(int), 1, f);
   for (int i=0; i<data.size(); i++) fwrite(&data[i].id3, sizeof(int), 1, f);
   fclose(f);

   sprintf (file, "%s_id4.DAT",str);
   if ((f = fopen(file, "wb")) == NULL) return ELOG(charEINTP_PathFile, EINTP_PathFile);
   data_int = (int)data.size();
   fwrite(&data_int, sizeof(int), 1, f);
   for (int i=0; i<data.size(); i++) fwrite(&data[i].id4, sizeof(int), 1, f);
   fclose(f);

   sprintf (file, "%s_pd1.DAT",str);
   if ((f = fopen(file, "wb")) == NULL) return ELOG(charEINTP_PathFile, EINTP_PathFile);
   data_int = (int)data.size();
   fwrite(&data_int, sizeof(int), 1, f);
   for (int i=0; i<data.size(); i++) fwrite(&data[i].pd1, sizeof(float), 1, f);
   fclose(f);

   sprintf (file, "%s_pd2.DAT",str);
   if ((f = fopen(file, "wb")) == NULL) return ELOG(charEINTP_PathFile, EINTP_PathFile);
   data_int = (int)data.size();
   fwrite(&data_int, sizeof(int), 1, f);
   for (int i=0; i<data.size(); i++) fwrite(&data[i].pd2, sizeof(float), 1, f);
   fclose(f);

   sprintf (file, "%s_pd3.DAT",str);
   if ((f = fopen(file, "wb")) == NULL) return ELOG(charEINTP_PathFile, EINTP_PathFile);
   data_int = (int)data.size();
   fwrite(&data_int, sizeof(int), 1, f);
   for (int i=0; i<data.size(); i++) fwrite(&data[i].pd3, sizeof(float), 1, f);
   fclose(f);

   sprintf (file, "%s_pd4.DAT",str);
   if ((f = fopen(file, "wb")) == NULL) return ELOG(charEINTP_PathFile, EINTP_PathFile);
   data_int = (int)data.size();
   fwrite(&data_int, sizeof(int), 1, f);
   for (int i=0; i<data.size(); i++) fwrite(&data[i].pd4, sizeof(float), 1, f);
   fclose(f);

   sprintf (file, "%s_b_lin.DAT",str);
   if ((f = fopen(file, "wb")) == NULL) return ELOG(charEINTP_PathFile, EINTP_PathFile);
   data_int = (int)data.size();
   fwrite(&data_int, sizeof(int), 1, f);
   for (int i=0; i<data.size(); i++) fwrite(&data[i].b_lin, sizeof(int), 1, f);
   fclose(f);

   sprintf (file, "%s_mPi1.DAT",str);
   if ((f = fopen(file, "wb")) == NULL) return ELOG(charEINTP_PathFile, EINTP_PathFile);
   data_int = (int)data.size();
   fwrite(&data_int, sizeof(int), 1, f);
   for (int i=0; i<data.size(); i++) fwrite(&data[i].mPi1, sizeof(float), 1, f);
   fclose(f);

   sprintf (file, "%s_mPi2.DAT",str);
   if ((f = fopen(file, "wb")) == NULL) return ELOG(charEINTP_PathFile, EINTP_PathFile);
   data_int = (int)data.size();
   fwrite(&data_int, sizeof(int), 1, f);
   for (int i=0; i<data.size(); i++) fwrite(&data[i].mPi2, sizeof(float), 1, f);
   fclose(f);

   sprintf (file, "%s_mPd1.DAT",str);
   if ((f = fopen(file, "wb")) == NULL) return ELOG(charEINTP_PathFile, EINTP_PathFile);
   data_int = (int)data.size();
   fwrite(&data_int, sizeof(int), 1, f);
   for (int i=0; i<data.size(); i++) fwrite(&data[i].mPd1, sizeof(float), 1, f);
   fclose(f);

   sprintf (file, "%s_mPd2.DAT",str);
   if ((f = fopen(file, "wb")) == NULL) return ELOG(charEINTP_PathFile, EINTP_PathFile);
   data_int = (int)data.size();
   fwrite(&data_int, sizeof(int), 1, f);
   for (int i=0; i<data.size(); i++) fwrite(&data[i].mPd2, sizeof(float), 1, f);
   fclose(f);
   return EINTP_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CInterpolator::PrintMatrixPoint (char *file_name, vector<vector<T_Point> > &data)
{
char str[250], file[250];
FILE *fx = NULL, *fy = NULL;
int i, j, n_data_x, n_data_y;

   if (file_name != NULL) sprintf (str, file_name);
   else sprintf (str, "MATRIX");

   try
   {
      n_data_x = (int)data.size();
      if (n_data_x > 0)
      {
         n_data_y = (int)data[0].size();

         sprintf (file, "%s_x.DAT",str);
         if ((fx = fopen(file, "wb")) == NULL) return ELOG(charEINTP_PathFile, EINTP_PathFile);

         sprintf (file, "%s_y.DAT",str);
         if ((fy = fopen(file, "wb")) == NULL) return ELOG(charEINTP_PathFile, EINTP_PathFile);

         fwrite(&n_data_x, sizeof(int), 1, fx);
         fwrite(&n_data_x, sizeof(int), 1, fy);
         fwrite(&n_data_y, sizeof(int), 1, fx);
         fwrite(&n_data_y, sizeof(int), 1, fy);
         for (i=0; i<n_data_x; i++)
         {
            if (data[i].size() != n_data_y)
               return ELOG(charEINTP_DataInconsistency, EINTP_DataInconsistency);
            for (j=0; j<n_data_y; j++)
            {
               fwrite(&data[i][j].x, sizeof(int), 1, fx);
               fwrite(&data[i][j].y, sizeof(int), 1, fy);
            }
         }
      }
   }
   __finally
   {
      if (fx != NULL) fclose(fx);
      if (fy != NULL) fclose(fy);
   }
   return EINTP_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
void CInterpolator::SetPaletteCoefficients(float a, float b)
{
   a_ = a;
   b_ = b;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
void CInterpolator::SetPaletteSignalAmplitude(float range_min, float range_max)
{
float range_palette = range_max - range_min;

   if (range_palette == 0) a_ = 0;
   else a_ = (float)255. / (range_max - range_min);
   b_ = -1 * a_ * range_min;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CInterpolator::Paint_int16 (unsigned char *image, unsigned long size_image, short int *data, unsigned long n_data)
{
unsigned char *pixels_bitmap = NULL;
int result, color, x_canvas = 0, y_canvas = 0;
unsigned long i, interpolator_size, idx_image;//, datos_generico_size;
TDatosInterpoladorGenerico interpolator;

   if (data == NULL) return ELOG(charEINTP_PtrAccess_NULL, EINTP_PtrAccess_NULL);
   memset(image, 0, size_image);

//______________________________________________________________________________
// -------> Pinta todo la imagen adquirida
   if (!zoomed_)//No hay zoom
   {
      if (n_data < n_data_image_)
         return ELOG(charEINTP_DataInconsistency, EINTP_DataInconsistency);

      if (interpolate_) //Interpolador bilineal
      {
         interpolator_size = (unsigned long)image_.interpolator.size();
         for (i=0; i<interpolator_size; i++)
         {
            interpolator = image_.interpolator[i];
            if (  (unsigned long)interpolator.id1 >= n_data ||
                  (unsigned long)interpolator.id2 >= n_data ||
                  (unsigned long)interpolator.id3 >= n_data ||
                  (unsigned long)interpolator.id4 >= n_data)
               return ELOG(charEINTP_DataInconsistency, EINTP_DataInconsistency);

            if (signed_data_)
               color = 	Round8u(a_ * (interpolator.pd1 * data[interpolator.id1] * sw_gain_ +
                        interpolator.pd2 * data[interpolator.id2] * sw_gain_ +
                        interpolator.pd3 * data[interpolator.id3] * sw_gain_ +
                        interpolator.pd4 * data[interpolator.id4] * sw_gain_) + b_);
            else
               color = 	Round8u(a_ * (interpolator.pd1 * (unsigned short)data[interpolator.id1] * sw_gain_ +
                        interpolator.pd2 * (unsigned short)data[interpolator.id2] * sw_gain_ +
                        interpolator.pd3 * (unsigned short)data[interpolator.id3] * sw_gain_ +
                        interpolator.pd4 * (unsigned short)data[interpolator.id4] * sw_gain_) + b_);

            //Calculo el valor en 8 bits para el punto, no depende de la paleta
            if (color > 255) color = 255;
            else if (color < 0) color = 0;

            if ((idx_image = interpolator.x + interpolator.y * x_size_canvas_) < size_image)
               image[idx_image] = (unsigned char)color;
         }
      }
      else //Interpolador vecino
      {
         interpolator_size = (unsigned long)image_.interpolator.size();
         for(i=0; i<interpolator_size; i++)
         {
            interpolator = image_.interpolator[i];
            if (  (unsigned long)interpolator.idv >= n_data ||
                  data == NULL)
               return ELOG(charEINTP_DataInconsistency, EINTP_DataInconsistency);

            if (signed_data_)
               color = Round8u(a_ * data[interpolator.idv] * sw_gain_ + b_);
            else
               color = Round8u(a_ * (unsigned short)data[interpolator.idv] * sw_gain_ + b_);

            //Calculo el valor en 8 bits para el punto, no depende de la paleta
            if (color > 255) color = 255;
            else if (color < 0) color = 0;

            if ((idx_image = interpolator.x + interpolator.y * x_size_canvas_) < size_image)
               image[idx_image] = (unsigned char)color;
         }
      }
   }
//______________________________________________________________________________
// -------> Pinta el área definida por el zoom
   else //El zoom está activado
   {
      if (interpolate_) //Interpolador bilineal
      {
         interpolator_size = (unsigned long)image_zoomed_.interpolator.size();
         for (i=0; i<interpolator_size; i++)
         {
            interpolator = image_zoomed_.interpolator[i];

            if (  (unsigned long)interpolator.id1 >= n_data ||
                  (unsigned long)interpolator.id2 >= n_data ||
                  (unsigned long)interpolator.id3 >= n_data ||
                  (unsigned long)interpolator.id4 >= n_data ||
                  data == NULL)
               return ELOG(charEINTP_DataInconsistency, EINTP_DataInconsistency);

            if (signed_data_)
               color = 	Round8u(a_ * (   interpolator.pd1 * data[interpolator.id1] * sw_gain_ +
                                 interpolator.pd2 * data[interpolator.id2] * sw_gain_ +
                                 interpolator.pd3 * data[interpolator.id3] * sw_gain_ +
                                 interpolator.pd4 * data[interpolator.id4] * sw_gain_) + b_);
            else
               color = 	Round8u(a_ * (   interpolator.pd1 * (unsigned short)data[interpolator.id1] * sw_gain_ +
                                 interpolator.pd2 * (unsigned short)data[interpolator.id2] * sw_gain_ +
                                 interpolator.pd3 * (unsigned short)data[interpolator.id3] * sw_gain_ +
                                 interpolator.pd4 * (unsigned short)data[interpolator.id4] * sw_gain_) + b_);

            //Calculo el valor en 8 bits para el punto, no depende de la paleta
            if (color > 255) color = 255;
            else if (color < 0) color = 0;

            if ((idx_image = interpolator.x + interpolator.y * x_size_canvas_) < size_image)
               image[idx_image] = (unsigned char)color;
         }
      }
      else //Interpolador vecino
      {
         interpolator_size = (unsigned long)image_zoomed_.interpolator.size();
         for (i=0; i<interpolator_size; i++)
         {
            interpolator = image_zoomed_.interpolator[i];
            if (  (unsigned long)interpolator.idv >= n_data ||
                  data == NULL)
               return ELOG(charEINTP_DataInconsistency, EINTP_DataInconsistency);

            if (signed_data_)
               color = Round8u(a_ * data[interpolator.idv] * sw_gain_ + b_);
            else
               color = Round8u(a_ * (unsigned short)data[interpolator.idv]* sw_gain_ + b_);

            //Calculo el valor en 8 bits para el punto, no depende de la paleta
            if (color > 255) color = 255;
            else if (color < 0) color = 0;

            if ((idx_image = interpolator.x + interpolator.y * x_size_canvas_) < size_image)
               image[idx_image] = (unsigned char)color;
         }
      }
   }

   if (image_filter_median_mean_)
   {
      //if ((result = A_ImageFilteringMedianMean(image, x_size_canvas_, y_size_canvas_, x_pixel_min_, x_pixel_max_, y_pixel_min_, y_pixel_max_, image_filter_median_kernel_x_, image_filter_median_kernel_y_, image_filter_mean_kernel_x_, image_filter_mean_kernel_y_)) < 0)
      if ((result = ImageFilteringMedianMean(image)) < 0)
         return RLOG(result);
   }
   else if (image_filter_mean_)
   {
      //if ((result = A_ImageFilteringMean(image, x_size_canvas_, y_size_canvas_, x_pixel_min_, x_pixel_max_, y_pixel_min_, y_pixel_max_, image_filter_mean_kernel_x_, image_filter_mean_kernel_y_)) < 0)
      if ((result = ImageFilteringMean(image)) < 0)
         return RLOG(result);
   }
   else if (image_filter_median_)
   {
      //if ((result = A_ImageFilteringMedian(image, x_size_canvas_, y_size_canvas_, x_pixel_min_, x_pixel_max_, y_pixel_min_, y_pixel_max_, image_filter_median_kernel_x_, image_filter_median_kernel_y_)) < 0)
      if ((result = ImageFilteringMedian(image)) < 0)
         return RLOG(result);
   }

//   for (f=0; f<n_y_points && f<bitmapReal->Height; f++)
//   {
//      pixels_bitmap = (unsigned char*)bitmapReal->ScanLine[f];
//      memcpy ( pixels_bitmap,
//               image_ + f * n_x_points,
//               n_x_points * sizeof(unsigned char));
//   }
   return EINTP_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CInterpolator::Paint_int8 (unsigned char *image, unsigned long size_image, __int8 *data, unsigned long n_data)
{
unsigned char *pixels_bitmap = NULL;
int color;
unsigned long i, interpolator_size, idx_image;//, datos_generico_size;
TDatosInterpoladorGenerico interpolator;

   if (data == NULL) return ELOG(charEINTP_PtrAccess_NULL, EINTP_PtrAccess_NULL);

   memset(image, 0, size_image);

//______________________________________________________________________________
// -------> Pinta todo la imagen adquirida
   if (!zoomed_)//No hay zoom
   {
      if (n_data < n_data_image_)
         return ELOG(charEINTP_DataInconsistency, EINTP_DataInconsistency);

      if (interpolate_) //Interpolador bilineal
      {
         interpolator_size = (unsigned long)image_.interpolator.size();
         for (i=0; i<interpolator_size; i++)
         {
            interpolator = image_.interpolator[i];
            if (  (unsigned long)interpolator.id1 >= n_data ||
                  (unsigned long)interpolator.id2 >= n_data ||
                  (unsigned long)interpolator.id3 >= n_data ||
                  (unsigned long)interpolator.id4 >= n_data)
               return ELOG(charEINTP_DataInconsistency, EINTP_DataInconsistency);

            if (signed_data_)
               color = 	Round8u(a_ * (interpolator.pd1 * data[interpolator.id1] * sw_gain_ +
                        interpolator.pd2 * data[interpolator.id2] * sw_gain_ +
                        interpolator.pd3 * data[interpolator.id3] * sw_gain_ +
                        interpolator.pd4 * data[interpolator.id4] * sw_gain_) + b_);
            else
               color = 	Round8u(a_ * (interpolator.pd1 * (unsigned short)data[interpolator.id1] * sw_gain_ +
                        interpolator.pd2 * (unsigned short)data[interpolator.id2] * sw_gain_ +
                        interpolator.pd3 * (unsigned short)data[interpolator.id3] * sw_gain_ +
                        interpolator.pd4 * (unsigned short)data[interpolator.id4] * sw_gain_) + b_);

            //Calculo el valor en 8 bits para el punto, no depende de la paleta
            if (color > 255) color = 255;
            else if (color < 0) color = 0;

            if ((idx_image = interpolator.x + interpolator.y * x_size_canvas_) < size_image)
               image[idx_image] = (unsigned char)color;
         }
      }
      else //Interpolador vecino
      {
         interpolator_size = (unsigned long)image_.interpolator.size();
         for(i=0; i<interpolator_size; i++)
         {
            interpolator = image_.interpolator[i];
            if (  (unsigned long)interpolator.idv >= n_data ||
                  data == NULL)
               return ELOG(charEINTP_DataInconsistency, EINTP_DataInconsistency);

            if (signed_data_)
               color = Round8u(a_ * data[interpolator.idv] * sw_gain_ + b_);
            else
               color = Round8u(a_ * (unsigned short)data[interpolator.idv] * sw_gain_ + b_);

            //Calculo el valor en 8 bits para el punto, no depende de la paleta
            if (color > 255) color = 255;
            else if (color < 0) color = 0;

            if ((idx_image = interpolator.x + interpolator.y * x_size_canvas_) < size_image)
               image[idx_image] = (unsigned char)color;
         }
      }
   }
//______________________________________________________________________________
// -------> Pinta el área definida por el zoom
   else //El zoom está activado
   {
      if (interpolate_) //Interpolador bilineal
      {
         interpolator_size = (unsigned long)image_zoomed_.interpolator.size();
         for (i=0; i<interpolator_size; i++)
         {
            interpolator = image_zoomed_.interpolator[i];
            if (  (unsigned long)interpolator.id1 >= n_data ||
                  (unsigned long)interpolator.id2 >= n_data ||
                  (unsigned long)interpolator.id3 >= n_data ||
                  (unsigned long)interpolator.id4 >= n_data ||
                  data == NULL)
               return ELOG(charEINTP_DataInconsistency, EINTP_DataInconsistency);

            if (signed_data_)
               color = 	Round8u(a_ * (   interpolator.pd1 * data[interpolator.id1] * sw_gain_ +
                                 interpolator.pd2 * data[interpolator.id2] * sw_gain_ +
                                 interpolator.pd3 * data[interpolator.id3] * sw_gain_ +
                                 interpolator.pd4 * data[interpolator.id4] * sw_gain_) + b_);
            else
               color = 	Round8u(a_ * (   interpolator.pd1 * (unsigned short)data[interpolator.id1] * sw_gain_ +
                                 interpolator.pd2 * (unsigned short)data[interpolator.id2] * sw_gain_ +
                                 interpolator.pd3 * (unsigned short)data[interpolator.id3] * sw_gain_ +
                                 interpolator.pd4 * (unsigned short)data[interpolator.id4] * sw_gain_) + b_);

            //Calculo el valor en 8 bits para el punto, no depende de la paleta
            if (color > 255) color = 255;
            else if (color < 0) color = 0;

            if ((idx_image = interpolator.x + interpolator.y * x_size_canvas_) < size_image)
               image[idx_image] = (unsigned char)color;
         }
      }
      else //Interpolador vecino
      {
         interpolator_size = (unsigned long)image_zoomed_.interpolator.size();
         for (i=0; i<interpolator_size; i++)
         {
            interpolator = image_zoomed_.interpolator[i];
            if (  (unsigned long)interpolator.idv >= n_data ||
                  data == NULL)
               return ELOG(charEINTP_DataInconsistency, EINTP_DataInconsistency);

            if (signed_data_)
               color = Round8u(a_ * data[interpolator.idv] * sw_gain_ + b_);
            else
               color = Round8u(a_ * (unsigned short)data[interpolator.idv]* sw_gain_ + b_);

            //Calculo el valor en 8 bits para el punto, no depende de la paleta
            if (color > 255) color = 255;
            else if (color < 0) color = 0;

            if ((idx_image = interpolator.x + interpolator.y * x_size_canvas_) < size_image)
               image[idx_image] = (unsigned char)color;
         }
      }
   }
//   for (f=0; f<n_y_points && f<bitmapReal->Height; f++)
//   {
//      pixels_bitmap = (unsigned char*)bitmapReal->ScanLine[f];
//      memcpy ( pixels_bitmap,
//               image_ + f * n_x_points,
//               n_x_points * sizeof(unsigned char));
//   }
   return EINTP_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CInterpolator::ImageRender_int16 (short int *data, unsigned long n_data)
{
int result;

   if (data == NULL) return ELOG(charEINTP_PtrAccess_NULL, EINTP_PtrAccess_NULL);
   if ((result = Paint_int16(&bitmap_[0], (unsigned long)bitmap_.size(), data, n_data)) < 0) return RLOG(result);
   return EINTP_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CInterpolator::ImageRender_int8 (__int8 *data, unsigned long n_data)
{
int result;

   if (data == NULL) return ELOG(charEINTP_PtrAccess_NULL, EINTP_PtrAccess_NULL);
   if ((result = Paint_int8(&bitmap_[0], (unsigned long)bitmap_.size(), data, n_data)) < 0) return RLOG(result);
   return EINTP_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CInterpolator::GetLine (short int *image, int size_image, short int *line, int size_line, int id_line)
{
int i, id_sample, n_samples;

   if (line == NULL) return ELOG(charEINTP_PtrAccess_NULL, EINTP_PtrAccess_NULL);
   if (size_image <= 0 || size_line <= 0) return ELOG(charEINTP_Parameter, EINTP_Parameter);

   n_samples = size_line < n_samples_ ? size_line : n_samples_;
   for (i=0; i<n_samples; i++)
   {
      id_sample = GetSampleIndex (i, id_line);
      if (id_sample >=0 && id_sample < size_image)
      {
          line[i] = image[id_sample];
      }
      else line[i] = 0;
   }
   return EINTP_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CInterpolator::PaintLine (unsigned char *line, unsigned long size_line, int id_line)
{
int idx_image = id_line * x_size_canvas_;

   if ((unsigned long)x_size_canvas_ <= size_line && idx_image + x_size_canvas_ < bitmap_.size())
      memcpy (line, &bitmap_[idx_image], x_size_canvas_);
   return EINTP_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CInterpolator::GetPixelToPosition_X (int pixel_x, int pixel_y)
{
int result = -1;
T_Interpolator *img = NULL;

   if (pixel_x < 0) pixel_x = 0;
   if (pixel_y < 0) pixel_y = 0;

   if (!zoomed_) img = &image_;
   else img = &image_zoomed_;

   if (img != NULL)
   {
      if ((int)img->pixel_to_position.size() == 0) return result;

      if ((int)img->pixel_to_position.size() <= pixel_x) pixel_x = (int)img->pixel_to_position.size() - 1;
      if ((int)img->pixel_to_position[pixel_x].size() <= pixel_y) pixel_y = (int)img->pixel_to_position[pixel_x].size() - 1;
      result = img->pixel_to_position[pixel_x][pixel_y].x;
   }
   return result;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CInterpolator::GetPixelToPosition_Y (int pixel_x, int pixel_y)
{
int result = -1;
T_Interpolator *img = NULL;

   if (pixel_x < 0) pixel_x = 0;
   if (pixel_y < 0) pixel_y = 0;

   if (!zoomed_) img = &image_;
   else img = &image_zoomed_;

   if (img != NULL)
   {
      if ((int)img->pixel_to_position.size() == 0) return result;
      if ((int)img->pixel_to_position.size() <= pixel_x) pixel_x = (int)img->pixel_to_position.size() - 1;
      if ((int)img->pixel_to_position[pixel_x].size() <= pixel_y) pixel_y = (int)img->pixel_to_position[pixel_x].size() - 1;
      result = img->pixel_to_position[pixel_x][pixel_y].y;
   }
   return result;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CInterpolator::GetPixelToPosition (int pixel_x, int pixel_y, int *position_x, int *position_y)
{
int result = -1;
T_Interpolator *img = NULL;

   if (pixel_x < 0) pixel_x = 0;
   if (pixel_y < 0) pixel_y = 0;

   if (!zoomed_) img = &image_;
   else img = &image_zoomed_;

   if (img != NULL)
   {
      if ((int)img->pixel_to_position.size() == 0) return result;
      if ((int)img->pixel_to_position.size() <= pixel_x) pixel_x = (int)img->pixel_to_position.size() - 1;
      if ((int)img->pixel_to_position[pixel_x].size() <= pixel_y) pixel_y = (int)img->pixel_to_position[pixel_x].size() - 1;
      if (position_x != NULL) *position_x = img->pixel_to_position[pixel_x][pixel_y].x;
      if (position_y != NULL) *position_y = img->pixel_to_position[pixel_x][pixel_y].y;
   }
   return EINTP_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CInterpolator::GetPixelToDataIndex(int pixel_x, int pixel_y, int *position_x, int* position_y, int* sample_index)
{
   int data_x, data_y, result;

   if ((result = GetPixelToPosition(pixel_x, pixel_y, &data_x, &data_y)) < 0)
      return RLOG(result);

   if (data_x < 0 || data_y < 0)
      return ELOG(charEINTP_DataInconsistency, EINTP_DataInconsistency);

   if (zoomed_)
   {
      data_x += orthogonal_data_format_orientation_ ? image_zoomed_.start_paint_sample : image_zoomed_.start_paint_line;
      data_y += orthogonal_data_format_orientation_ ? image_zoomed_.start_paint_line : image_zoomed_.start_paint_sample;
   }

   switch (type_)
   {
   case INTERPOLATOR_ANGULAR:
      if (orthogonal_data_format_orientation_)
      {
         if (data_x < samples_distance_.size() && data_y < entry_point_angle_sin_.size())
         {
            if (sample_index != NULL) *sample_index = GetSampleIndex(data_x, data_y);
            result = EINTP_NONE;
         }
      }
      else
      {
         if (data_y < samples_distance_.size() && data_x < entry_point_angle_sin_.size())
         {
            if (sample_index != NULL) *sample_index = GetSampleIndex(data_y, data_x);
            result = EINTP_NONE;
         }
      }
      break;

   case INTERPOLATOR_ANGULAR_SQUARE:
      if (orthogonal_data_format_orientation_)
      {
         if (data_x < samples_distance_.size() && data_y < entry_point_axis_line_.size())
         {
            if (sample_index != NULL) *sample_index = GetSampleIndex(data_x, data_y);
            result = EINTP_NONE;
         }
      }
      else
      {
         if (data_y < samples_distance_.size() && data_x < entry_point_axis_line_.size())
         {
            if (sample_index != NULL) *sample_index = GetSampleIndex(data_y, data_x);
            result = EINTP_NONE;
         }
      }
      break;

   case INTERPOLATOR_SQUARE:
      if (orthogonal_data_format_orientation_)
      {
         if (data_x < samples_distance_.size() && data_y < entry_point_axis_line_.size())
         {
            if (sample_index != NULL) *sample_index = GetSampleIndex(data_x, data_y);
            result = EINTP_NONE;
         }
      }
      else
      {
         if (data_y < samples_distance_.size() && data_x < entry_point_axis_line_.size())
         {
            if (sample_index != NULL) *sample_index = GetSampleIndex(data_y, data_x);
            result = EINTP_NONE;
         }
      }
      break;
   }
   if (position_x != NULL) *position_x = data_x;
   if (position_y != NULL) *position_y = data_y;

   return EINTP_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CInterpolator::GetPositionToDataIndex(int position_x, int position_y)
{
   int result = EINTP_NONE;

   if (position_x < 0 || position_y < 0) return ELOG(charEINTP_DataInconsistency, EINTP_DataInconsistency);

   //if (zoomed_)
   //{
   //   position_x += orthogonal_data_format_orientation_ ? image_zoomed_.start_paint_sample : image_zoomed_.start_paint_line;
   //   position_y += orthogonal_data_format_orientation_ ? image_zoomed_.start_paint_line : image_zoomed_.start_paint_sample;
   //}

   switch (type_)
   {
   case INTERPOLATOR_ANGULAR:
      if (orthogonal_data_format_orientation_)
      {
         if (position_x < samples_distance_.size() && position_y < entry_point_angle_sin_.size())
            result = GetSampleIndex(position_x, position_y);
      }
      else
      {
         if (position_y < samples_distance_.size() && position_x < entry_point_angle_sin_.size())
            result = GetSampleIndex(position_y, position_x);
      }
      break;

   case INTERPOLATOR_ANGULAR_SQUARE:
      if (orthogonal_data_format_orientation_)
      {
         if (position_x < samples_distance_.size() && position_y < entry_point_axis_line_.size())
            result = GetSampleIndex(position_x, position_y);
      }
      else
      {
         if (position_y < samples_distance_.size() && position_x < entry_point_axis_line_.size())
            result = GetSampleIndex(position_y, position_x);
      }
      break;

   case INTERPOLATOR_SQUARE:
      if (orthogonal_data_format_orientation_)
      {
         if (position_x < samples_distance_.size() && position_y < entry_point_axis_line_.size())
            result = GetSampleIndex(position_x, position_y);
      }
      else
      {
         if (position_y < samples_distance_.size() && position_x < entry_point_axis_line_.size())
            result = GetSampleIndex(position_y, position_x);
      }
      break;
   }
   return result;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CInterpolator::GetSizeLinePositionToPixel_XY (int position_x)
{
int result = 0;

   if (position_x < 0) return result;
   if (!zoomed_)
      result = orthogonal_data_format_orientation_ ? image_.n_paint_lines : image_.n_paint_samples;
   else
      result = orthogonal_data_format_orientation_ ? image_zoomed_.n_paint_lines : image_zoomed_.n_paint_samples;
   return result;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CInterpolator::GetLinePositionToPixel_XY (int *x, int *y, int size_mem, int position_x)
{                  
int i, max_position_x, result = -1;
T_Interpolator *img = NULL;

   if (position_x < 0) return 0;

   if (!zoomed_) img = &image_;
   else img = &image_zoomed_;

   if (img != NULL)
   {
      if ((int)img->position_to_pixel_xy.size() == 0) return ELOG(charEINTP_DataInconsistency, EINTP_DataInconsistency);
      max_position_x = orthogonal_data_format_orientation_ ? img->n_paint_samples : img->n_paint_lines;

      if (position_x >= max_position_x) position_x = max_position_x - 1;
      for (i=0; i<img->position_to_pixel_xy[position_x].size() && i<size_mem; i++)
      {
         x[i] = img->position_to_pixel_xy[position_x][i].x;
         y[i] = img->position_to_pixel_xy[position_x][i].y;
      }
      result = i;
   }
   return result;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CInterpolator::GetSizeLinePositionToPixel_YX (int position_y)
{
int result = 0;

   if (position_y < 0) return result;
   if (!enabled_) return 0;
   if (!zoomed_)
      result = orthogonal_data_format_orientation_ ? image_.n_paint_samples : image_.n_paint_lines;
   else
      result = orthogonal_data_format_orientation_ ? image_zoomed_.n_paint_samples : image_zoomed_.n_paint_lines;
   return result;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CInterpolator::GetLinePositionToPixel_YX (int *x, int *y, int size_mem, int position_y)
{
int i, max_position_y, result = -1;
T_Interpolator *img = NULL;

   if (position_y < 0) return 0;

   if (!zoomed_) img = &image_;
   else img = &image_zoomed_;

   if (img != NULL)
   {
      if ((int)img->position_to_pixel_yx.size() == 0) return ELOG(charEINTP_DataInconsistency, EINTP_DataInconsistency);
      max_position_y = orthogonal_data_format_orientation_ ? img->n_paint_lines : img->n_paint_samples;

      if (position_y >= max_position_y) position_y = max_position_y - 1;
      for (i=0; i<img->position_to_pixel_yx[position_y].size() && i< size_mem; i++)
      {
         x[i] = img->position_to_pixel_yx[position_y][i].x;
         y[i] = img->position_to_pixel_yx[position_y][i].y;
      }
      result = i;
   }
   return result;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CInterpolator::GetPositionToPixel (int position_x, int position_y, int *pixel_x, int *pixel_y, bool position_zoom)
{
int result = -1;
T_Interpolator *img = NULL;

   if (pixel_x != NULL) *pixel_x = 0;
   if (pixel_y != NULL) *pixel_y = 0;
   if (!interpolator_updated_) return EINTP_NONE;

   if (position_x < 0) position_x = 0;
   if (position_y < 0) position_y = 0;

   if (zoomed_)
   {
      if (position_zoom)
      {
         position_x += orthogonal_data_format_orientation_ ? image_zoomed_.start_paint_sample : image_zoomed_.start_paint_line;
         position_y += orthogonal_data_format_orientation_ ? image_zoomed_.start_paint_line : image_zoomed_.start_paint_sample;
      }
      img = &image_zoomed_;
   }
   else img = &image_;

   if (img != NULL)
   {
      if ((int)img->position_to_pixel_xy.size() == 0) return result;
      if (position_x < 0) position_x = 0;
      if (position_y < 0) position_y = 0;
      if (position_x < img->position_to_pixel_xy.size() && position_y < img->position_to_pixel_xy[position_x].size())
      {
         if (pixel_x != NULL) *pixel_x = img->position_to_pixel_xy[position_x][position_y].x;
         if (pixel_y != NULL) *pixel_y = img->position_to_pixel_xy[position_x][position_y].y;
      }
   }
   return EINTP_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CInterpolator::GetPositionYToPixel(unsigned short *position_y, int* pixel_x, int* pixel_y, int n_data, bool position_zoom)
{
   int i, y, result = -1;
   T_Interpolator* img = NULL;

   if (pixel_x != NULL) *pixel_x = 0;
   if (pixel_y != NULL) *pixel_y = 0;
   if (!interpolator_updated_) return EINTP_NONE;

   for (i = 0; i < n_data; i++)
   {
      y = *(position_y + i);
      if (y < 0) y = 0;
      if (zoomed_)
      {
         if (position_zoom)
         {
            i += orthogonal_data_format_orientation_ ? image_zoomed_.start_paint_sample : image_zoomed_.start_paint_line;
            y += orthogonal_data_format_orientation_ ? image_zoomed_.start_paint_line : image_zoomed_.start_paint_sample;
         }
         img = &image_zoomed_;
      }
      else img = &image_;

      if (img != NULL)
      {
         if ((int)img->position_to_pixel_xy.size() == 0) return result;
         if (y < 0) y = 0;
         if (i < img->position_to_pixel_xy.size() && y < img->position_to_pixel_xy[i].size())
         {
            if (pixel_x != NULL) *pixel_x = img->position_to_pixel_xy[i][y].x;
            if (pixel_y != NULL) *pixel_y = img->position_to_pixel_xy[i][y].y;
         }
      }
   }
   return EINTP_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CInterpolator::GetAxisLimits (float *x_axis_min, float *x_axis_max, float *y_axis_min, float *y_axis_max)
{
T_Interpolator *img = NULL;

   if (!zoomed_) img = &image_;
   else img = &image_zoomed_;

   if (img != NULL)
   {
      if (orthogonal_data_format_orientation_)
      {
         if (y_axis_min != NULL) 
         {
            if (vertical_mirror_) *y_axis_min = img->max_axis_line;
            else *y_axis_min = img->min_axis_line;
         }
         if (y_axis_max != NULL) 
         {
            if (vertical_mirror_) *y_axis_max = img->min_axis_line;
            else *y_axis_max = img->max_axis_line;
         }
         if (x_axis_min != NULL) 
         {
            if (horizontal_mirror_) *x_axis_min = img->max_axis_data;
            else *x_axis_min = img->min_axis_data;
         }
         if (x_axis_max != NULL) 
         {
            if (horizontal_mirror_) *x_axis_max = img->min_axis_data;
            else *x_axis_max = img->max_axis_data;
         }
      }
      else
      {
         if (x_axis_min != NULL) 
         {
            if (horizontal_mirror_) *x_axis_min = img->max_axis_line;
            else *x_axis_min = img->min_axis_line;
         }
         if (x_axis_max != NULL) 
         {
            if (horizontal_mirror_) *x_axis_max = img->min_axis_line;
            else *x_axis_max = img->max_axis_line;
         }
         if (y_axis_min != NULL) 
         {
            if (vertical_mirror_) *y_axis_min = img->max_axis_data;
            else *y_axis_min = img->min_axis_data;
         }
         if (y_axis_max != NULL) 
         {
            if (vertical_mirror_) *y_axis_max = img->min_axis_data;
            else *y_axis_max = img->max_axis_data;
         }
      }
   }
   return EINTP_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CInterpolator::GetPositionToValue (int position_x, int position_y, float *value_x, float *value_y, float *value_path, int *sample_index)
{
int result = -1;

   if (position_x < 0 || position_y < 0) 
      return result;

   if (zoomed_) 
   {
      //position_x += image_zoomed_.start_paint_line;
      //position_y += image_zoomed_.start_paint_sample;
      position_x += orthogonal_data_format_orientation_ ? image_zoomed_.start_paint_sample : image_zoomed_.start_paint_line;
      position_y += orthogonal_data_format_orientation_ ? image_zoomed_.start_paint_line : image_zoomed_.start_paint_sample;
   }

   //if (orthogonal_data_format_orientation_)
   //{
   //   if (position_x < samples_distance_.size() && position_y < entry_point_angle_sin_.size())
   //   {
   //      if (value_path != NULL) *value_path = samples_distance_[position_x];
   //      if (value_y != NULL) *value_y = samples_distance_[position_x] * entry_point_angle_cos_[position_y];
   //      if (value_x != NULL) *value_x = entry_point_axis_line_[position_y] + samples_distance_[position_x] * entry_point_angle_sin_[position_y];
   //      if (sample_index != NULL) *sample_index = GetSampleIndex(position_x, position_y);
   //      result = EINTP_NONE;
   //   }
   //}
   //else
   //{
   //   if (position_y < samples_distance_.size() && position_x < entry_point_angle_sin_.size())
   //   {
   //      if (value_path != NULL) *value_path = samples_distance_[position_y];
   //      if (value_y != NULL) *value_y = samples_distance_[position_y] * entry_point_angle_cos_[position_x];
   //      if (value_x != NULL) *value_x = entry_point_axis_line_[position_x] + samples_distance_[position_y] * entry_point_angle_sin_[position_x];
   //      if (sample_index != NULL) *sample_index = GetSampleIndex(position_y, position_x);
   //      result = EINTP_NONE;
   //   }
   //}

   switch (type_)
   {
      case INTERPOLATOR_ANGULAR:
         if (orthogonal_data_format_orientation_)
         {
            if (position_x < samples_distance_.size() && position_y < entry_point_angle_sin_.size()) 
            {
               if (value_path != NULL) *value_path = samples_distance_[position_x] + start_range_;
               if (value_y != NULL) *value_y = (samples_distance_[position_x] + start_range_) * entry_point_angle_cos_[position_y];
               if (value_x != NULL) *value_x = entry_point_axis_line_[position_y] + samples_distance_[position_x] * entry_point_angle_sin_[position_y];
               if (sample_index != NULL) *sample_index = GetSampleIndex(position_x, position_y);
               result = EINTP_NONE;
            }
         }
         else
         {
            if (position_y < samples_distance_.size() && position_x < entry_point_angle_sin_.size()) 
            {
               if (value_path != NULL) *value_path = samples_distance_[position_y] + start_range_;
               if (value_y != NULL) *value_y = (samples_distance_[position_y] + start_range_) * entry_point_angle_cos_[position_x];
               if (value_x != NULL) *value_x = entry_point_axis_line_[position_x] + samples_distance_[position_y] * entry_point_angle_sin_[position_x];
               if (sample_index != NULL) *sample_index = GetSampleIndex(position_y, position_x);
               result = EINTP_NONE;
            }
         }
         break;
   
      case INTERPOLATOR_ANGULAR_SQUARE:
         if (orthogonal_data_format_orientation_)
         {
            if (position_x < samples_distance_.size() && position_y < entry_point_axis_line_.size()) 
            {
               if (value_path != NULL) *value_path = samples_distance_[position_x] + start_range_;
               if (value_y != NULL) *value_y = (samples_distance_[position_x] + start_range_) * sqr_entry_point_angle_cos_;
               if (value_x != NULL) *value_x = entry_point_axis_line_[position_y] + samples_distance_[position_x] * sqr_entry_point_angle_sin_;
               if (sample_index != NULL) *sample_index = GetSampleIndex(position_x, position_y);
               result = EINTP_NONE;
            }
         }
         else
         {
            if (position_y < samples_distance_.size() && position_x < entry_point_axis_line_.size()) 
            {
               if (value_path != NULL) *value_path = samples_distance_[position_y] + start_range_;
               if (value_y != NULL) *value_y = (samples_distance_[position_y] + start_range_)* sqr_entry_point_angle_cos_;
               if (value_x != NULL) *value_x = entry_point_axis_line_[position_x] + samples_distance_[position_y] * sqr_entry_point_angle_sin_;
               if (sample_index != NULL) *sample_index = GetSampleIndex(position_y, position_x);
               result = EINTP_NONE;
            }
         }
         break;
   
      case INTERPOLATOR_SQUARE:
         if (orthogonal_data_format_orientation_)
         {
            if (position_x < samples_distance_.size() && position_y < entry_point_axis_line_.size()) 
            {
               if (value_path != NULL) *value_path = samples_distance_[position_x] + start_range_;
               if (value_y != NULL) *value_y = samples_distance_[position_x] + start_range_;
               if (value_x != NULL) *value_x = entry_point_axis_line_[position_y];
               if (sample_index != NULL) *sample_index = GetSampleIndex(position_x, position_y);
               result = EINTP_NONE;
            }
         }
         else
         {
            if (position_y < samples_distance_.size() && position_x < entry_point_axis_line_.size()) 
            {
               if (value_path != NULL) *value_path = samples_distance_[position_y] + start_range_;
               if (value_y != NULL) *value_y = samples_distance_[position_y] + start_range_;
               if (value_x != NULL) *value_x = entry_point_axis_line_[position_x];
               if (sample_index != NULL) *sample_index = GetSampleIndex(position_y, position_x);
               result = EINTP_NONE;
            }
         }
         break;
   }
   return result;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CInterpolator::GetImageLimits (int *x_data_min, int *x_data_max, int *y_data_min, int *y_data_max, int *x_image_size, int *y_image_size)
{
T_Interpolator *img = NULL;

   if (!zoomed_) img = &image_;
   else img = &image_zoomed_;

   if (img != NULL) 
   {
      if (x_data_min != NULL) *x_data_min = orthogonal_data_format_orientation_ ? img->start_paint_sample : img->start_paint_line;
      if (x_data_max != NULL) *x_data_max = orthogonal_data_format_orientation_ ? img->end_paint_sample : img->end_paint_line;
      if (y_data_min != NULL) *y_data_min = orthogonal_data_format_orientation_ ? img->start_paint_line: img->start_paint_sample;
      if (y_data_max != NULL) *y_data_max = orthogonal_data_format_orientation_ ? img->end_paint_line : img->end_paint_sample;
      if (x_image_size != NULL) *x_image_size = img->n_paint_lines;
      if (y_image_size != NULL) *y_image_size = img->n_paint_samples;
   }
   return EINTP_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CInterpolator::SetInterpolatorEnabled (bool data)
{
int result;

   if (enabled_ == data) return EINTP_NONE;
   enabled_ = data;
   if (!interpolator_updated_) 
   {
      if ((result = UpdateResizeCanvas()) < 0) return RLOG(result);
      //if ((result = UpdateResizeData()) < 0) return RLOG(result);
      if ((result = SetBeamformer(n_parallel_lines_, n_beamformers_)) < 0) return RLOG(result);
      //if ((result = InterpolateImage()) < 0) return RLOG(result);
      if (zoomed_)
      {
         if (orthogonal_data_format_orientation_)
         {
            if ((result = InterpolateZoom(image_zoomed_.start_paint_sample, image_zoomed_.end_paint_sample, image_zoomed_.start_paint_line, image_zoomed_.end_paint_line)) < 0)
               return RLOG(result);
         }
         else
         {
            if ((result = InterpolateZoom(image_zoomed_.start_paint_line, image_zoomed_.end_paint_line, image_zoomed_.start_paint_sample, image_zoomed_.end_paint_sample)) < 0)
               return RLOG(result);
         }
      }
      else
      {
         if ((result = InterpolateImage()) < 0) return RLOG(result);
      }
   }
   return EINTP_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CInterpolator::SetSignedData (bool data)
{
   signed_data_ = data;
   return EINTP_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
bool CInterpolator::AllowMove(void)
{
   return zoomed_;// type_ > 0 && zoomed_;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CInterpolator::EnableImageFilterMean(int kernel_x, int kernel_y)
{
   image_filter_mean_kernel_x_ = kernel_x;
   image_filter_mean_kernel_y_ = kernel_y;
   if (image_filter_median_)
   {
      image_filter_median_ = false;
      image_filter_mean_ = false;
      image_filter_median_mean_ = true;
   }
   else
   {
      image_filter_mean_ = true;
      image_filter_median_mean_ = false;
   }
   return EINTP_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CInterpolator::SetImageFilterMean(bool enabled, int kernel_x, int kernel_y)
{
   if (enabled) return EnableImageFilterMean(kernel_x, kernel_y);
   else
   {
      image_filter_mean_kernel_x_ = kernel_x;
      image_filter_mean_kernel_y_ = kernel_y;
      DisableImageFilterMean();
   }
   return EINTP_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CInterpolator::EnableImageFilterMedian(int kernel_x, int kernel_y)
{
   image_filter_median_kernel_x_ = kernel_x;
   image_filter_median_kernel_y_ = kernel_y;
   if (image_filter_mean_)
   {
      image_filter_median_ = false;
      image_filter_mean_ = false;
      image_filter_median_mean_ = true;
   }
   else
   {
      image_filter_median_ = true;
      image_filter_median_mean_ = false;
   }
   return EINTP_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CInterpolator::SetImageFilterMedian(bool enabled, int kernel_x, int kernel_y)
{
   if (enabled) return EnableImageFilterMedian(kernel_x, kernel_y);
   else
   {
      image_filter_median_kernel_x_ = kernel_x;
      image_filter_median_kernel_y_ = kernel_y;
      DisableImageFilterMedian();
   }
   return EINTP_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CInterpolator::DisableImageFilterMean(void)
{
   image_filter_mean_ = false;
   if (image_filter_median_mean_)
   {
      image_filter_median_ = true;
      image_filter_median_mean_ = false;
   }
   return EINTP_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CInterpolator::DisableImageFilterMedian(void)
{
   image_filter_median_ = false; 
   if (image_filter_median_mean_)
   {
      image_filter_mean_ = true;
      image_filter_median_mean_ = false;
   }
   return EINTP_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CInterpolator::GetImageFilterMeanKernel(int *kernel_x, int* kernel_y)
{ 
   if (kernel_x != NULL) *kernel_x = image_filter_mean_kernel_x_; 
   if (kernel_y != NULL) *kernel_y = image_filter_mean_kernel_y_;
   return image_filter_mean_ || image_filter_median_mean_ ? 1 : 0;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int CInterpolator::GetImageFilterMedianKernel(int* kernel_x, int* kernel_y)
{ 
   if (kernel_x != NULL) *kernel_x = image_filter_median_kernel_x_;
   if (kernel_y != NULL) *kernel_y = image_filter_median_kernel_y_;
   return image_filter_median_ || image_filter_median_mean_ ? 1 : 0;
}









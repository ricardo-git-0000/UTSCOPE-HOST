// _____________________________________________________________________________
// ------ L I B R E R I A S   P R O P I A S   D E L   C O M P I L A D O R
// =============================================================================

//#include <limits>
#include <vector>

using namespace std;

// _____________________________________________________________________________
// ------ L I B R E R I A S   P R O P I A S   D E L   P R O Y E C T O
// =============================================================================

#include "c_interpolator.h"
#include "interpolator_error_code.h"
#include "log.h"
//#include "utils.h"

// _____________________________________________________________________________
// ------ V A R I A B L E S   G L O B A L E S
// =============================================================================

// _____________________________________________________________________________
// ------ CInterpolator class Methods
// _____________________________________________________________________________
// =============================================================================

//------------------------------------------------------------------------------
/**
The main function that implements QuickSort
arr[] --> Array to be sorted,
low --> Starting index,
high --> Ending index
*/
//------------------------------------------------------------------------------
void CInterpolator::QuickSort(unsigned char* array, int low, int high)
{
   int pivot, i, j;
   unsigned char data;

   if (low < high)
   {
      /* pi is partitioning index, arr[p] is now
      at right place */
      pivot = array[high]; // pivot  
      i = (low - 1); // Index of smaller element  

      for (j = low; j <= high - 1; j++)
      {
         // If current element is smaller than the pivot  
         if (array[j] < pivot)
         {
            i++; // increment index of smaller element  
            data = array[i];
            array[i] = array[j];
            array[j] = data;
         }
      }
      data = array[i + 1];
      array[i + 1] = array[high];
      array[high] = data;

      // Separately sort elements before  
      // partition and after partition  
      QuickSort(array, low, i);
      QuickSort(array, i + 2, high);
   }
}
//------------------------------------------------------------------------------
/**

*/
//------------------------------------------------------------------------------
int CInterpolator::ImageFilteringMedian(unsigned char* image)
{
   int x, y, k, id_img_y, id_kernel_y, id_img_offset, kernel_xi, kernel_xf, kernel_yi, kernel_yf, size_kernel = image_filter_median_kernel_x_ * image_filter_median_kernel_y_;
   vector<unsigned char> v(size_kernel);

   if (image_filter_median_kernel_x_ < 2 || image_filter_median_kernel_y_ < 2) return ELOG(charEINTP_Parameter, EINTP_Parameter);
   if (x_pixel_min_ >= x_pixel_max_ || y_pixel_min_ >= y_pixel_max_) return ELOG(charEINTP_Parameter, EINTP_Parameter);
   if (y_size_canvas_ < y_pixel_max_ || x_size_canvas_ < x_pixel_max_) return ELOG(charEINTP_Parameter, EINTP_Parameter);

   if (filt_image_.size() != x_size_canvas_ * y_size_canvas_)
   {
      filt_image_.resize(x_size_canvas_ * y_size_canvas_);
      fill(filt_image_.begin(), filt_image_.end(), 0);
   }

   kernel_xi = image_filter_median_kernel_x_ / 2;
   if (image_filter_median_kernel_x_ % 2 == 0) kernel_xf = kernel_xi - 1;
   else kernel_xf = kernel_xi;

   kernel_yi = image_filter_median_kernel_y_ / 2;
   if (image_filter_median_kernel_y_ % 2 == 0) kernel_yf = kernel_yi - 1;
   else kernel_yf = kernel_yi;

   for (y = y_pixel_min_ + image_filter_median_kernel_y_; y < y_pixel_max_ - kernel_yi; y++)
   {
      id_img_offset = y * x_size_canvas_;
      for (x = x_pixel_min_ + image_filter_median_kernel_x_; x < x_pixel_max_ - kernel_xi; x++)
      {
         // Matriz kernel
         for (k = 0, id_img_y = y - kernel_yi, id_kernel_y = 0; id_kernel_y < image_filter_median_kernel_y_ && k < size_kernel; id_kernel_y++, id_img_y++)
         {
            memcpy(&v[k], &image[id_img_y * x_size_canvas_ + x - kernel_xi], image_filter_median_kernel_x_);
            k += image_filter_median_kernel_x_;
         }
         QuickSort(&v[0], 0, size_kernel - 1);
         //filt_image_[id_img_offset + x] = size_kernel % 2 != 0 ? v[size_kernel / 2] : (v[(size_kernel - 1) / 2] + v[size_kernel / 2]) / 2.0;
         filt_image_[id_img_offset + x] = v[size_kernel / 2];
      }
   }
   memcpy(image, &filt_image_[0], x_size_canvas_ * y_size_canvas_);
   return EINTP_NONE;
}
//------------------------------------------------------------------------------
/**

*/
//------------------------------------------------------------------------------
int CInterpolator::ImageFilteringMean(unsigned char* image)
{
   unsigned long sum = 0;
   int x, y, k, id_img_y, id_kernel_x, id_kernel_y, id_img_offset, kernel_xi, kernel_xf, kernel_yi, kernel_yf, size_kernel = image_filter_mean_kernel_x_ * image_filter_mean_kernel_y_;
   int id_img_x, id_kernel_offset;

   if (image_filter_mean_kernel_x_ < 2 || image_filter_mean_kernel_y_ < 2) return ELOG(charEINTP_Parameter, EINTP_Parameter);
   if (x_pixel_min_ >= x_pixel_max_ || y_pixel_min_ >= y_pixel_max_) return ELOG(charEINTP_Parameter, EINTP_Parameter);
   if (y_size_canvas_ < y_pixel_max_ || x_size_canvas_ < x_pixel_max_) return ELOG(charEINTP_Parameter, EINTP_Parameter);

   if (filt_image_.size() != x_size_canvas_ * y_size_canvas_)
   {
      filt_image_.resize(x_size_canvas_ * y_size_canvas_);
      fill(filt_image_.begin(), filt_image_.end(), 0);
   }

   kernel_xi = image_filter_mean_kernel_x_ / 2;
   if (image_filter_mean_kernel_x_ % 2 == 0) kernel_xf = kernel_xi - 1;
   else kernel_xf = kernel_xi;

   kernel_yi = image_filter_mean_kernel_y_ / 2;
   if (image_filter_mean_kernel_y_ % 2 == 0) kernel_yf = kernel_yi - 1;
   else kernel_yf = kernel_yi;

   for (y = y_pixel_min_ + image_filter_mean_kernel_y_; y < y_pixel_max_ - kernel_yi; y++)
   {
      id_img_offset = y * x_size_canvas_;
      for (x = x_pixel_min_ + image_filter_mean_kernel_x_; x < x_pixel_max_ - kernel_xi; x++)
      {
         // Matriz kernel
         sum = 0;
         for (k = 0, id_img_y = y - kernel_yi, id_kernel_y = 0; id_kernel_y < image_filter_mean_kernel_y_ && k < size_kernel; id_kernel_y++, id_img_y++)
         {
            id_kernel_offset = id_img_y * x_size_canvas_;
            for (id_img_x = x - kernel_xi, id_kernel_x = 0; id_kernel_x < image_filter_mean_kernel_x_ && k < size_kernel; id_kernel_x++, id_img_x++, k++)
               sum += image[id_kernel_offset + id_img_x];
         }
         sum /= size_kernel;
         if (sum > 255) sum = 255;
         filt_image_[id_img_offset + x] = (unsigned char)sum;
      }
   }
   memcpy(image, &filt_image_[0], x_size_canvas_ * y_size_canvas_);
   return EINTP_NONE;
}
//------------------------------------------------------------------------------
/**

*/
//------------------------------------------------------------------------------
int CInterpolator::ImageFilteringMedianMean(unsigned char* image)
{
   int x, y, k, id_img_y, id_kernel_x, id_kernel_y, id_img_offset, kernel_xi, kernel_xf, kernel_yi, kernel_yf, size_kernel;
   int id_img_x, id_kernel_offset;
   unsigned long sum = 0;
   vector<unsigned char> v;

   if (image_filter_median_kernel_x_ < 2 || image_filter_median_kernel_y_ < 2) return ELOG(charEINTP_Parameter, EINTP_Parameter);
   if (image_filter_mean_kernel_x_ < 2 || image_filter_mean_kernel_y_ < 2) return ELOG(charEINTP_Parameter, EINTP_Parameter);
   if (x_pixel_min_ >= x_pixel_max_ || y_pixel_min_ >= y_pixel_max_) return ELOG(charEINTP_Parameter, EINTP_Parameter);
   if (y_size_canvas_ < y_pixel_max_ || x_size_canvas_ < x_pixel_max_) return ELOG(charEINTP_Parameter, EINTP_Parameter);

   if (filt_image_.size() != x_size_canvas_ * y_size_canvas_)
   {
      filt_image_.resize(x_size_canvas_ * y_size_canvas_);
      fill(filt_image_.begin(), filt_image_.end(), 0);
   }

   size_kernel = image_filter_median_kernel_x_ * image_filter_median_kernel_y_;
   if (size_kernel != v.size()) v.resize(size_kernel);

   kernel_xi = image_filter_median_kernel_x_ / 2;
   if (image_filter_median_kernel_x_ % 2 == 0) kernel_xf = kernel_xi - 1;
   else kernel_xf = kernel_xi;

   kernel_yi = image_filter_median_kernel_y_ / 2;
   if (image_filter_median_kernel_y_ % 2 == 0) kernel_yf = kernel_yi - 1;
   else kernel_yf = kernel_yi;

   for (y = y_pixel_min_ + image_filter_median_kernel_y_; y < y_pixel_max_ - kernel_yi; y++)
   {
      id_img_offset = y * x_size_canvas_;
      for (x = x_pixel_min_ + image_filter_median_kernel_x_; x < x_pixel_max_ - kernel_xi; x++)
      {
         // Matriz kernel
         for (k = 0, id_img_y = y - kernel_yi, id_kernel_y = 0; id_kernel_y < image_filter_median_kernel_y_ && k < size_kernel; id_kernel_y++, id_img_y++)
         {
            memcpy(&v[k], &image[id_img_y * x_size_canvas_ + x - kernel_xi], image_filter_median_kernel_x_);
            k += image_filter_median_kernel_x_;
         }
         QuickSort(&v[0], 0, size_kernel - 1);
         //filt_image_[id_img_offset + x] = size_kernel % 2 != 0 ? v[size_kernel / 2] : (v[(size_kernel - 1) / 2] + v[size_kernel / 2]) / 2.0;
         filt_image_[id_img_offset + x] = v[size_kernel / 2];
      }
   }
   
   size_kernel = image_filter_mean_kernel_x_ * image_filter_mean_kernel_y_;
   if (size_kernel != v.size()) v.resize(size_kernel);

   kernel_xi = image_filter_mean_kernel_x_ / 2;
   if (image_filter_mean_kernel_x_ % 2 == 0) kernel_xf = kernel_xi - 1;
   else kernel_xf = kernel_xi;

   kernel_yi = image_filter_mean_kernel_y_ / 2;
   if (image_filter_mean_kernel_y_ % 2 == 0) kernel_yf = kernel_yi - 1;
   else kernel_yf = kernel_yi;

   for (y = y_pixel_min_ + image_filter_mean_kernel_y_; y < y_pixel_max_ - kernel_yi; y++)
   {
      id_img_offset = y * x_size_canvas_;
      for (x = x_pixel_min_ + image_filter_mean_kernel_x_; x < x_pixel_max_ - kernel_xi; x++)
      {
         // Matriz kernel
         sum = 0;
         for (k = 0, id_img_y = y - kernel_yi, id_kernel_y = 0; id_kernel_y < image_filter_mean_kernel_y_ && k < size_kernel; id_kernel_y++, id_img_y++)
         {
            id_kernel_offset = id_img_y * x_size_canvas_;
            for (id_img_x = x - kernel_xi, id_kernel_x = 0; id_kernel_x < image_filter_mean_kernel_x_ && k < size_kernel; id_kernel_x++, id_img_x++, k++)
               sum += filt_image_[id_kernel_offset + id_img_x];
         }
         sum /= size_kernel;
         if (sum > 255) sum = 255;
         image[id_img_offset + x] = (unsigned char)sum;
      }
   }
   return EINTP_NONE;
}

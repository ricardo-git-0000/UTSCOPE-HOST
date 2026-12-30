#ifndef utilsH
#define utilsH
// -----------------------------------------------------------------------------
/**
 @file interplib.cpp

 @brief Este archivo contiene la implementación de las funciones de interpolación de una imagen UT.
 @author (rg) Ricardo González

 <pre>
 MODIFICATION HISTORY:

 Ver   Who  Date     Changes
 ----- ---- -------- -----------------------------------------------------------
 1.00a (rg) 11/29/10 First release
 </pre>
*/
// -----------------------------------------------------------------------------
// _____________________________________________________________________________
// ------ L I B R E R I A S   P R O P I A S   D E L   C O M P I L A D O R
// =============================================================================

#include <vector>

using namespace std;

// _____________________________________________________________________________
// ------ L I B R E R I A S   P R O P I A S   D E L   P R O Y E C T O
// =============================================================================

#include "tad.h"

// _____________________________________________________________________________
// ------ C O N S T A N T   D E F I N I T I O N
// =============================================================================

#define common_error_code_start     -50

#define ECOM_NONE                   0

#define ECOM_PathFile               (common_error_code_start - 1)
#define charECOM_PathFile           "Error accessing path or file"

#define ECOM_Parameter              (common_error_code_start - 2)
#define charECOM_Parameter          "Error: Parámetro fuera de rango."

#define ECOM_NoMemory               (common_error_code_start - 3)
#define charECOM_NoMemory           "Error en la reserva de memoria dinámica"

#define ECOM_MathFunction           (common_error_code_start - 4)
#define charECOM_MathFunction       "Error en el cálculo de una función matemática."

#define ECOM_RecursiveAcquire       (common_error_code_start - 5)
#define charECOM_RecursiveAcquire   "Error, Recursive Acquire at critical section."

#define ECOM_RecursiveRelease       (common_error_code_start - 6)
#define charECOM_RecursiveRelease   "Error, Recursive Release at critical section."

#define ECOM_Acquire                (common_error_code_start - 7)
#define charECOM_Acquire            "Error acquiring critical section ."

#define ECOM_DeleteAcquire          (common_error_code_start - 8)
#define charECOM_DeleteAcquire      "Error deleting component whitout acquiring critical section ."

#define ECOM_IdThreadNULL           (common_error_code_start - 9)
#define charECOM_IdThreadNULL       "Error deleting component whitout acquiring critical section ."

#define ECOM_DataInconsistency       (common_error_code_start - 10)
#define charECOM_DataInconsistency    "Error, Existe una inconsistencia en los datos."

#define ECOM_PtrAccess_NULL			      (common_error_code_start - 11)
#define charECOM_PtrAccess_NULL         "ERROR: Acceso a puntero NULL."

#define common_error_code_end       ECOM_IdThreadNULL

int GetUtilsErrorCode(int error_code, char* str);

bool StrContains (AnsiString str, AnsiString sub_str);

AnsiString ToUpper (AnsiString str);

int StrLength (AnsiString str);

float dB2Linear (float db);

float Linear2dB (float linear);

unsigned int Log2 (unsigned int data);

void* Realloc(void* ptr, size_t n_data);

void* Malloc(size_t n_data);

int Round32 (float data);

unsigned long Round32u (float data);

short int Round16 (float data);

unsigned short Round16u (float data);

unsigned short Round16u_d (double data);

unsigned char Round8u (double data);

unsigned char Round8u (float data);

char Round8 (double data);

int RoundUp32 (float f);

unsigned short RoundUp16u (float f);

int RoundDown (float f);

float Media(float *array, int n);

int FindLowerData (vector<float> &distance, int ind_ref, float data);

int FindLowerData_Int32 (vector<int> &distance, int ind_ref, float data);

int FindHigherData (vector<float> &distance, int ind_ref, float data);

int FileCopy(char *src, char *dest);

void polyfit_2do_grado (vector<float> y, vector<float> &coef);

void polyfitval_2do_grado (vector<float> y, vector<float> &y_filt);

void polyfitval_2do_grado (vector<float> y, vector<float> x, vector<float> &y_out);

void polyval (float *coef, int n_coef, vector<float> x, vector<float> &y_out);

float polyval (float *coef, int n_coef, float x);

int polyval (vector<float> &coefficient, vector<float> &x, vector<float> &y_out);

float polyval_y (vector<float> &coefficients, float x);

int polyval ( float *coef,
               int n_coef,
               float x_min,
               float x_resolution,
               int n_data,
               float *x,
               float *y);

int polyval ( float *coef,
               int n_coef,
               float x_min,
               float x_resolution,
               int n_data,
               double *x,
               double *y);

float polyderval (float *coef, int n_coef, float x);

int cirval (   float x_center,
               float z_center,
               float radius,
               vector<float> &x,
               vector<float> &y);

int cirval (   float x_center,
               float z_center,
               float radius,
               float x_min,
               float x_resolution,
               int n_data,
               float *x,
               float *y);

int cirval (   float x_center,
               float z_center,
               float radius,
               float x_min,
               float x_resolution,
               int n_data,
               double *x,
               double *y);

int cirval (float x_center, float z_center, float radius, float x, float *z);

float cirderval (float x_center, float z_center, float radius, float x);

int polyfitval_n_grado  (  float *y,
                           float *x,
                           float *coefficients_ec,
                           float *y_fit,
                           float *desviation,
                           int *deviation_points,
                           float *desviation_mean,
                           float deviation_threshold,
                           int n_points,
                           int degree);

int EstimaCirc (float *xp, float *zp, float *coef, int n_points);

//------------------------------------------------------------------------------
/**
The main function that implements QuickSort
arr[] --> Array to be sorted,
low --> Starting index,
high --> Ending index
*/
//------------------------------------------------------------------------------
template <typename T_Array>
void QuickSort(T_Array* array, int low, int high)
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
template void QuickSort(int* array, int low, int high);


#endif

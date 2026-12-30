#ifndef c_interpolator_typeH
#define c_interpolator_typeH

// _____________________________________________________________________________
// ------ L I B R E R I A S   P R O P I A S   D E L   C O M P I L A D O R
// =============================================================================

// _____________________________________________________________________________
// ------ L I B R E R I A S   P R O P I A S   D E L   P R O Y E C T O
// =============================================================================

// _____________________________________________________________________________
// ------ D E F I N I C I O N   D E   C O N S T A N T E S
// =============================================================================

#define INTP_MAX_HANDLE 1000

// _____________________________________________________________________________
// ------ D E F I N I C I O N   D E   T I P O S
// =============================================================================

typedef struct TDataInterpLin {
    float X, Y;
    float P1, P2, P3, P4;
    int iS1, iS2, iS3, iS4;
} TDataInterpLin;

typedef struct TCfgInterpLin {
    int enable;
    int x_dest;
    int y_dest;
    int x_source;
    int y_source;
} TCfgInterpLin;

typedef struct TDatosInterpoladorGenerico {
    int x, y;      //identificador de cada pixel de la imagen destino
    int mMi1; //%numero de muestra en la linea de la izquierda
    int mMd1; //%numero de muestra en la linea de la derecha
    int idv;  // Indice e la muestra cuando la interpolación es con el vecino más proximo.
    int id1;  // Indice e la muestra superior-izquierda cuando la imnterpolación es bilinial.
    int id2;  // Indice e la muestra inferior-izquierda cuando la imnterpolación es bilinial.
    int id3;  // Indice e la muestra superior-derecha cuando la imnterpolación es bilinial.
    int id4;  // Indice e la muestra inferior-derecha cuando la imnterpolación es bilinial.
    float pd1;
    float pd2;
    float pd3;
    float pd4;
    int b_lin;     //%numero de linea de la izquierda
    float mPi1;     //%peso de la primer muestra sobre a linea de la izquierda
    float mPi2;     //%peso de la segunda muestra sobre a linea de la izquierd
    float mPd1;     //%peso de la primer muestra sobre a linea de la derecha
    float mPd2;     //%peso de la segunda muestra sobre a linea de la derecha
    int sample;
    int line;
} TDatosInterpoladorGenerico;

typedef struct TCfgGenericInterp {
    int x_dest;
    int y_dest;
} TCfgGenericInterp;

typedef struct T_Point {
   int x;
   int y;
} T_Point;

typedef struct T_Interpolator {
   bool updated;
   int start_paint_line;
	int end_paint_line;
   int n_paint_lines;

   int start_paint_sample;
	int end_paint_sample;
	int n_paint_samples;

   float factor_x;
   float factor_y;
   float factor_min;

   float offset_x;
   float offset_y;

   float min_axis_line;
   float max_axis_line;
   float min_axis_data;
   float max_axis_data;

   vector<float> start_axis_line;   // Coordenada x del punto inicial de cada ASCAN
   vector<float> start_axis_data; // Coordenada z del punto inicial de cada ASCAN
   vector<float> end_axis_line;     // Coordenada x del punto final de cada ASCAN
   vector<float> end_axis_data;   // Coordenada z del punto final de cada ASCAN

   vector<TDatosInterpoladorGenerico> interpolator;
   vector<vector<T_Point> > pixel_to_position;
   int pixel_to_position_size_1;
   int pixel_to_position_size_2;
   vector<vector<T_Point> > position_to_pixel_xy;
   int position_to_pixel_xy_size_1;
   int position_to_pixel_xy_size_2;
   vector<vector<T_Point> > position_to_pixel_yx;
   int position_to_pixel_yx_size_1;
   int position_to_pixel_yx_size_2;
} T_Interpolator;

#endif

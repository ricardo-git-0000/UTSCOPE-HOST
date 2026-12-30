#ifndef c_pdfH
#define c_pdfH

#include "pdf_block.h"
#include "pdf_blockImage.h"

#define InicioPagina 55 /* offset para el inicio de escritura de cada pagina*/
#define Left_Border 40	/* Margen izquierdo de la pagina */
#define Right_Border 40  /* Margen derecho de la pagina */
#define Top_Border 40    /* Margen superior de la pagina */
#define Bottom_Border 40 /* Margen inferior de la pagina */
#define Font_Size 12	/* Tamaño de la fuente */
#define Constante_Offset 5 /* Espacio de Incremente al ofset de cada bloque*/

class C_PDF
{
private:	// User declarations
	HPDF_Doc  handle_pdf;
	HPDF_Page handle_page;
	HPDF_Page page_new;
	HPDF_Destination handle_destination;
	HPDF_Image handle_image;
	int font_size;
	int page_left_limit;
	int page_right_limit;
	int page_top_limit;
	int page_bottom_limit;
	int page_border_width;
	int page_border_height;
	int offset_y;
	int ultimaCelda;
	int initPDF (void);
	int New_Page;


public:

	vector < C_Block* > block;
	vector < C_BlockImage* > block_Image;
	int NumberPages;
	char filename_pdf[127];
	char filename_logo[127];
	char ComponentID[127];
	char VersionReport[127];


	C_PDF(  char *filename_pdf,
			char *filename_logo,
			char *ComponentID,
			char *VersionReport);

	~C_PDF(){};
   int NewPage(void);
	/*	Create block creara un bloque con un numero de filas, columnas y el titulo que tendra el bloque donde lo escribira directamente. */
	int CreateBlock( int rows,
						  int columns,
						  char *tittle);
   void DeleteBlocks(void);

   int CreateBlockImage( AnsiString Title, bool InPage);

   int AddBlockImage(int id, AnsiString fileImageName, AnsiString CaptionImage);

   int BlockImageDraw(int id);

   HPDF_Image load_image(const char  *filename,
						 int		 *size_x,
						 int		 *size_y);

	int headerPDF(  int page_left_limit,
					int page_bottom_limit,
					char *filename_pdf,
					char *ComponentID );

	int bottomPDF( int page_left_limit,
					int page_top_limit,
					char *version );

	int Write(	int block,
				int row,
				int column,
				char *parameter,
				char *value);

	int rectangleDraw(	int page_left_limit,
						int page_right_limit,
						int page_top_limit,
					   	int page_bottom_limit);

	int SavePDF_file(char *filename_pdf);
};

#endif


#ifndef c_blockImageH
#define c_blockImageH

#include <vector.h>

class C_BlockImage// : public C_BlockImage
{

private:	// User declarations
	int offset;
	int font_size;
	bool justify; /* justifica verticalmente el tamaño de las imagenes respecto al espacio de la pagina sobrante */
	AnsiString TitleBlock;
	HPDF_Destination handle_destination;
	HPDF_Image handle_image;

public:		// User declarations
	HPDF_Doc  handle_pdf;
	HPDF_Page handle_page;

	vector <AnsiString >  FileImage;
	vector <AnsiString >  CaptionImage;
	vector <int>  TotalWidth;
	vector <int>  TotalHeight;

	C_BlockImage (  HPDF_Doc  handle_pdf,
					HPDF_Page handle_page,
					int font_size,
					int offsetPage,
					bool fit, /* variable que me dira si debo o no ajustar las imagenes al alto de la página*/
					AnsiString tittle);

	~C_BlockImage() {};

	int C_BlockImage::AddImage(AnsiString ImageFile, AnsiString Caption);

	int C_BlockImage::DrawImageBlock();

	int C_BlockImage::CheckDrawImageBlock( );

	int OffSet(int block);

	void SetOffset(int value){ offset=value; }

	int GetOffset(void){return offset; }
};

#endif


#ifndef c_blockH
#define c_blockH

#include <vector.h>

class C_Block// : public C_PDF
{
private:	// User declarations

	int offset;
	int EndPage;

public:		// User declarations
	HPDF_Doc  handle_pdf;
	HPDF_Font handle_font;
	HPDF_Page handle_page;
	int font_size;
	int page_left_limit;
	int page_right_limit;
	int page_top_limit;
	int page_bottom_limit;
	int page_border_width;
	int page_border_height;

	vector <int>  indexX ;
	vector <int>  indexY ;

	C_Block (HPDF_Doc  handle_pdf,
				HPDF_Page handle_page,
				int font_size,
				int page_left_limit,
				int page_right_limit,
				int page_top_limit,
				int page_bottom_limit,
				int page_border_width,
				int page_border_height,
				int rows,
				int columns,
				char *tittle);

	~C_Block() {};

	int Paint(int XcoorStart,
			  int YcoorStart,
			  int XcoorEnd,
			  int YcoorEnd);

	int Write(	int row,
				int column,
				char *parameter,
				char *value);

	int OffSet(int block);

	void SetOffset(int value){ offset=value;}

	int GetOffset(void){return offset;}

};

#endif


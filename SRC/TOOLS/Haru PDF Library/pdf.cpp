#include <vcl.h>
#pragma hdrstop

#include <tchar.h>

#include "hpdf.h"
//#include "FSensitivityCalibration.h"
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <time.h>
#include <jpeg.hpp>
#include <setjmp.h>
#include <iostream>
#include <vector>
#include "pdf.h"
#include "pdf_err.h"
#include "log.h"


// -----------------------------------------------------------------------------
jmp_buf env;

#ifdef HPDF_DLL
void  __stdcall
#else
void
#endif
error_handler ( HPDF_STATUS   error_no,
				HPDF_STATUS   detail_no,
				void    	  *user_data)
{
//	longjmp(env, 1);       //c
//throw std::exception(); // c++
}



// -----------------------------------------------------------------------------
/** !rectangleDraw
Genera un rectangulo con los bordes de la pagina donde se realizara la escritura
y diagramas del informe

@param[in] page_left_limit.- borde izquierdo
@param[in] page_right_limit.- borde derecho
@param[in] page_top_limit.- borde superior
@param[in] page_bottom_limit.- borde inferior
@return un identificador de error.
*/
// -----------------------------------------------------------------------------
int C_PDF::rectangleDraw(int page_left_limit,
						 int page_right_limit,
						 int page_top_limit,
						 int page_bottom_limit)
{
int x, y, ErrLog ;

	page_border_width = HPDF_Page_GetWidth(handle_page) - page_left_limit - page_right_limit;
	page_border_height = HPDF_Page_GetHeight(handle_page) - page_bottom_limit - page_top_limit -33;
	x = page_left_limit;
	//y = HPDF_Page_GetHeight(handle_page) - page_border_height - page_bottom_limit ;
	y = page_bottom_limit;
	HPDF_Page_SetLineWidth (handle_page, 0.5);

	if ((ErrLog = HPDF_Page_Rectangle(handle_page,
									  x,
									  y,
									  page_border_width,
									  page_border_height)) > 0)

		return ELOG(charEPDF_PAGERECTANGLE,EPDF_PAGERECTANGLE);

	HPDF_Page_Stroke (handle_page);
	/* Posicion de cominezo de Bloques*/
	page_border_height = HPDF_Page_GetHeight(handle_page) - page_bottom_limit - page_top_limit;
	return EPDF_NONE;
}

/*!  bottomPDF
funcion para generar el pie de pagina PDF.

@param[in] page_left_limit.- posicion izquierda del cursor
@param[in] page_bottom_limit.- posicion superior de la pagina, donde estar el cursor
@param[in] version.- Cadena con la version del creador de informes PDF

@return un identificador de error
*/
int C_PDF::bottomPDF(int page_left_limit , int page_top_limit, char *version )
{
	char s[10];
	AnsiString str;
	font_size = 10;
	HPDF_Page_BeginText (handle_page);

	HPDF_Page_SetFontAndSize (handle_page, HPDF_GetFont (handle_pdf, "Helvetica-Oblique", "ISO8859-3"), font_size);
	HPDF_Page_MoveTextPos (handle_page, page_left_limit, page_top_limit  - (10));
	HPDF_Page_ShowText (handle_page, version);
	HPDF_Page_EndText (handle_page);

	HPDF_Page_BeginText (handle_page);
	HPDF_Page_MoveTextPos (handle_page, 13*page_left_limit - 10 , page_top_limit- font_size);
	sprintf(s,"Page - %d\n",NumberPages);
	HPDF_Page_ShowText (handle_page,s);
	HPDF_Page_EndText (handle_page);
	NumberPages=NumberPages+1;
	font_size = 12;
	return EPDF_NONE;
}
// -----------------------------------------------------------------------------
/*!  headerPDF
funcion para generar la cabezera de la pagina PDF. esta sera limitada a editar solametne el parametro
de Identificador del component.

@param[in] page_left_limit.- posicion izquierda del cursor
@param[in] page_bottom_limit.- posicion superior de la pagina, donde estar el cursor
@param[in] filename_pdf.- Nombre del Fichero PDF a crear
@param[in] ComponentID.- Parametro ID que describe el elemento a inspeccionar.
@return un identificador de error
*/
// -----------------------------------------------------------------------------
int C_PDF::headerPDF(int page_left_limit , int page_bottom_limit, char *filename_pdf, char *ComponentID )
{
	int offset_x,  x, y, number_head;
	int rectangle_width, rectangle_height, New_rectangle_width, New_rectangle_height,ReducePercent_height,ReducePercent_width ;
	int i, RetornoError;
	time_t fh;
	char s[255];
	AnsiString str;

	font_size = 12;
	number_head=4;
	offset_x= page_left_limit;
	offset_y= page_bottom_limit;
/*!  Marco superior izquierdo --> Logo */
	if (FileExists(filename_logo))
	{
		rectangle_width = page_border_width / number_head; /*  El encabezado tendra 4 columnas fijas*/
		rectangle_height = 30;
		x = offset_x;
		y = HPDF_Page_GetHeight(handle_page) - rectangle_height - offset_y;
		handle_destination = HPDF_Page_CreateDestination (handle_page);
		HPDF_Destination_SetXYZ (handle_destination, x, y, 1);
		HPDF_SetOpenAction(handle_pdf, handle_destination);
		HPDF_Page_SetFontAndSize (handle_page, HPDF_GetFont (handle_pdf, "Helvetica", "ISO8859-3"), font_size);

		handle_image = load_image ( filename_logo, &New_rectangle_width, &New_rectangle_height);
		/* AutoSize by handle imagen options */
		if (New_rectangle_width > rectangle_width)
		{
			ReducePercent_width =(100*  ( HPDF_Image_GetWidth (handle_image) - rectangle_width ) / HPDF_Image_GetWidth (handle_image) );
			New_rectangle_width = (New_rectangle_width *(100-ReducePercent_width)/100);
			ReducePercent_height =(100*  ( HPDF_Image_GetHeight(handle_image) - rectangle_height )/ HPDF_Image_GetHeight(handle_image) );
			New_rectangle_height =  (New_rectangle_height *(100-ReducePercent_height)/100);
		}

		/* Draw image to the canvas. */
		RetornoError=HPDF_Page_DrawImage ( handle_page,
											handle_image,
											x,
											y,
											New_rectangle_width ,
											New_rectangle_height);
		if  (RetornoError!=0)
			return RLOG(RetornoError);

		offset_y = (HPDF_Page_GetHeight(handle_page)- rectangle_height - InicioPagina);

		x=x+3; /* pequeño offset para darle espacio al logo*/
		for (i=0;i<number_head-1;i++)
		{
			x = x+rectangle_width;
			HPDF_Page_Rectangle( handle_page,
										x,
										y,
										rectangle_width,
										rectangle_height);
			HPDF_Page_Stroke (handle_page);
		}
	}
	else
	{  number_head = number_head -1;
		rectangle_width = page_border_width / (number_head ); /*  El encabezado tendra 4 columnas fijas*/
		rectangle_height = 30;
		x = offset_x;
		y = HPDF_Page_GetHeight(handle_page) - rectangle_height - offset_y;
		handle_destination = HPDF_Page_CreateDestination (handle_page);
		HPDF_Destination_SetXYZ (handle_destination, x, y, 1);
		HPDF_SetOpenAction(handle_pdf, handle_destination);
		HPDF_Page_SetFontAndSize (handle_page, HPDF_GetFont (handle_pdf, "Helvetica", "ISO8859-3"), 12);

		offset_y = (HPDF_Page_GetHeight(handle_page)- rectangle_height - InicioPagina);
		ELOG(charEPDF_NOLOGO,EPDF_NOLOGO);
		//return RLOG(EPDF_NOLOGO)
		for (i=0;i<number_head;i++)
		{
			if (i==(number_head-1))
			{
				ultimaCelda= (HPDF_Page_GetWidth(handle_page) - page_right_limit) - (x + rectangle_width);
				HPDF_Page_Rectangle( handle_page,
									 x,
									 y,
									 rectangle_width+ultimaCelda,
									 rectangle_height);
				HPDF_Page_Stroke (handle_page);

			}
			else
			{
				HPDF_Page_Rectangle( handle_page,
									 x,
									 y,
									 rectangle_width,
									 rectangle_height);
				HPDF_Page_Stroke (handle_page);
				x = x+rectangle_width;
			}
		}
		//x = x-rectangle_width;
	}

	New_Page = offset_y;
	//rectangle_width = (page_border_width / number_head);
	/* Titulos de las cabeceras */
	HPDF_Page_BeginText (handle_page);
//	font_size = 12;
	HPDF_Page_SetFontAndSize (handle_page, HPDF_GetFont (handle_pdf, "Helvetica-Bold", "ISO8859-3"), font_size);
	HPDF_Page_MoveTextPos (handle_page, x + font_size, y + rectangle_height - font_size);
	HPDF_Page_ShowText (handle_page, "COMPONENT ID");
	HPDF_Page_EndText (handle_page);

	HPDF_Page_BeginText (handle_page);
	HPDF_Page_MoveTextPos (handle_page, (x-rectangle_width) + font_size, y + rectangle_height - font_size);
	HPDF_Page_ShowText (handle_page, "FILE NAME");
	HPDF_Page_EndText (handle_page);

	HPDF_Page_BeginText (handle_page);
	HPDF_Page_MoveTextPos (handle_page, (x-2*rectangle_width) + font_size, y + rectangle_height - font_size);
	HPDF_Page_ShowText (handle_page, "DATE");
	HPDF_Page_EndText (handle_page);

	/* Valores de las Cabeceras */
	/* Fecha y Hora */ 
	HPDF_Page_BeginText (handle_page);
	HPDF_Page_SetFontAndSize (handle_page, HPDF_GetFont (handle_pdf, "Helvetica", "ISO8859-3"), font_size);
	HPDF_Page_MoveTextPos (handle_page, (x-2*rectangle_width) + font_size, y + 3);
	fh = time(NULL);
	strftime(s, 255, "%d/%m/%Y  -  %H:%M", localtime(&fh));
	HPDF_Page_ShowText (handle_page, s);
	HPDF_Page_EndText (handle_page);
	/* Nombre del Fichero PDF */
	HPDF_Page_BeginText (handle_page);
	HPDF_Page_MoveTextPos (handle_page, (x-rectangle_width) + font_size, y + 3);
	HPDF_Page_ShowText (handle_page,filename_pdf );
	HPDF_Page_EndText (handle_page);
	/* Nombre del Componente */
	HPDF_Page_BeginText (handle_page);
	HPDF_Page_MoveTextPos (handle_page, x + font_size, y + 3);
	HPDF_Page_ShowText (handle_page,ComponentID );
	HPDF_Page_EndText (handle_page);
	return EPDF_NONE;
}
/*! initPDF
Metodo que inicializa la pagina PDF, con cabeceras y pie de pagina.

@return un codigo de error
*/
int C_PDF::initPDF (void)
{
//const char* page_title = "Inspection Report (PDF file)";
/*! Initializing a document object. */
	handle_pdf = HPDF_New (error_handler, NULL);   /* El error por el puntero de Error_handler*/
//	handle_pdf = HPDF_New (NULL, NULL);

	if (!handle_pdf)
	{
		return ELOG (charEPDF_ERRORCREATEPDF, EPDF_ERRORCREATEPDF)
	}
	if (setjmp(env))
	{
		HPDF_Free (handle_pdf);
		return ELOG(charEPDF_ERROTCREATEPDFfree, EPDF_ERROTCREATEPDFfree);
	}
/*!  Setting a document object. */
	HPDF_SetCompressionMode (handle_pdf, HPDF_COMP_ALL);
/*! Create a page object. */
	handle_page = HPDF_AddPage (handle_pdf);
	return EPDF_NONE;
}

/*! C_PDF
Constructor de la clase pdf donde se genera un pdf por informe realizado.
@param[in] filename_pdf.- nombre del fichero pdf que se creara-
@param[in] filename_logo.- nombre del fichero del logo de la empresa que realizara el inform
@param[in] ComponentID.- nombre del componente ID de la pieza de inspección
@param[in] VersionReport.- Version del Reporte Generado (esto se puede rellenar directamente)
*/
C_PDF::C_PDF(char *filename_pdf, char *filename_logo, char *ComponentID,char *VersionReport)
{
	AnsiString str;
	page_left_limit = Left_Border;
	page_right_limit = Right_Border;
	page_top_limit = Top_Border;
	page_bottom_limit = Bottom_Border;

	str.Insert(filename_pdf,1);
	str=str.SubString(2,str.Length()-1); // la anterior y esta me quitan el '\' de la cadena
	strcpy(filename_pdf,str.c_str());
	strcpy(this->filename_pdf, filename_pdf);
	strcpy(this->filename_logo, filename_logo);
	strcpy(this->ComponentID, ComponentID);
	strcpy(this->VersionReport, VersionReport);


	//NumberPages=0;
	initPDF();
	rectangleDraw(	page_left_limit,
						page_right_limit,
						page_top_limit,
						page_bottom_limit);
	headerPDF(page_left_limit, page_bottom_limit, filename_pdf, ComponentID);
	NumberPages=1;
	bottomPDF(page_left_limit, page_top_limit, VersionReport);
	block.clear();
	block_Image.clear();
}

/*! DeleteBlocks
Funcion que elimina los identificadores dentro de la lista de Clases creada.
Esta función esta pensada para actuar como destructor de esta clase.
*/
void C_PDF::DeleteBlocks(void)
{  unsigned int i;
   for (i=0; i<block.size(); i++)
   {
	  if (block[i] != NULL)
		delete block[i];
   }

   for (i = 0; i < block_Image.size(); i++)
   {
	  if (block_Image[i] !=NULL)
		delete block_Image[i];
   }
}

/*! LOAD IMAGE
Funcion que Carga la Imagen en memoria para colocarla en la pagina activa.
@param[in] filename.- Nombre del archivo de la imagen
@param[in] X.- Tamañao en X de la imagen
@param[in] Y.- Tamaño en Y de la imagen
@return el handle de la imagen (descriptor de la imagen)
*/
HPDF_Image C_PDF::load_image (const char  *filename,
								int			*size_x,
								int			*size_y)
{
	if ((handle_image = HPDF_LoadJpegImageFromFile (handle_pdf, filename)) != NULL)
	{//	handle_image = HPDF_LoadJpegImageFromFile (handle_pdf, filename);
		*size_x = HPDF_Image_GetWidth (handle_image);
		*size_y = HPDF_Image_GetHeight (handle_image);
	}
	return handle_image;
}

/*! NewPage
Funcion que genera una pagina nueva PDF, los identificadores de la pagina son
creados automaticamente
*/
int C_PDF::NewPage(void)
{
   handle_page = HPDF_AddPage (handle_pdf);
   rectangleDraw(	page_left_limit,
                  page_right_limit,
                  page_top_limit,
                  page_bottom_limit);
   headerPDF(page_left_limit, page_bottom_limit, filename_pdf, ComponentID );
   bottomPDF(page_left_limit, page_top_limit, VersionReport );

   return EPDF_NONE;
}

/*! Create Block
Metodo para crear un Bloque.
@param[in] rows.- numero de filas
@param[in] columns.- numero de columnas
@param[in] tittle.- Texto del titulo que tendra el bloque
@return un identificador de error
*/
int C_PDF::CreateBlock( int rows, int columns, char *tittle)
{
int end,i,j, offset1;//n_bloque=c_bloque.size(); /* caso de indentificador de bloques generico*/
C_Block *aux ;
font_size=12;

if (block.size()>0)
{
	New_Page = block.back()->GetOffset();

}
	//if (New_Page < 150)
	if (New_Page < 200)
		NewPage();

	page_border_height = offset_y;
	aux = new C_Block(handle_pdf,
					  handle_page,
					  font_size,
					  page_left_limit,
					  page_right_limit,
					  page_top_limit,
					  page_bottom_limit,
					  page_border_width,
					  page_border_height,
					  rows,
					  columns,
					  tittle);
/* PARA EL OFFSET */
	offset_y = aux->GetOffset()-Constante_Offset;
	aux->SetOffset(offset_y);
	block.push_back(aux);

/* ---------------------------------------------------- */
	return block.size() - 1; //id;
}

/*! CreateBlockImage
Metodo para crear un Bloque con una sola IMAGEN
@param[in] fileImageName.- Nombre de la IMAGEN a recuperar y pegar en la zona determinada de la pagina activa.
@return un identificador de error
*/
int C_PDF::CreateBlockImage( AnsiString Title, bool InPage)
{
int end,i,j, offset1;//n_bloque=c_bloque.size(); /* caso de indentificador de bloques generico*/
C_BlockImage *aux ;
font_size=12;


	if (block.size()>0)
	{
		New_Page = block.back()->GetOffset();
	}

	if (!InPage)
	{
		if (New_Page < 450)
			NewPage();
	}

	page_border_height = offset_y;
	aux = new C_BlockImage(handle_pdf,
						   handle_page,
						   font_size,
						   New_Page,
						   InPage,
						   Title);
	/* PARA EL OFFSET */
	//	offset_y = aux->GetOffset();
	block_Image.push_back(aux);

	return block_Image.size() -1; //id;

}

/*! Add Block Image
Metodo que agrega una imagen al bloque de Imagen previamente creado
@param[in] id.- identificador del bloque imagen
@param[in] fileImageName.- nombre del archivo imagen
@param[in] CaptionImage.- titulo de la imagen
@return un identificador de error
*/
int C_PDF::AddBlockImage(int id, AnsiString fileImageName, AnsiString CaptionImage)
{
	int ErrLog;

	if (id >= block_Image.size())
		return ELOG(charEPDF_BLOCKIMAGEERROR ,EPDF_BLOCKIMAGEERROR);

	ErrLog = block_Image[id]->AddImage(fileImageName, CaptionImage);
	if (ErrLog != 0)
		return ELOG(charEPDF_BLOCKIMAGEERROR ,EPDF_BLOCKIMAGEERROR);

		return EPDF_NONE;
}

/*! Block Image Draw
Metodo para dibujar las imagenes previamente insertadas

@param[in] id.- identificador del bloque imagen a dibujar
@return un identificador de error
*/
int C_PDF::BlockImageDraw(int id)
{
int error;

	if (id >= block_Image.size())
		return ELOG(charEPDF_BLOCKIMAGEERROR ,EPDF_BLOCKIMAGEERROR);

	if ((error = block_Image[id]->DrawImageBlock()) != 0)
		return ELOG(charEPDF_BLOCKIMAGEERROR,EPDF_BLOCKIMAGEERROR);

	if (block.size() > 0)
      block[(block.size())-1]->SetOffset(block_Image[id]->GetOffset());

	offset_y = block_Image[id]->GetOffset()-Constante_Offset;
	return EPDF_NONE;
}


/*! SavePDF_file
Metodo para Grabar el documento PDF creado.

@param[in]  filename_pdf.- Nombre con el que se grabara el Documento PDF
@return un parametro de error
 */
int C_PDF::SavePDF_file(char *filename_pdf)
{
	int ErrLog;

	ErrLog=HPDF_SaveToFile (handle_pdf, filename_pdf);
   if (ErrLog == HPDF_FILE_OPEN_ERROR)
	  {return ELOG(charEPDF_SAVEPDF_OpenedFile,EPDF_SAVEPDF_OpenedFile);}
	else if (ErrLog>0)
		{return ELOG(charEPDF_SAVEPDF,EPDF_SAVEPDF);}

	HPDF_Free (handle_pdf);
	return EPDF_NONE;
}

/*! WRITE
Metodo para escribir en la poscion (Fila,Columna) de un bloque previamente creado.
@param[in] id_block.- identificador del bloque al cual se desea introducir texto y dibujar marco
@param[in] row.- valor de la fila a escribir
@param[in] column.- valor de la columna a escribir
@param[in] parameter.- valor del parametro o titulo de la celda
@param[in] parameter.- valor del parametro de valor de la celda
*/
int C_PDF::Write(int id_block, int row, int column, char *parameter, char *value)
{  int ErrLog;


	if (id_block >= block.size())
		return ELOG(charEPDF_ROWERROR ,EPDF_ROWERROR);

	ErrLog = block[id_block]->Write(row, column, parameter, value);
	if (ErrLog != 0)
		return  EPDF_NONE;
   else return ErrLog;
}



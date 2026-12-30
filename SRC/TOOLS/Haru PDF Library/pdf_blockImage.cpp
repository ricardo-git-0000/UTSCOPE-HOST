#include "hpdf.h"
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <time.h>
#include <jpeg.hpp>
#include <setjmp.h>
#include <iostream>
#include <vector>
#include "pdf_blockImage.h"
#include "pdf_err.h"
#include "log.h"

using namespace std;


C_BlockImage::C_BlockImage (HPDF_Doc  handle_pdf,
							HPDF_Page handle_page,
							int font_size,
							int offsetPage,
							bool fit,
							AnsiString title)
{
	this->handle_pdf = handle_pdf;
	this->handle_page = handle_page;
	FileImage.clear();
	TotalWidth.clear();
	TotalHeight.clear();

	justify = fit ; /* con esto disitnto entre justificar o no las imagenes */
	TitleBlock = title;
	offset = offsetPage;
	font_size  = font_size;

}

int C_BlockImage::AddImage(AnsiString ImageFile, AnsiString Caption)
{/* aqui coloco en mi vector el nombre de las imagenes y sus vales de alto y ancho.*/
 HPDF_Image handle_image;

	FileImage.push_back(ImageFile);
	CaptionImage.push_back(Caption);

	if ( FileExists(ImageFile) )
	{
		if ((handle_image = HPDF_LoadJpegImageFromFile (handle_pdf, ImageFile.c_str())) != NULL)
		{
			TotalWidth.push_back( (HPDF_Image_GetWidth (handle_image)) );
			TotalHeight.push_back( (HPDF_Image_GetHeight (handle_image)) );
			return EPDF_NONE;
		}
	}
	else
	{
		TotalWidth.push_back( 1 );
		TotalHeight.push_back( 1 );
		return EPDF_NOTIMAGE;
	}
   return EPDF_NONE;
}

/*! DrawImageBlock

*/

int C_BlockImage::DrawImageBlock( )
{
	int i, Justificar1, Justificar2, RetornoError, x, y, ErrLog, OffsetTitulo;
	int posicionEscrituraX, posicionEscrituraY, PosCentro ;
	int TotalImages = FileImage.size();
	int TotalWidthSize=0;
	int TotalHeightSize=0;
	HPDF_Font handle_font;

	OffsetTitulo = offset;
   //	offset -= OffsetTitulo;

	for (i = 0; i < TotalImages; i++)
	{
		TotalWidthSize += TotalWidth[i];
	}
	for (i = 0; i < TotalImages; i++)
	{
		if (TotalHeight[i]>TotalHeightSize)
			TotalHeightSize= TotalHeight[i];
	}


/* Primero justifico a lo ancho todas las imagenes introducidas */
	if ( TotalWidthSize > ( HPDF_Page_GetWidth(handle_page)- 80) )
	{
		Justificar1 = 100 - ( 100*((TotalWidthSize - (HPDF_Page_GetWidth(handle_page)-80) )/ TotalWidthSize));
		for (i = 0; i < TotalImages; i++)
		{
			TotalWidth[i] = ((TotalWidth[i] *(Justificar1))/100);
			TotalHeight[i] =  ((TotalHeight[i] *(Justificar1))/100);
		}
	}

//	TotalHeightSize=TotalHeight[0];
	TotalHeightSize=0;
	for (i = 0; i < TotalImages; i++)
	{
		if (TotalHeight[i]>TotalHeightSize)
			TotalHeightSize= TotalHeight[i];
	}

	if (justify)
	{
		if (TotalHeightSize > (OffsetTitulo-60) )
		{
			Justificar2 = 100 - (100*((float)( ((float)TotalHeightSize - ((float)OffsetTitulo-60) ) / (float)TotalHeightSize)));
			for (i = 0; i < TotalImages; i++)
			{
				TotalWidth[i] = (TotalWidth[i] *(Justificar2)/100);
				TotalHeight[i] =  (TotalHeight[i] *(Justificar2)/100);
			}
		}

		TotalHeightSize=0;
		for (i = 0; i < TotalImages; i++)
		{
			if (TotalHeight[i]>TotalHeightSize)
				TotalHeightSize= TotalHeight[i];
		}
	}
	TotalWidthSize =0;
	for (i = 0; i < TotalImages; i++)
	{
		TotalWidthSize += TotalWidth[i];
	}
	// *********  Seccion para centrar imagenes *********
	PosCentro= (HPDF_Page_GetWidth(handle_page) /2) - (TotalWidthSize/2);
	x = PosCentro ;
	// ******************************************************

	y = OffsetTitulo-TotalHeightSize-18;
	handle_destination = HPDF_Page_CreateDestination (handle_page);
	HPDF_Destination_SetXYZ (handle_destination, x, y, 1);
	HPDF_SetOpenAction(handle_pdf, handle_destination);
	HPDF_Page_SetFontAndSize (handle_page, HPDF_GetFont (handle_pdf, "Helvetica-Bold", "ISO8859-9"), 12); /*NULL sin soporte español, "ISO8859-2" con soporte español*/

	for (i = 0; i < TotalImages; i++)
	{
		if ( FileExists(FileImage[i]) )
		{
		/* ------------ SECCION PARA ESCRIBIR EL Título del Bloque Imagen ------------ */
			ErrLog= HPDF_Page_BeginText (handle_page);
			HPDF_Page_SetFontAndSize (handle_page, HPDF_GetFont(handle_pdf, "Helvetica", "ISO8859-9"), 8);
			posicionEscrituraX = x+(TotalWidth[i]/2);
			posicionEscrituraY = OffsetTitulo-15; //quitar el offset
			HPDF_Page_MoveTextPos(handle_page,posicionEscrituraX,posicionEscrituraY);
			if (CaptionImage[i]==NULL)
			{
			  CaptionImage[i]=" ";
			}
			HPDF_Page_ShowText (handle_page, CaptionImage[i].c_str());
			HPDF_Page_EndText (handle_page);
		/* --------------------------------------------------------------------------- */


			if ((handle_image = HPDF_LoadJpegImageFromFile (handle_pdf, FileImage[i].c_str())) != NULL)
			{	/* Draw image to the canvas. */
				RetornoError=HPDF_Page_DrawImage(handle_page,
												 handle_image,
												 x,
												 y,
												 TotalWidth[i] ,
												 TotalHeight[i]);
				if  (RetornoError!=0)
					return RLOG(RetornoError);


			}
		}
		x+= TotalWidth[i]+1;
	}
	offset = y -15 ;
/* ------------ SECCION PARA ESCRIBIR EL Título del Bloque Imagen ------------ */
	ErrLog= HPDF_Page_BeginText (handle_page);
//	handle_font = HPDF_GetFont(handle_pdf, "Helvetica-Bold", "ISO8859-9"); /* Con soporte español*/
	HPDF_Page_SetFontAndSize (handle_page, HPDF_GetFont(handle_pdf, "Helvetica-Bold", "ISO8859-9"), 12);
	posicionEscrituraX = 42;
	posicionEscrituraY = OffsetTitulo; //quitar el offset
	HPDF_Page_MoveTextPos(handle_page,posicionEscrituraX,posicionEscrituraY);
	HPDF_Page_ShowText (handle_page, TitleBlock.c_str());
	HPDF_Page_EndText (handle_page);
/* --------------------------------------------------------------------------- */
   return EPDF_NONE;
}

int C_BlockImage::CheckDrawImageBlock( )
{
	return   (offset+ TotalHeight[0]);
}


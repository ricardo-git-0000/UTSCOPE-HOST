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
#include "pdf_block.h"
#include "pdf_err.h"
#include "log.h"

using namespace std;

// -----------------------------------------------------------------------------
/** ! C_Block
Constructor del bloque a construir que tendra un tamaño segun el numero de filas del mismo

@param[in] handle_pdf.- identificador del texto en pdf
@param[in] handle_page.- identificador de la pagina pdf
@param[in] font_size.- tamaño de la fuente
@param[in] page_left_limit.- margen izquierdo
@param[in] page_right_limit.- margen derecho
@param[in] page_top_limit.- margen superior
@param[in] page_bottom_limit.- maregen inferior
@param[in] page_border_width.- ancho de la zona de escritura
@param[in] page_border_height.- alto de la zona de escitura
@param[in] rows.- numero de filas del bloque
@param[in] columns.- Numero de columnas del bloque
@param[in]  tittle.- titulo del bloque
*/
// -----------------------------------------------------------------------------
C_Block::C_Block (	HPDF_Doc  handle_pdf,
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
					char *tittle)
{
	this->handle_pdf = handle_pdf;
	HPDF_Font handle_font;
	this->handle_page = handle_page;
	this->font_size = font_size;
	this->page_left_limit = page_left_limit;
	this->page_right_limit = page_right_limit;
	this->page_top_limit = page_top_limit;
	this->page_bottom_limit = page_bottom_limit;
	this->page_border_width = page_border_width;
	this->page_border_height = page_border_height;

	const altoCelda = 24;//30;
	const offset_text = 1;//3;

	int posi_celdasVar,posi_celdas,posY_celdas, posicionEscrituraX, posicionEscrituraY, i,j,ErrLog, offset_X, resto;

	indexX.clear();
	indexY.clear();
/* SECCION PARA ESCRIBIR EL Título del Bloque */
	ErrLog= HPDF_Page_BeginText (handle_page);
//	handle_font = HPDF_GetFont(handle_pdf, "Helvetica-Bold", NULL);    /* Sin soporte español*/
	handle_font = HPDF_GetFont(handle_pdf, "Helvetica-Bold", "ISO8859-9"); /* Con soporte español*/
	HPDF_Page_SetFontAndSize (handle_page, handle_font, font_size);
	posicionEscrituraX = page_left_limit+ 2*offset_text;
	posicionEscrituraY = page_border_height;//-(altoCelda/2); //quitar el offset
	HPDF_Page_MoveTextPos(handle_page,posicionEscrituraX,posicionEscrituraY);
	HPDF_Page_ShowText (handle_page, tittle);
	HPDF_Page_EndText (handle_page);
/* PARA CREAR LOS INDICES */

	if   ((rows > 0) && (columns > 0))
	{
		resto = page_border_width % columns;
		if (resto>0)
		{
			  offset_X= resto;
		}

		posi_celdas = (page_border_width/columns);
		posi_celdasVar = page_left_limit;// posi_celdas; /* Posicion variable   */
		posY_celdas = posicionEscrituraY - altoCelda - 2*offset_text;//3*offset_text; /*valor del largo de la celda */

		for (i=0;i<rows;i++)
		{
			for(j=0;j<columns;j++)
			{
				indexX.push_back(posi_celdasVar);
				indexY.push_back(posY_celdas);
				posi_celdasVar=posi_celdas+posi_celdasVar;
			}
			posi_celdasVar=page_left_limit;
			posY_celdas=posY_celdas-altoCelda;
		}
	}
	else
	{
	 posY_celdas = posicionEscrituraY - altoCelda;//3*offset_text;
	}
	offset = posY_celdas + altoCelda - 15 ;
}
/*! WRITE
Metodo para la escritura y pintura de la celda dentro de un bloque

@param[in] row.- fila a pintar y a escribir
@param[in] column.- columna a pintar y a escribir
@param[in] parameter.- titulo del parametro
@param[in] value.- valor del parametro
@return un codigo de error

 */
int C_Block::Write(int row, int column, char *parameter, char *value)
{
	const font_size = 8;//12;
	const offset_text = 2;//3;
	const sizeHeightCell = 20;//30;

	int XcoorStart, YcoorStart, XcoorEnd, YcoorEnd, posicion, NearEnd;
	int ncolumns, nfilas, Text_size, Tam_Str;
	char valueToPrint[255];

	if (indexX.size()>1)
	{
		XcoorEnd = 	indexX[1] - indexX[0];
	}
	if (indexX.size()==1)
	{
		XcoorEnd = 	page_border_width;
	}
	ncolumns = (page_border_width/XcoorEnd);
	nfilas = indexX.size()/ ncolumns ;
	/*
	Controlamos que el número de filas y columnas introducidas esten dentro del rango del bloque
	*/
	if ((ncolumns>=column) && (nfilas>=row))
	{
		posicion= (ncolumns*(row-1))+(column-1);
		XcoorStart = indexX[posicion];
		YcoorStart = indexY[posicion];//offset;
		YcoorEnd = sizeHeightCell;

		/*
		Para el tamaño actual de letras, los pixels en "X", ocupan un tamaño de 8.5
		por lo tanto hay que controlar el numero de caracteres por celdas
		*/
		Tam_Str= ((XcoorEnd/7));
		Text_size= strlen(value) - Tam_Str ;

		if (Text_size>0)
		{
			strncpy(valueToPrint,value,Tam_Str);
        	valueToPrint[Tam_Str]=46;
			valueToPrint[Tam_Str+1]='\0';
		}
		else
		{
			strcpy(valueToPrint,value);
        }



		/* PARAMETER */
		HPDF_Page_BeginText (handle_page);
		handle_font = HPDF_GetFont (handle_pdf, "Helvetica-Bold", "ISO8859-9");    /*NULL sin soporte español, "ISO8859-3" con soporte español*/
		HPDF_Page_SetFontAndSize (handle_page, handle_font, font_size);
		HPDF_Page_MoveTextPos (handle_page, XcoorStart + offset_text, YcoorStart + sizeHeightCell - font_size);
		HPDF_Page_ShowText (handle_page, parameter);
		HPDF_Page_EndText (handle_page);

		/* VALUE */
		HPDF_Page_BeginText (handle_page);
		handle_font = HPDF_GetFont (handle_pdf, "Helvetica", "ISO8859-9");  /*NULL sin soporte español, "ISO8859-3" con soporte español*/
		HPDF_Page_SetFontAndSize (handle_page, handle_font, (font_size-1));
		//HPDF_Page_MoveTextPos (handle_page, valorX_inicial + offset_text, valorY_inicial + 3);
		HPDF_Page_MoveTextPos (handle_page, XcoorStart + offset_text, YcoorStart + sizeHeightCell - 2*font_size);//2*font_size);
		HPDF_Page_ShowText (handle_page, valueToPrint);
		HPDF_Page_EndText (handle_page);

		NearEnd = HPDF_Page_GetWidth(handle_page) - page_right_limit;

		if ((NearEnd - (XcoorEnd + XcoorStart))< 10 )
		{
				   XcoorEnd =   XcoorEnd + (NearEnd - (XcoorEnd + XcoorStart));
		}

		Paint(XcoorStart, YcoorStart, XcoorEnd, YcoorEnd);
		return EPDF_NONE;
	}
	if (ncolumns<=column)
	{
		return ELOG(charEPDF_CELLERROR,EPDF_CELLERROR);
	}

	if (nfilas<=row)
	{
		return ELOG(charEPDF_ROWERROR ,EPDF_ROWERROR);
	}

	return EPDF_NONE;
}

/*! PAINT
Metodo que pinta una celda segun la fila y columna utilizada
@param[in] valorX_inicial.- valor de la posicion inferior izquierda en X de la celda
@param[in] valorY_inicial.- valor de la posicion inferior izquierda en Y de la celda
@param[in] sizeWidthCell.- valor del ancho de la celda.
@param[in] sizeHeightCell.- valor del alto de la celda.
@return un codigo de error
*/
int C_Block::Paint(int valorX_inicial,
					int valorY_inicial,
				   int sizeWidthCell,
				   int sizeHeightCell)
{
/* Pinto y Valdemoro  */
	HPDF_Page_SetLineWidth (handle_page, 0.5);
	HPDF_Page_Rectangle( handle_page,
						 valorX_inicial,
						 valorY_inicial,
						 sizeWidthCell,
						 sizeHeightCell);
	HPDF_Page_Stroke (handle_page);

	return	EPDF_NONE;
}



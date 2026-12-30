#ifndef pdf_errH
#define pdf_errH

#define pdf_offset -1000

#define EPDF_NONE               	0

#define EPDF_NOLOGO	         			(pdf_offset - 1)
#define charEPDF_NOLOGO    				"Error: Input Logo Not Found"

#define EPDF_NOIMAGE 	        		(pdf_offset - 2)
#define charEPDF_NOIMAGE    			"Error: Input Image Not Found"

#define EPDF_ERRORIMAGE 	        	(pdf_offset - 3)
#define charEPDF_ERRORIMAGE    			"Error: Load Image Error"

#define EPDF_PAGERECTANGLE 	        	(pdf_offset - 4)
#define charEPDF_PAGERECTANGLE    		"Error: Rectangle Draw Error in Handle Page"

#define EPDF_CELLERROR 	        		(pdf_offset - 5)
#define charEPDF_CELLERROR    			"Error: Invalid Position Error "

#define EPDF_ROWERROR 	        		(pdf_offset - 6)
#define charEPDF_ROWERROR    			"Error: Invalid Row Position "

#define EPDF_BLOCKERROR	        		(pdf_offset - 7)
#define charEPDF_BLOCKERROR    			"Error: Invalid Block Id "

#define EPDF_ERRORCREATEPDF 	        (pdf_offset - 10)
#define charEPDF_ERRORCREATEPDF    		"Error: PDF Crate Error"

#define EPDF_ERROTCREATEPDFfree 	    (pdf_offset - 11)
#define charEPDF_ERROTCREATEPDFfree    	"Error: PDF Free Create Error"

#define EPDF_SAVEPDF 	        		(pdf_offset - 12)
#define charEPDF_SAVEPDF	    		"Error: The application can't write to the PDF file"

#define EPDF_SAVEPDF_OpenedFile 	        		(pdf_offset - 13)
#define charEPDF_SAVEPDF_OpenedFile	    		"Error: The file application can't write to the PDF file because the current PDF file is Open"

#define EPDF_SAVEPAMETER 				(pdf_offset -14)
#define charEPDF_SAVEPAMETER			"Error: Check the Save File"

#define EPDF_LOADPAMETER 				(pdf_offset -15)
#define charEPDF_LOADPAMETER			"Error: Check the Load File"


#define EPDF_LOADFError 				(pdf_offset -16)
#define charEPDF_LOADFError				"Error: Corrupted File or Incorrect Version"

#define EPDF_LOADPError 				(pdf_offset -17)
#define charEPDF_LOADPError			    "Error: Corrupted File"

#define EPDF_LOADPidError 				(pdf_offset -18)
#define charEPDF_LOADPidError			 "Error: Corrupted File, id Parameter"

#define EPDF_LOADPidsError 				(pdf_offset -19)
#define charEPDF_LOADPidsError			"Error: Corrupted File, Parameter"

#define EPDF_LOADPidvError 				(pdf_offset -20)
#define charEPDF_LOADPidvError			"Error: Corrupted File, Value"

#define EPDF_ChannelNumber 				(pdf_offset - 21)
#define charEPDF_ChannelNumber			"Error: Invalid number of the channels"

#define EPDF_IDUserBlock 				(pdf_offset - 22)
#define charEPDF_IDUserBlock			"Error: Invalid number of the 'User Block'"

#define EPDF_Range 				(pdf_offset - 23)
#define charEPDF_Range			"Error: Invalid value of the parameter, out of the range"

#define EPDF_BLOCKIMAGEERROR 				(pdf_offset - 24)
#define charEPDF_BLOCKIMAGEERROR			"Error: Invalid 'id' of the image block"

#define EPDF_NOTIMAGE 				(pdf_offset - 25)
#define charEPDF_NOTIMAGE			"Error: The image can´t be opened"


#endif


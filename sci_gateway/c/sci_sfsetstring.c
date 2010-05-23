// ====================================================================
// Copyright DIGITEO 2010 - Allan CORNET
// ====================================================================
#include <stdlib.h>
#include <sndfile.h>
#include "stack-c.h" 
#include "api_scilab.h"
#include "Scierror.h"
#include "localization.h"
#include "MALLOC.h"
/* ==================================================================== */
#define STR_TITLE       "title"
#define STR_COPYRIGHT   "copyright"
#define STR_SOFTWARE    "software"
#define STR_ARTIST      "artist"
#define STR_COMMENT     "comment"
#define STR_DATE        "date"
#define STR_ALBUM       "album"
#define STR_LICENSE     "license"

static int strTypeToInt(char *strType);
/* ==================================================================== */
int sci_sfsetstring(char *fname)
{
	SciErr sciErr;
  char *filename;
	int *piAddressVarOne = NULL;
  CheckRhs(2, 5);
  CheckLhs(0, 1);

  sciErr = getVarAddressFromPosition(pvApiCtx, 1, &piAddressVarOne);
  if(sciErr.iErr)
  {
      printError(&sciErr, 0);
      return 0;
  }

  if ( !isStringType(pvApiCtx, piAddressVarOne) )
  {
      Scierror(999, _("%s: Wrong type for input argument #%d: A string expected.\n"), fname, 1);
      return 0;
  }

  if ( getAllocatedSingleString(pvApiCtx, piAddressVarOne, &filename) )
  {
      Scierror(999, _("%s: Wrong size for input argument #%d: A string expected.\n"), fname, 1);
      return 0;
  }
    
	return 0;
}
/* ==================================================================== */
static int strTypeToInt(char *strType)
{
  if (strType == NULL) return -1;
  	
  if (strcmp(strType, STR_TITLE) == 0) return SF_STR_TITLE;
  if (strcmp(strType, STR_COPYRIGHT) == 0) return SF_STR_COPYRIGHT;
  if (strcmp(strType, STR_SOFTWARE) == 0) return SF_STR_SOFTWARE;
  if (strcmp(strType, STR_ARTIST) == 0) return SF_STR_ARTIST;
  if (strcmp(strType, STR_COMMENT) == 0) return SF_STR_COMMENT;
  if (strcmp(strType, STR_DATE) == 0) return SF_STR_DATE;
  if (strcmp(strType, STR_ALBUM) == 0) return SF_STR_ALBUM;
  if (strcmp(strType, STR_LICENSE) == 0) return SF_STR_LICENSE;

  return -1;
}
/* ==================================================================== */

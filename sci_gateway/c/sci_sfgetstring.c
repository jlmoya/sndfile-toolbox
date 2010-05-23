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
/* ==================================================================== */
static int strTypeToInt(char *strType);
/* ==================================================================== */
int sci_sfgetstring(char *fname)
{
  SciErr sciErr;

  int *piAddressVarOne = NULL;
  char *filename = NULL;

  CheckRhs(1, 2);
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

  if (Rhs == 1)
  {
      SNDFILE * file = NULL;
      SF_INFO sfinfo ;

      memset (&sfinfo, 0, sizeof (sfinfo)) ;
      file = sf_open (filename, SFM_READ, &sfinfo);

      if (file)
      {
        int iInfo = 0;
        int i = 0;
        int nbEmpty = 0;
        SNDFILE * file = NULL;
        SF_INFO sfinfo ;

        char **InfoStrings = (char **)malloc(sizeof(char*) * (SF_STR_LICENSE));
        if (InfoStrings == NULL) 
        {
          if (filename)
          {
            freeAllocatedSingleString(filename);
            filename = NULL;
          }
          
          Scierror(999,_("%s: error memory allocation"), fname);
          return 0;
        }

        memset (&sfinfo, 0, sizeof (sfinfo)) ;
        file = sf_open (filename, SFM_READ, &sfinfo);
        if (file == NULL)
        {
          Scierror(999,_("%s: could not open file %s : %s"), fname, filename, sf_strerror (NULL));
          if (filename)
          {
            freeAllocatedSingleString(filename);
            filename = NULL;
          }
          return 0;
        }
        
        i = 0;
        nbEmpty = 0;
        for (iInfo = SF_STR_TITLE; iInfo <= SF_STR_LICENSE; iInfo++)
        {
          char *field = sf_get_string(file, iInfo);
          if (field)
          {
            InfoStrings[i] = strdup(field);
          }
          else
          {
            InfoStrings[i] = strdup("");
            nbEmpty++;
          }
          i++;
        }
        
        if (nbEmpty == i)
        {
          createEmptyMatrix(pvApiCtx, Rhs + 1);
        }
        else
        {
          
        }
      }
      else
      {
        Scierror(999,_("%s: could not open file %s : %s"), fname, filename, sf_strerror (NULL));
        if (filename)
        {
          freeAllocatedSingleString(filename);
          filename = NULL;
        }
      }
  }
  else /* Rhs == 2 */
  {
    int *piAddressVarTwo = NULL;
    char *strType = NULL;
    int typeStr = -1;

    sciErr = getVarAddressFromPosition(pvApiCtx, 2, &piAddressVarTwo);
    if(sciErr.iErr)
    {
      printError(&sciErr, 0);
      return 0;
    }

    if ( !isStringType(pvApiCtx, piAddressVarTwo) )
    {
      Scierror(999, _("%s: Wrong type for input argument #%d: A string expected.\n"), fname, 2);
      return 0;
    }

    if ( getAllocatedSingleString(pvApiCtx, piAddressVarTwo, &strType) )
    {
      Scierror(999, _("%s: Wrong size for input argument #%d: A string expected.\n"), fname, 2);
      return 0;
    }
    
    typeStr = strTypeToInt(strType);
    if (strType)
    {
       freeAllocatedSingleString(strType);
       strType = NULL;
    }
    
    if (typeStr != -1)
    {
      SNDFILE * file = NULL;
      SF_INFO sfinfo ;

      memset (&sfinfo, 0, sizeof (sfinfo)) ;
      file = sf_open (filename, SFM_READ, &sfinfo);

      if (file)
      {
        char *dataString = sf_get_string(file, typeStr);

        if (filename)
        {
          freeAllocatedSingleString(filename);
          filename = NULL;
        }
        sf_close (file);
        if (dataString)
        {
          createSingleString(pvApiCtx, Rhs + 1, dataString);
        }
        else
        {
          createEmptyMatrix(pvApiCtx, Rhs + 1);
        }
        
        LhsVar(1) = Rhs + 1;
        PutLhsVar();
      }
      else
      {
        Scierror(999,_("%s: could not open file %s : %s"), fname, filename, sf_strerror (NULL));
        if (filename)
        {
          freeAllocatedSingleString(filename);
          filename = NULL;
        }
      }
    }
    else
    {
      Scierror(999, _("%s: Wrong value for input argument #%d: A string expected.\n"), fname, 2);
    }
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

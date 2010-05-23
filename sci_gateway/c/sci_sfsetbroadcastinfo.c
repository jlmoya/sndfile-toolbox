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
#include "BOOL.h"
// ====================================================================
int sci_sfsetbroadcastinfo(char *fname)
{
	LhsVar(1) = 0;
	PutLhsVar();
	return 0;
}
// ====================================================================

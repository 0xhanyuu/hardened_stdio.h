#include "hardened_stdio.h"
#include <stdlib.h>

extern int FAIL_TYPE;

void nullptrerr()
{
	switch(FAIL_TYPE)
	{
		case 0:
		hprintf("!! WARNING !! NULL ptr used as argument\n");
		break;

		case 1:
		hprintf("!! ERROR !! NULL ptr used as argument\n");
		abort();
		break;

		default:
		hprintf("!! ERROR !! FAIL_TYPE misconfigured\n");
		break;
	}
	return;
}

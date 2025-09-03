#include "hardened_stdio.h"
#include <stdlib.h>

extern int FAIL_TYPE;

void w_fncall()
{
        hprintf("%s", "hprintf() ");
}

void nullptrerr()
{
	switch(FAIL_TYPE)
	{
		case 0:
                w_fncall();
		hprintf("!! WARNING !! NULL ptr used as argument\n");
		break;

		case 1:
                w_fncall();
		hprintf("!! ERROR !! NULL ptr used as argument\n");
		abort();
		break;

		default:
                w_fncall();
		hprintf("!! ERROR !! FAIL_TYPE misconfigured\n");
		break;
	}
	return;
}

void progargerr()
{
	switch(FAIL_TYPE)
	{
		case 0:
                w_fncall();
		hprintf("!! WARNING !! program argument used as argument\n");
		break;

		case 1:
                w_fncall();
		hprintf("!! ERROR !! program argument used as argument\n");
		abort();
		break;

		default:
                w_fncall();
		hprintf("!! ERROR !! FAIL_TYPE misconfigured\n");
		break;
	}
	return;
}

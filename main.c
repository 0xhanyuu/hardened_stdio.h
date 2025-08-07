#include "hardened_stdio.h"
#include <stdlib.h>

// 0 = permissive
// 1 = crash
int FAIL_TYPE = 1;

int main()
{
	int hprintf_retv = 0;

	/* Test cases that should pass. */
	
	hprintf_retv = hprintf("%%c\\n = %c\n", 'a');
	hprintf("hprintf() retv %%d\\n\\n = %d\n\n", hprintf_retv);

	hprintf_retv = hprintf("%%s\\n = %s\n", "Hello, World!");
	hprintf("hprintf() retv %%d\\n\\n = %d\n\n", hprintf_retv);

	/* Test cases that should fail and throw corresponding errors. */

	hprintf("call hprintf('%%s\\n', NULL): \n");
	hprintf_retv = hprintf("%s\n", NULL);

	return 0;
}

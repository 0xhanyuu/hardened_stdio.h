#include <stdarg.h>
#include <unistd.h> // POSIX
#include <stdlib.h>
#include <string.h>
#include "hprintf_err.h"

extern int FAIL_TYPE;

void zeromem(void * ptr, size_t ptr_sz)
{
	memset(ptr, 0x00, ptr_sz);
}

int hputchar(int ch)
{
	unsigned long cch = (char)ch;
	// ssize_t write(int fd, const void buf[.count], size_t count);
	write(1, &cch, 1);
	return (unsigned char)cch;
}

int hprintf(const char *format, ...)
{
	// Number of characters written.
	int cwrite = 0;

	// Account for a variable number of fn args.
	va_list args;
	va_start(args, format);

        // Iterate over arguments and see if program arguments are being passed.
        unsigned long tmpindex = 0;

        char * strarg;
        while ((strarg = va_arg(args, char *)) != NULL)
        {
                if (strstr(&format[tmpindex], "argv") != NULL) { progargerr(); }
                tmpindex = tmpindex + 1;
        }

        // Re-initialize the arguments.
        va_start(args, format);

	for (int i = 0; format[i] != '\0'; i++ )
	{
		if (format[i] == '%')
		{
			i = i + 1;
			switch(format[i])
			{
			case 'c':
				hputchar(va_arg(args, int));
				cwrite = cwrite + 1;
			break;

			case 'd':
				int d = va_arg(args, int);
				int radix = 10;
				int buf[11]; int index = 0;

				if (d == 0)
				{ hputchar('0'); cwrite = cwrite + 1; break; }

				unsigned int u_d;
				if (d < 0)
				{
					hputchar('-');
					cwrite = cwrite + 1;
					u_d = (unsigned)(-(long)d);
				}
				else { u_d = d; }

				while (u_d != 0)
				{
					// Assign digit to an index.
					int digit = (u_d % radix);
					buf[index] = digit;
					// Change values accordingly.
					u_d = (u_d - (u_d % radix));
					u_d = u_d / 10;
					index = index + 1;
				}

				while (index != 0)
				{
					index = index - 1;
					hputchar((buf[index] + '0'));
					cwrite = cwrite + 1;
				}
			break;

			case 'n':
				// void * val = va_arg(args, void *);
			break;

			case 's':
				char * str = va_arg(args, char *);

				if ( str == NULL ) { nullptrerr(); }

                                // Implementation:
				while (*str != '\x0')
				{
					hputchar(*str);
					cwrite = cwrite + 1;
					str = str + 1;
				}
			break;

			case '%':
				hputchar('%');
				cwrite = cwrite + 1;
			break;

			default:
			break;
			}
		}
		else
		{
			// If the current character is not recognised as a -
			// format specifier, it should be printed as a -
			// regular character.
			hputchar(format[i]);
			cwrite = cwrite + 1;
		}
	}

	/* switch(FAULT_TYPE)
	{

	} */

	va_end(args);

	return cwrite;
}

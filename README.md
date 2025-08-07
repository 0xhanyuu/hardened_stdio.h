# hardened_stdio.h

A project aiming to implement all of the functions found in `<stdio.h>`, aiming to be more secure by enforcing more warnings or faults that may correspond to common vulnerabilities.

All functions are aimed to be ISO/IEC 9899 compliant, featuring the same functionality and invocation, except with a prefixed 'h' character to explicitly denote the hardened function variant.

## Usage

A global integer, `FAIL_TYPE`, is instantiated in the main source code file, and fetched within these headers as an `extern`, whereby the following set values correspond to the enforcement type of the warnings produced in the usage of the functions:

- 0 = `permissive`

This enforcement type outputs a warning message corresponding to the vulnerability to `stdout`.

- 1 = `enforcing`

This enforcement type treats all warnings as errors and outputs the error message to `stdout`, before immediately calling `abort()`, exiting the program.

## Notes

This project uses **POSIX** headers, and therefore is currently **not** Windows-compliant in its current state.

A Windows implementation may be considered in the future.

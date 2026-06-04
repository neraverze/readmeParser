#include "readmeParser.h"

// Memory allocation for the extern variables 
char* __INPUT_FILE_NAME = NULL;
char* __OUTPUT_FILE_NAME = "output.html";
__uint128_t __INPUT_FILE_LENGTH = 0;


int main(int argc, char **argv) {
	// operating in different modes based upon the flags given
	if (argc <= 1) 
		printError(__NO_ARGUMENTS);
	
	// checking if more arguments provided than maximum allowed
	if (argc > 5)
		printError(__INVALID_FLAG_OPERATION);
	
	// Printing the help dialog box
	if (strcmp(argv[1], "-h") == 0)
		displayHelp();

	// Checking for input flag
	if (strcmp(argv[1], "-i") != 0)
		printError(__INVALID_FLAG_OPERATION);
	
	// Check for the presence of input file name
	if (argc < 3)
		printError(__NO_INPUT_FILE_PROVIDED);

	// Reading the file provided as input
	if (!checkInputFileExists(argv[2]))
		printError(__INPUT_FILE_ACCESS_RESTRICTED);
	else
		__INPUT_FILE_NAME = argv[2];

	// Reading the output flag if provided
	// Check for presence of -o flag
	if (argc > 3) {
		if (strcmp(argv[3], "-o") != 0)
			printError(__INVALID_FLAG_OPERATION);
	} else {
		convert();
		exit(EXIT_SUCCESS);
	}
	
	if (argc < 5)
		printError(__OUTPUT_FILE_NAME_NOT_PROVIDED);

	if (!checkFileType(argv[4], __HTML))
		printError(__OUTPUT_FILE_TYPE_INVALID);
	
	__OUTPUT_FILE_NAME = argv[4];

	convert();
}

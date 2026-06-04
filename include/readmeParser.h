#ifndef READMEPARSER_H
#define READMEPARSER_H

#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <errno.h>
#include <ctype.h>

#define MAX_LEN 1000
#define START_TOKEN "{% start %}"

// ERROR CODES
typedef enum {
	__NO_ARGUMENTS = -1,
	__NO_INPUT_FILE_PROVIDED = -2,
	__INPUT_FILE_ACCESS_RESTRICTED = -3,
	__INVALID_FLAG_OPERATION = -4,
	__OUTPUT_FILE_NAME_NOT_PROVIDED = -5,
	__OUTPUT_FILE_TYPE_INVALID = -6,
	__INPUT_FILE_NAME_LIMIT_EXCEEDED = -7,
	__OUTPUT_FILE_NAME_LIMIT_EXCEEDED = -8,
    __INPUT_FILE_TYPE_INVALID = -9,
    __MEMORY_OVERFLOWED = -10,
	__TEMPLATE_FILE_NOT_FOUND = -11
} __ERROR_CODES;

// EXTENSTION TYPES
typedef enum {
    __TXT = 1,
    __HTML = 2,
    __CSV = 3,
    __MD = 4,
    __INVALID = 5
} __FILE_TYPES;

// Global Constants
extern char* __INPUT_FILE_NAME;
extern char* __OUTPUT_FILE_NAME;
extern char* __TEMPLATE_FILE_NAME;

extern FILE* outputFile;
extern __uint128_t __OUTPUT_FILE_LENGTH;

// Holds the file data that is given as input
extern char** __CURRENT_FILE;

// Holds the file data for the template to know exactly where to start editing
typedef struct {
	char** data;
	__uint128_t stop;
	__uint128_t length;
} fileData;

// holds the template file data
extern fileData __TEMPLATE_FILE;

// Holds the total line count of the input file
extern __uint128_t __INPUT_FILE_LENGTH;

// function prototypes
void convert();
void printError(__ERROR_CODES);
void displayHelp();

// Helper String Manipulation functions
int strip(char**);
int countHashes(char *);
void encounterHashes(int, int);
int firstOccurences(char*, char, int);
int encounterCodeSnippets(int);
int encounterLists(int);

// functions declared in files.c
int checkInputFileExists(char *file);
int checkFileType(char *file, __FILE_TYPES type);
__FILE_TYPES fileType(char *file);
__FILE_TYPES extensionType(char *location);
char* positionOfExtension(char *name);
void printLoadedFile(char**, __uint128_t);

// Functions related to the loading of the files
void loadInputFile();
void unloadInputFile();
void loadTemplateFile();
void unloadTemplateFile();
void loadOutputFile();
void closeOutputFile();


#endif
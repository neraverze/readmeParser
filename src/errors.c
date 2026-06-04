#include "readmeParser.h"

void printError(__ERROR_CODES code) {
    switch (code) {
        case -1:
            fprintf(stderr, "No arguments provided.\n");
            break;
        case -2:
            fprintf(stderr, "No input file provided to work upon.\n");
            break;
        case -3:
            fprintf(stderr, "Unable to open input file provided or file not found\n");
            break;
        case -4:
            fprintf(stderr, "Invalid Flag provided. Please refer to docs using -h\n");
            break;
        case -5:
            fprintf(stderr, "Output File name not provided.\n");
            break;
        case -6:
            fprintf(stderr, "Output file type is of invalid type.\n");
            break;
        case -7:
            fprintf(stderr, "Input File Name Limit Exceeded. Shorten the name\n");
            break;
        case -8:
            fprintf(stderr, "Output File Name Limit Exceeded. Please shorten it\n");
            break;
        case -9:
            fprintf(stderr, "Input File type is invalid. Give a .txt, .csv or .md files.\n");
            break;
        case __MEMORY_OVERFLOWED:
            fprintf(stderr, "Not enough memory left\n");
            printf("Error: %s\n", strerror(errno));
            break;
        case __TEMPLATE_FILE_NOT_FOUND:
            fprintf(stderr, "No template file present at static/template.html.\n");
            break;
    }

    exit(EXIT_FAILURE);
}

void displayHelp() {
    printf("Welcome to help.\n");
    printf("Example usage: readmeParser -i input.txt -o output.html\n");
    printf("readmeParser -h\n");
    printf("readmeParser -i input.txt\n");

    exit(EXIT_SUCCESS);
}
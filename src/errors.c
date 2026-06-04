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


int strip(char **buffer) {
    int len = strlen(*buffer);

    // Trimming front white spaces
    int frontIndex = 0;
    for (int i = 0; i < len; i++) {
        if ((*buffer)[i] == ' ') {
            frontIndex++;
            continue;
        }
        break;
    }

    if (frontIndex > 0) {
        char *ptr = *buffer + frontIndex;
        size_t pos = strlen(ptr) + 1;
        memmove(*buffer, ptr, pos);
    }

    // Trimming the end white spaces
    int backIndex = 0;
    for (int i = len - 1; i >= 0; i--) {
        if ((*buffer)[i] == ' ') {
            backIndex++;
            continue;
        }
        break;
    }

    (*buffer)[strlen(*buffer) - backIndex] = '\0';

    return strlen(*buffer);
}


// Returns the number of first occurences of stick in line
int firstOccurences(char *line, char stick) {
    char c = line[0];
    int i = 0, counter = 0;

    while ((c = line[i++]) != '\0') {
        if (c == stick) {
            counter++;
            continue;
        }
        break;
    }

    return counter;
}
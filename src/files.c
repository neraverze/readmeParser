#include "readmeParser.h"

char** __CURRENT_FILE = NULL;

// Read and store the entire file into a string array
void loadInputFile() {
    FILE *ptr = fopen(__INPUT_FILE_NAME, "r");
    if (!ptr)
        printError(__INPUT_FILE_ACCESS_RESTRICTED);
    
    char *buffer = (char *) malloc(sizeof(char) * MAX_LEN);
    if (!buffer)
        printError(__MEMORY_OVERFLOWED);

    __CURRENT_FILE = (char **) malloc(sizeof(char *) * MAX_LEN);
    if (!__CURRENT_FILE)
        printError(__MEMORY_OVERFLOWED);

    // Reading the file line by line
    while (fgets(buffer, MAX_LEN, ptr) != NULL) {
        buffer[strcspn(buffer, "\n")] = '\0';

        // Storing the line into current file
        __CURRENT_FILE[__INPUT_FILE_LENGTH] = (char *) malloc(sizeof(char) * MAX_LEN);
        strcpy(__CURRENT_FILE[__INPUT_FILE_LENGTH++], buffer);
    }

    free(buffer);
    fclose(ptr);
}

// Unload the file opened
void unloadInputFile() {
    for (int i = 0; i < __INPUT_FILE_LENGTH; i++)
        free(__CURRENT_FILE[i]);
    
    free(__CURRENT_FILE);
}

// For debugging sake
// Prints the loaded file
void printLoadedInputFile() {
    for (int i = 0; i < __INPUT_FILE_LENGTH; i++) {
        printf("%s\n", __CURRENT_FILE[i]);
    }
    printf("Total number of lines: %d\n", __INPUT_FILE_LENGTH);
}


int checkInputFileExists(char *file) {
    // checking the type of file first
    __FILE_TYPES type = fileType(file);
    if (!(type == __TXT || type == __CSV || type == __MD))
        printError(__INPUT_FILE_TYPE_INVALID);
    
    // checking if the file exists on the drive
    FILE *ptr = fopen(file, "r");
    if (ptr == NULL)
        return 0;
    
    fclose(ptr);
    return 1;
}


// checks whether a file is of a specific type or not
int checkFileType(char *file, __FILE_TYPES type) {
    char *location = positionOfExtension(file);
    if (!location) return 0;

    __FILE_TYPES tmp = extensionType(location);
    return (tmp == type);
}


// returns the extension of a file based upon the name
__FILE_TYPES fileType(char *file) {
    char *location = positionOfExtension(file);
    if (!location) return __INVALID;

    return extensionType(location);
}


// Returns the extenstion type based upon the location of . provided
// Uses the enum __FILE_TYPES
__FILE_TYPES extensionType(char *location) {
    char extension[5];

    // geting rid of the .
    location++;
    int i = 0;
    while (*location != '\0') {
        extension[i++] = *location;
        location++;
    }
    extension[i] = '\0';

    // comparing and returning the equivalent file type
    if (strcmp(extension, "txt") == 0) return __TXT;
    if (strcmp(extension, "html") == 0) return __HTML;
    if (strcmp(extension, "csv") == 0) return __CSV;
    if (strcmp(extension, "md") == 0) return __MD;

    return __INVALID;
}

// Returns the last occuring position of .
char* positionOfExtension(char *name) {
    char *location = name;
    char *finalLocation = NULL;
    while (*location != '\0') {
        if (*location == '.')
            finalLocation = location;

        location++;
    }

    return finalLocation;
}
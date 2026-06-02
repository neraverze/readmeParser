#include "readmeParser.h"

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
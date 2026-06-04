#include "readmeParser.h"

char** __CURRENT_FILE = NULL;
char* __TEMPLATE_FILE_NAME = "./static/template.html";
fileData __TEMPLATE_FILE;
FILE *outputFile;
__uint128_t __OUTPUT_FILE_LENGTH;

// Opening the output file and getting the startup data to get written
void loadOutputFile() {
    outputFile = fopen(__OUTPUT_FILE_NAME, "w");
    if (!outputFile) 
        printError(__MEMORY_OVERFLOWED);
    
    // Writting the contents
    for (__uint128_t i = 0; i < __TEMPLATE_FILE.stop; i++)
        fprintf(outputFile, "%s\n", __TEMPLATE_FILE.data[i]);
    __OUTPUT_FILE_LENGTH = __TEMPLATE_FILE.stop;
}

void closeOutputFile() {
    for (__uint128_t i = __TEMPLATE_FILE.stop; i < __TEMPLATE_FILE.length; i++)
        fprintf(outputFile, "%s\n", __TEMPLATE_FILE.data[i]);
    
    fclose(outputFile);
}

// Read the template file and load line by line
void loadTemplateFile() {
    __TEMPLATE_FILE.length = 0;

    FILE *ptr = fopen(__TEMPLATE_FILE_NAME, "r");
    if (!ptr) 
        printError(__TEMPLATE_FILE_NOT_FOUND);
    
    char *buffer = (char *) malloc(sizeof(char) * MAX_LEN);
    if (!buffer)
        printError(__MEMORY_OVERFLOWED);

    __TEMPLATE_FILE.data = (char **) malloc(sizeof(char *) * MAX_LEN);
    if (!__TEMPLATE_FILE.data)
        printError(__MEMORY_OVERFLOWED);
    
    while (fgets(buffer, MAX_LEN, ptr) != NULL) {
        buffer[strcspn(buffer, "\n")] = '\0';

        // Removing white spaces and omitting blank lines
        if (!strip(&buffer)) 
            continue;

        // checking for start token
        if (strcmp(buffer, START_TOKEN) == 0) {
            __TEMPLATE_FILE.stop = __TEMPLATE_FILE.length;
            continue;
        }

        __TEMPLATE_FILE.data[__TEMPLATE_FILE.length] = (char*) malloc(sizeof(char) * MAX_LEN);
        if (!__TEMPLATE_FILE.data[__TEMPLATE_FILE.length])
            printError(__MEMORY_OVERFLOWED);
        
        strcpy(__TEMPLATE_FILE.data[__TEMPLATE_FILE.length++], buffer);
    }

    free(buffer);
    fclose(ptr);
}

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

        // Removing white spaces and skip lines that are completely white spaces
        if (!strip(&buffer))
            continue;

        // Storing the line into current file
        __CURRENT_FILE[__INPUT_FILE_LENGTH] = (char *) malloc(sizeof(char) * MAX_LEN);
        strcpy(__CURRENT_FILE[__INPUT_FILE_LENGTH++], buffer);
    }

    free(buffer);
    fclose(ptr);
}

// For debugging sake
// Prints the loaded file
void printLoadedFile(char **data, __uint128_t max_size) {
    for (int i = 0; i < max_size; i++) {
        printf("%s\n", data[i]);
    }
    printf("Total number of lines: %d\n", max_size);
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

void unloadTemplateFile() {
    for (int i = 0; i < __TEMPLATE_FILE.length; i++)
        free(__TEMPLATE_FILE.data[i]);
    
    free(__TEMPLATE_FILE.data);
}

// Unload the file opened
void unloadInputFile() {
    for (int i = 0; i < __INPUT_FILE_LENGTH; i++)
        free(__CURRENT_FILE[i]);
    
    free(__CURRENT_FILE);
}
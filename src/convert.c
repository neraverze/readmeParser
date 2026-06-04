#include "readmeParser.h"

void convert() {
    // loading the files
    loadInputFile();
    loadTemplateFile();
    
    // Opening the output file
    loadOutputFile();

    // Reading the Input File line by line and writting to the output file
    for (__uint128_t i = 0; i < __INPUT_FILE_LENGTH; i++) {
        // Getting the hash count safely constructed
        int hashCount = countHashes(__CURRENT_FILE[i]);
        if (hashCount > 0)
            encounterHashes(hashCount, i);
        
    }

    closeOutputFile();
    unloadTemplateFile();
    unloadInputFile();  
}


// Translates the number of hashes found into html lines
void encounterHashes(int hashCount, int posn) {
    char *line = (char *) malloc(sizeof(char) * MAX_LEN);
    if (!line)
        printError(__MEMORY_OVERFLOWED);
    
    int lineIdx = 4;
    snprintf(line, MAX_LEN, "<h%d>", hashCount);
    char *ptr = __CURRENT_FILE[posn];
    ptr = ptr + hashCount;
    while (*ptr != '\0') {
        line[lineIdx++] = *ptr;
        ptr++;
    }

    // Writting the closing header tag
    line[lineIdx++] = '<';
    line[lineIdx++] = '/';
    line[lineIdx++] = 'h';
    line[lineIdx++] = (char) '0' + hashCount;
    line[lineIdx++] = '>';
    line[lineIdx] = '\0';

    printf("%s\n", line);

    // Writting the line to the output file now
    fprintf(outputFile, "%s\n", line);
    free(line);
}
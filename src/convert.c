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
        int hashCount = firstOccurences(__CURRENT_FILE[i], '#', 6);
        if (hashCount) {
            encounterHashes(hashCount, i);
            continue;
        }
        
        // Handling the code tags
        int backTickCount = firstOccurences(__CURRENT_FILE[i], '`', 3);
        if (backTickCount) {
            i = encounterCodeSnippets(i);
            continue;
        }

        // Handling the ordered lists
        if (strcmp(__CURRENT_FILE[i], "<list>") == 0) {
            i = encounterLists(i);
            continue;
        }

        // Writting the paragraphs by default
        fprintf(outputFile, "<p>\n");
        fprintf(outputFile, "%s\n", __CURRENT_FILE[i]);
        fprintf(outputFile, "</p>\n");
    }

    closeOutputFile();
    unloadTemplateFile();
    unloadInputFile();  
}


// Encountered Lists inside the md
int encounterLists(int posn) {
    // checking for the end Index
    int endIdx = 0;
    for (int i = posn + 1; i < __INPUT_FILE_LENGTH; i++) {
        if (strcmp(__CURRENT_FILE[i], "</list>") == 0)
            endIdx = i;
    }
    if (!endIdx) {
        printf("Syntax Error: Missing </list> closing tag at line %d.\n", posn);
        exit(EXIT_FAILURE);
    }

    // copying the list
    fprintf(outputFile, "<ul>\n");
    for (int i = posn + 1; i < endIdx; i++) {
        char *buffer = __CURRENT_FILE[i] + 2;
        strip(&buffer);
        fprintf(outputFile, "<li>%s</li>\n", buffer);
    }
    
    fprintf(outputFile, "</ul>\n");
    
    return endIdx + 1;
}


// Translates the ``` into code snippets
int encounterCodeSnippets(int posn) {
    // calculating the end of the snippets
    int endIdx = 0;
    for (int i = posn + 1; i < __INPUT_FILE_LENGTH; i++) {
        int backTickCount = firstOccurences(__CURRENT_FILE[i], '`', 3);
        if (backTickCount) {
            endIdx = i;
            break;
        }
    }
    if (!endIdx) {
        printf("Syntax Error: No closing ``` found starting at line %d\n", posn);
        exit(EXIT_FAILURE);
    }

    // Printing the wrapper div for the code snippets default styline
    fprintf(outputFile, "<div class='code'>\n");

    // Printing the remaining content as it is
    for (int i = posn + 1; i < endIdx; i++) {
        fprintf(outputFile, "%s\n", __CURRENT_FILE[i]);
    }

    // Printing the closing tag
    fprintf(outputFile, "</div>\n");

    return endIdx;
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
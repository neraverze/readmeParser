#include "readmeParser.h"

// Counts the number of initial hases present in the current line
// Caps the max value of hashes to 6
int countHashes(char *line) {
    char *ptr = line;
    int count = 0;
    while (*ptr != '\0') {
        if (*ptr == '#') {
            count++;
            ptr++;
            continue;
        }
        break;
    }

    return (count > 6) ? 6 : count;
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
int firstOccurences(char *line, char stick, int maxCap) {
    char c = line[0];
    int i = 0, counter = 0;

    while ((c = line[i++]) != '\0') {
        if (c == stick) {
            counter++;
            continue;
        }
        break;
    }

    if (maxCap)
        return (counter > maxCap) ? maxCap : counter;
        
    return counter;
}
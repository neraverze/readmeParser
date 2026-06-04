#include "readmeParser.h"

void convert() {
    // loading the files
    loadInputFile();
    loadTemplateFile();
    
    // Opening the output file
    loadOutputFile();
    closeOutputFile();

    unloadTemplateFile();
    unloadInputFile();  
}
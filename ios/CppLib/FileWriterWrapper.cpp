#include "FileWriter.h"
#include <string>

extern "C" {
    const char* writeHelloWorldCpp(int counter) {
        std::string result = writeHelloWorld(counter);
        
        // Создаем копию строки для возврата в C
        char* cstr = new char[result.length() + 1];
        strcpy(cstr, result.c_str());
        return cstr;
    }
    
    void freeString(char* str) {
        delete[] str;
    }
}


#include "FileWriter.h"
#include <fstream>
#include <string>
#include <iostream>

std::string writeHelloWorld(int counter) {
    // Получаем путь к документам приложения
    std::string path = "/tmp/hello.txt";
    std::string text = "hello world " + std::to_string(counter);
    
    // Записываем в файл (перезаписываем каждый раз)
    std::ofstream file(path, std::ios::trunc);
    if (file.is_open()) {
        file << text;
        file.close();
        std::cout << "Файл записан: " << text << std::endl;
    } else {
        std::cerr << "Ошибка открытия файла: " << path << std::endl;
    }
    
    return text;
}


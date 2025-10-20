//
//  FileWriter.swift
//  Runner
//
//  Created by Ivan Istomin on 20.10.2025.
//


import Foundation

@objc class FileWriter: NSObject {
    @objc static func incrementCounter(counter: Int) -> String {
        // Временная реализация без C++ для демонстрации
        let text = "hello world \(counter)"
        
        // Записываем в файл
        let filePath = "/tmp/hello.txt"
        do {
            try text.write(toFile: filePath, atomically: true, encoding: .utf8)
            print("✅ Файл записан: \(text)")
        } catch {
            print("❌ Ошибка записи файла: \(error)")
            return "Ошибка записи файла"
        }
        
        // Читаем и возвращаем содержимое файла
        do {
            let fileContent = try String(contentsOfFile: filePath, encoding: .utf8)
            return fileContent
        } catch {
            print("❌ Ошибка чтения файла: \(error)")
            return text
        }
    }
}

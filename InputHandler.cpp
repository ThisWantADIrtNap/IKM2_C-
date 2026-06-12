#include "InputHandler.h"
#include "StackException.h"
#include <iostream>
#include <fstream>
#include <cctype>
#include <chrono>
#include <algorithm>

std::mt19937 InputHandler::rng;

void InputHandler::initRandom() {
    rng.seed(std::chrono::steady_clock::now().time_since_epoch().count());
}

char InputHandler::generateRandomOperand() {
    return 'A' + (rng() % 26);
}

char InputHandler::generateRandomOperator() {
    const char operators[] = {'+', '-', '*', '/'};
    return operators[rng() % 4];
}

std::string InputHandler::buildRandomExpression(int depth, int maxDepth, int& remainingOperands) {
    if (depth >= maxDepth || remainingOperands <= 1) {
        remainingOperands--;
        return std::string(1, generateRandomOperand());
    }
    
    // Решаем, делать ли операцию или терминальный узел
    if (remainingOperands >= 2 && (rng() % 100) < 70) { // 70% шанс создать операцию
        std::string left = buildRandomExpression(depth + 1, maxDepth, remainingOperands);
        std::string right = buildRandomExpression(depth + 1, maxDepth, remainingOperands);
        return left + right + generateRandomOperator();
    } else {
        remainingOperands--;
        return std::string(1, generateRandomOperand());
    }
}

std::string InputHandler::inputFromKeyboard() {
    std::string input;
    bool valid = false;
    
    while (!valid) {
        std::cout << "Введите выражение в постфиксной форме (например, ABC*+DE-/):\n> ";
        std::cout << "ВАЖНО! Операндов должно быть на 1 больше, чем операций.\n> ";
        std::getline(std::cin, input);
        
        // Удаляем пробелы
        std::string cleaned;
        for (char c : input) {
            if (!std::isspace(c)) {
                cleaned += c;
            }
        }
        
        if (cleaned.empty()) {
            std::cout << "Ошибка: Выражение не может быть пустым. Попробуйте снова.\n";
            continue;
        }
        
        // Проверка на допустимые символы
        bool validChars = true;
        for (char c : cleaned) {
            if (!std::isalpha(c) && c != '+' && c != '-' && c != '*' && c != '/') {
                validChars = false;
                break;
            }
        }
        
        if (!validChars) {
            std::cout << "Ошибка: Выражение может содержать только буквы A-Z и операции + - * /\n";
            continue;
        }
        
        return cleaned;
    }
    
    return "";
}

std::string InputHandler::inputRandom() {
    int numOperands;
    
    std::cout << "Введите количество операндов (2-20): ";
    while (!(std::cin >> numOperands) || numOperands < 2 || numOperands > 20) {
        std::cin.clear();
        std::cin.ignore(10000, '\n');
        std::cout << "Ошибка: Введите число от 2 до 20: ";
    }
    std::cin.ignore(10000, '\n');
    
    int remaining = numOperands;
    int maxDepth = std::min(5, numOperands);
    std::string expression = buildRandomExpression(0, maxDepth, remaining);
    
    // Проверяем, что все операнды использованы
    while (remaining > 0) {
        expression = generateRandomOperand() + expression;
        remaining--;
    }
    
    std::cout << "\nСгенерированное выражение: " << expression << "\n";
    return expression;
}

std::string InputHandler::inputFromFile() {
    std::string filename;
    
    std::cout << "Введите имя файла (например, input.txt): ";
    std::getline(std::cin, filename);
    
    std::ifstream file(filename);
    if (!file.is_open()) {
        throw StackException::fileOpen(filename);
    }
    
    std::string line;
    std::getline(file, line);
    file.close();
    
    if (line.empty()) {
        throw StackException::invalidExpression("Файл пуст");
    }
    
    // Удаляем пробелы
    std::string cleaned;
    for (char c : line) {
        if (!std::isspace(c)) {
            cleaned += c;
        }
    }
    
    std::cout << "Загружено из файла \"" << filename << "\": " << cleaned << "\n";
    return cleaned;
}

std::string InputHandler::getInput() {
    std::cout << "\n┌────────────────────────────────────────────────────────────┐\n";
    std::cout << "│                    Выберите способ ввода                   │\n";
    std::cout << "├────────────────────────────────────────────────────────────┤\n";
    std::cout << "│ 1. Ввод с клавиатуры                                       │\n";
    std::cout << "│ 2. Генерация случайного выражения                          │\n";
    std::cout << "│ 3. Загрузка из файла                                       │\n";
    std::cout << "└────────────────────────────────────────────────────────────┘\n";
    std::cout << "Ваш выбор: ";
    
    int choice;
    while (!(std::cin >> choice) || choice < 1 || choice > 3) {
        std::cin.clear();
        std::cin.ignore(10000, '\n');
        std::cout << "Ошибка: Введите число 1, 2 или 3: ";
    }
    std::cin.ignore(10000, '\n');
    
    std::cout << "\n═══════════════════════════ Ввод ═══════════════════════════\n";
    
    switch (choice) {
        case 1:
            return inputFromKeyboard();
        case 2:
            return inputRandom();
        case 3:
            return inputFromFile();
        default:
            return "";
    }
}
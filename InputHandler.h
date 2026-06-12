#ifndef INPUTHANDLER_H
#define INPUTHANDLER_H

#include <string>
#include <random>

// Класс для ввода выражений 3 способами

class InputHandler { 
private:
    static std::mt19937 rng;
    
    // Генерация случайного операнда (буква A-Z)
    static char generateRandomOperand();
    
    // Генерация случайной операции
    static char generateRandomOperator();
    
    // Рекурсивное построение случайного постфиксного выражения
    static std::string buildRandomExpression(int depth, int maxDepth, int& remainingOperands);
    
public:
    // Инициализация генератора случайных чисел
    static void initRandom();
    
    // 1. Ввод с клавиатуры
    static std::string inputFromKeyboard();
    
    // 2. Генерация случайного выражения
    static std::string inputRandom();
    
    // 3. Ввод из файла (пользователь вводит имя файла)
    static std::string inputFromFile();
    
    // Универсальный метод для выбора способа ввода
    static std::string getInput();
};

#endif
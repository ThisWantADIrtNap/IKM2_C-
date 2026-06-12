#ifndef STACKEXCEPTION_H
#define STACKEXCEPTION_H

#include <string>

// Единый класс исключений для обработки ошибок (ошибки обрабатываются на уровне классов)
class StackException {
private:
    std::string message;
    std::string errorType;
    
public:
    StackException(const std::string& type, const std::string& msg);
    
    std::string what() const;
    
    // Попытка извлечь элемент из пустого стека
    static StackException emptyStack();
    
    // Некорректное выражение (не хватает операндов)
    static StackException invalidExpression(const std::string& msg);
    
    // Деление на ноль в выражении
    static StackException divisionByZero();
    
    // Не удалось открыть файл
    static StackException fileOpen(const std::string& filename);
    
    // Неизвестная операция
    static StackException unknownOperation();
};

#endif
#include "StackException.h"

StackException::StackException(const std::string& type, const std::string& msg)
    : errorType(type), message(msg) {}

std::string StackException::what() const {
    return "[" + errorType + "] " + message;
}

StackException StackException::emptyStack() {
    return StackException("EmptyStack", "Ошибка: попытка извлечь элемент из пустого стека");
}

StackException StackException::invalidExpression(const std::string& msg) {
    return StackException("InvalidExpression", "Ошибка в выражении: " + msg);
}

StackException StackException::divisionByZero() {
    return StackException("DivisionByZero", "Ошибка: деление на ноль");
}

StackException StackException::fileOpen(const std::string& filename) {
    return StackException("FileOpen", "Не удалось открыть файл: " + filename);
}

StackException StackException::unknownOperation() {
    return StackException("UnknownOperation", "Неизвестная операция");
}
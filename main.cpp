#include "InputHandler.h"
#include "Functions.h"
#include "StackException.h"
#include <iostream>

void printHeader() {
    std::cout << "\n╔═════════════════════════════════════════════════════════════════════════╗\n";
    std::cout << "║                      Абстрактная вычислительная машина                   ║\n";
    std::cout << "║                                                                          ║\n";
    std::cout << "║                          Постфиксная форма -> код                        ║\n";
    std::cout << "╚══════════════════════════════════════════════════════════════════════════╝\n";
}

void showAbout() {
    std::cout << "\n╔══════════════════════════════ О ПРОГРАММЕ ═══════════════════════════════╗\n";
    std::cout << "║                     Абстрактная вычислительная машина                    ║\n";
    std::cout << "║                                                                          ║\n";
    std::cout << "║   Описание:                                                              ║\n";
    std::cout << "║                                                                          ║\n";
    std::cout << "║   Программа преобразует арифметическое выражение из постфиксной          ║\n";
    std::cout << "║   формы в последовательность инструкций для машины с одним               ║\n";
    std::cout << "║   регистром. Результат вычисления должен оставаться в регистре,          ║\n";
    std::cout << "║   разрешается использовать обозначения Tn для временных переменных.      ║\n";
    std::cout << "║                                                                          ║\n";
    std::cout << "║   Инструкции машины:                                                     ║\n";
    std::cout << "║                                                                          ║\n";
    std::cout << "║   LD A - Помещает операнд А в регистр.                                   ║\n";
    std::cout << "║   ST A - Помещает содержимое регистра в переменную с именем А.           ║\n";
    std::cout << "║   AD A - Прибавляет значение А к регистру.                               ║\n";
    std::cout << "║   SB A - Вычитает значение А из регистра.                                ║\n";
    std::cout << "║   ML A - Умножает содержимое регистра на значение переменнои с именем A. ║\n";
    std::cout << "║   DV A - Делит содержимое регистра на значение А.                        ║\n";
    std::cout << "╚══════════════════════════════════════════════════════════════════════════╝\n";
}

void printMenu() {
    std::cout << "\n┌────────────────────────────────────────────────────────────┐\n";
    std::cout << "│ 1. Ввести выражение (3 способа ввода)                      │\n";
    std::cout << "│ 2. Показать примеры работы                                 │\n";
    std::cout << "│ 3. О программе                                             │\n";
    std::cout << "│ 0. Выход                                                   │\n";
    std::cout << "└────────────────────────────────────────────────────────────┘\n";
    std::cout << "Выберите действие: ";
}

int main() {
    printHeader();
    showAbout();
    InputHandler::initRandom();
    
    int choice;
    
    while (true) {
        printMenu();
        
        if (!(std::cin >> choice)) {
            std::cin.clear();
            std::cin.ignore(10000, '\n');
            std::cout << "Ошибка: Введите число от 0 до 3\n";
            continue;
        }
        std::cin.ignore(10000, '\n');
        
        switch (choice) {
            case 1: {
                try {
                    std::string expression = InputHandler::getInput();
                    if (!expression.empty()) {
                        processExpression(expression);
                    }
                } catch (const StackException& e) {
                    std::cout << "\n" << e.what() << "\n";
                    if (e.what()[1] == 'F') {
                        std::cout << "   Убедитесь, что файл существует и доступен для чтения.\n";
                    }
                }
                break;
            }
            case 2:
                showExamples();
                break;
            case 3:
                showAbout();
                break;
            case 0:
                std::cout << "\nДо свидания\n\n";
                return 0;
            default:
                std::cout << "\nОшибка: Неверный выбор. Введите число от 0 до 3.\n";
                break;
        }
    }
    
    return 0;
}
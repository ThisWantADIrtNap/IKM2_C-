#include "Functions.h"
#include "Stack.h"
#include "Operand.h"
#include "StackException.h"
#include <iostream>
#include <iomanip>
#include <chrono>

std::string getOperatorInstruction(char op, const std::string& operand) {
    switch (op) {
        case '+': return "AD " + operand;
        case '-': return "SB " + operand;
        case '*': return "ML " + operand;
        case '/': return "DV " + operand;
        default: throw StackException::unknownOperation();
    }
}

bool validatePostfix(const std::string& expression) {
    if (expression.empty()) {
        return false;
    }
    
    int operandCount = 0;
    int operatorCount = 0;
    
    for (char c : expression) {
        if (std::isalpha(c)) {
            operandCount++;
        } else if (c == '+' || c == '-' || c == '*' || c == '/') {
            operatorCount++;
        } else {
            return false;
        }
    }
    
    return (operandCount == operatorCount + 1) && operandCount >= 1;
}

std::vector<std::string> generateInstructions(const std::string& postfix) {
    Stack<Operand> st;
    std::vector<std::string> instructions;
    int tempCounter = 1;
    
    for (char c : postfix) {
        if (std::isalpha(c)) {
            st.push(Operand(std::string(1, c), false));
        } 
        else if (c == '+' || c == '-' || c == '*' || c == '/') {
            if (st.size() < 2) {
                throw StackException::invalidExpression("Недостаточно операндов для операции " + std::string(1, c));
            }
            
            Operand right = st.pop();
            Operand left = st.pop();
            
            instructions.push_back("LD " + left.getValue());
            instructions.push_back(getOperatorInstruction(c, right.getValue()));
            
            std::string tempVar = "T" + std::to_string(tempCounter++);
            instructions.push_back("ST " + tempVar);
            
            st.push(Operand(tempVar, true));
        }
    }
    
    if (st.size() != 1) {
        throw StackException::invalidExpression("Некорректное выражение: лишние операнды");
    }
    
    // Убираем последний ST, результат должен остаться в регистре
    if (!instructions.empty() && instructions.back().substr(0, 2) == "ST") {
        instructions.pop_back();
    }
    
    return instructions;
}

void printInstructions(const std::vector<std::string>& instr) {
    std::cout << "\n┌────────────────────────────────────────────────────────────┐\n";
    std::cout << "│                     Сгенерированый код                     │\n";
    std::cout << "├────────────────────────────────────────────────────────────┤\n";
    if (instr.empty()) {
        std::cout << "│                    (нет инструкций)                       │\n";
    } else {
        for (size_t i = 0; i < instr.size(); i++) {
            std::cout << "│ " << std::setw(5) << (i + 1) << ". " 
                      << std::setw(52) << std::left << instr[i] << "│\n";
        }
    }
    std::cout << "└────────────────────────────────────────────────────────────┘\n";
}

void processExpression(const std::string& expression) {
    std::cout << "\n═══════════════════════════ Обработка ═══════════════════════════\n";
    std::cout << "Входное выражение: " << expression << "\n";
    
    if (!validatePostfix(expression)) {
        std::cout << "Ошибка: Некорректное постфиксное выражение!\n";
        std::cout << "Проверьте, что количество операндов на 1 больше количества операций.\n";
        return;
    }
    
    try {
        auto start = std::chrono::high_resolution_clock::now();
        std::vector<std::string> instructions = generateInstructions(expression);
        auto end = std::chrono::high_resolution_clock::now();
        
        auto duration = std::chrono::duration_cast<std::chrono::microseconds>(end - start);
        
        printInstructions(instructions);
        
        std::cout << "\nУспешно сгенерировано " << instructions.size() << " инструкций\n";
        std::cout << "Время выполнения: " << duration.count() << " мкс\n";
        
    } catch (const StackException& e) {
        std::cout << "\n" << e.what() << "\n";
    } catch (const std::exception& e) {
        std::cout << "\nНепредвиденная ошибка: " << e.what() << "\n";
    }
}

void showExamples() {
    std::cout << "\n════════════════════════════ Примеры ════════════════════════════\n\n";
    
    std::vector<std::pair<std::string, std::string>> examples = {
        {"AB+", "A + B"},
        {"AB-", "A - B"},
        {"AB*", "A * B"},
        {"AB/", "A / B"},
        {"ABC*+", "A + B * C"},
        {"AB+CD+*", "(A + B) * (C + D)"},
        {"ABC*+DE-/-", "(A + B * C) / (D - E)"}
    };
    
    for (const auto& ex : examples) {
        std::cout << "───────────────────────────────────────────────────────────────\n";
        std::cout << "" << ex.first << "  →  " << ex.second << "\n";
        std::cout << "Код:\n";
        try {
            if (validatePostfix(ex.first)) {
                auto instr = generateInstructions(ex.first);
                for (const auto& line : instr) {
                    std::cout << "     " << line << "\n";
                }
            } else {
                std::cout << "Некорректное выражение\n";
            }
        } catch (const StackException& e) {
            std::cout << "" << e.what() << "\n";
        }
        std::cout << "\n";
    }
}
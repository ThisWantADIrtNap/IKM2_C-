#ifndef FUNCTIONS_H
#define FUNCTIONS_H

#include <string>
#include <vector>

// Функции вычисления

bool validatePostfix(const std::string& expression);
std::vector<std::string> generateInstructions(const std::string& postfix);
void printInstructions(const std::vector<std::string>& instr);
void processExpression(const std::string& expression);
void showExamples();

#endif
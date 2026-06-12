#include "Operand.h"

Operand::Operand(const std::string& val, bool temp)
    : value(val), isTemp(temp) {}

std::string Operand::getValue() const {
    return value;
}

bool Operand::getIsTemp() const {
    return isTemp;
}

void Operand::setValue(const std::string& val) {
    value = val;
}

void Operand::setIsTemp(bool temp) {
    isTemp = temp;
}
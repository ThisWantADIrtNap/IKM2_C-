#ifndef OPERAND_H
#define OPERAND_H

#include <string>

// Класс для хранения значений и их типов

class Operand {
private:
    std::string value;
    bool isTemp;
    
public:
    Operand(const std::string& val = "", bool temp = false);
    
    std::string getValue() const;
    bool getIsTemp() const;
    void setValue(const std::string& val);
    void setIsTemp(bool temp);
};

#endif
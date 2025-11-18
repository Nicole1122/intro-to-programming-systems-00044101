#ifndef PORT_H
#define PORT_H

#include "generic-field.h"
#include "string.h"

class Port : public GenericField {
private:
    int upper; 
    int lower;
    char* dir;

public:
    Port(int loc, const String& str);
    Port(const Port& other);
    ~Port();

    bool match(const GenericString& packet) const override;
    void print() const;
};

#endif
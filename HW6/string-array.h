#ifndef STRING_ARRAY_H
#define STRING_ARRAY_H

#include "generic-string.h"
#include <cstddef> // For size_t

class StringArray {
private:
    GenericString** array;
    size_t length;

public:
    StringArray();
    StringArray(const StringArray& other);
    ~StringArray();

    StringArray& operator=(const StringArray& other);

    GenericString* operator[](size_t index) const;
    size_t size() const;
    void add(const GenericString& str); // Add this method
    void print() const;

private:
    void copy_from(const StringArray& other);
    void free_data();
};

#endif // STRING_ARRAY_H

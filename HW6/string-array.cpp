#include "string-array.h"
#include "string.h"
#include <cstring> // For memcpy
#include <algorithm> // For std::copy
#include <iostream>

StringArray::StringArray() : array(nullptr), length(0) {}

StringArray::StringArray(const StringArray& other) {
    copy_from(other);
}

StringArray::~StringArray() {
    free_data();
}

StringArray& StringArray::operator=(const StringArray& other) {
    if (this != &other) {
        free_data();
        copy_from(other);
    }
    return *this;
}

GenericString* StringArray::operator[](size_t index) const {
    if (index < this->length) {
        return array[index];
    }
    return nullptr;
}

size_t StringArray::size() const {
    return this->length;
}

void StringArray::add(const GenericString& str) {

    GenericString** new_array = new GenericString * [length + 1];
    if (this->array) {
        std::copy(this->array, this->array + this->length, new_array);
    }
    new_array[length] = new String(str.as_string()); 
    delete[] this->array;
    this->array = new_array;
    this->length++;
}

void StringArray::copy_from(const StringArray& other) {
    this->length = other.length;
    this->array = new GenericString * [this->length];
    for (size_t i = 0; i < this->length; ++i) {
        this->array[i] = new String(other.array[i]->as_string());
    }
}

void StringArray::free_data() {
    for (size_t i = 0; i < this->length; ++i) {
        delete this->array[i];
    }
    delete[] this->array;
}

void StringArray::print() const {
    for (size_t i = 0; i < this->length; i++) {
        this->array[i]->as_string().print();
    }
}
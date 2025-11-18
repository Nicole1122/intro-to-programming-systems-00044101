#include "string.h"
#include "string-array.h"
#include <cstring> 
#include <cstdlib> 
#include <cctype>  
#include "generic-string.h"
#include <string> 
#include <iostream>

String::String() {
	data = nullptr;
}

String::String(char* str) {
	if (str) {
		this->data = new char[strlen(str) + 1];
		strcpy(this->data, str);
	}
}

String::String(const String& other) {
	if (other.data == nullptr) {
		this->data = nullptr;
	}
	else {
		this->data = new char[strlen(other.data) + 1];
		strcpy(this->data, other.data);
	}
}

String::String(const std::string& str) {
	this->data = strdup(str.c_str()); // Copy the content of std::string to data
}

String::~String() {
	if (this->data != nullptr) {
		delete[] this->data;
	}
}

String& String::operator=(const char* str) {

	delete[] this->data;

	if (str == nullptr) {
		this->data = nullptr;
		return *this;
	}

	this->data = new char[strlen(str) + 1];
	strcpy(this->data, str);

	return *this;
}

bool String::operator==(const char* str) const {
	return (strcmp(this->data, str) == 0);
}

bool String::operator==(const GenericString& other) const {
	return (strcmp(this->data, other.as_string().data) == 0);
}

String& String::trim() {

	if (!data) return *this;

	// Trim leading spaces
	char* start = data;
	while (isspace(*start)) start++;

	// Trim trailing spaces
	char* end = start + strlen(start) - 1;
	while (end > start && isspace(*end)) end--;

	*(end + 1) = '\0'; 

	// Reallocate memory for the trimmed string
	char* trimmed_data = strdup(start);
	delete[] this->data;

	this->data = trimmed_data;
	return *this;
}

StringArray String::split(const char* delimiters) const {
	StringArray result;

	if (!data || !delimiters) return result;

	char* data_copy = strdup(data);
	char* token = strtok(data_copy, delimiters);

	while (token) {
		String str(token);
		result.add(str); // Ensure StringArray has an add method
		token = strtok(nullptr, delimiters);
	}
	delete[] data_copy;
	return result;
}


String& String::as_string() {
	return dynamic_cast<String&>(*this);
}

const String& String::as_string() const {
	return dynamic_cast<const String&>(*this);
}

String::operator std::string() const {
	if (data) {
		return std::string(data);
	}
	return std::string();
}

int String::to_integer() const {
	return atoi(data);
}

// Implementation of make_string function
GenericString* make_string(const char* str) {
	String* s = new String(str);
	return s;
}

void String::print() const {
	std::cout << data << std::endl;
}
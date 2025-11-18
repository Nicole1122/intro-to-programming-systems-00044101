#ifndef STRING_H
#define STRING_H

#include "generic-string.h"
#include "string-array.h"
#include <cstring> //for strlen. strcpy, etc
#include <cstdlib> //for atoi, strtok
#include <cctype> //For isspace
#include <string.h>
#include <string> // Add this line

#include <string> 
#include "string-array.h" 

class String : public GenericString {
private:
	char* data;
public:
	String();
	String(char* str);
	String(const String& other);
	String(const std::string& str);

	~String();

	String& operator=(const char* str) override;
	bool operator==(const GenericString& other) const override;
	bool operator==(const char* str) const override;
	operator std::string() const;

	StringArray split(const char* delimiters) const;
	int to_integer() const;
	String& trim();

	String& as_string() override;
	const String& as_string() const;
	void print() const;
};

#endif
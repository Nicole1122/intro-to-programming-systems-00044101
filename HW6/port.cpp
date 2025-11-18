#include "port.h"
#include <cctype> // For isspace
#include <algorithm> // For std::find_if
#include <iostream>
#include "string.h"
#include <string.h>
#include "generic-field.h"


Port::Port(int loc, const String& str) {

	
	this->dir = new char[4];

	if (loc == 0) {
		strcpy(this->dir, (char*)("src"));
	}
	else {
		strcpy(this->dir, (char*)("dst"));
	}

	String port = str;
	port.trim();
	StringArray parced = port.split("-");

	if (parced.size() == 1) {
		this->upper = parced[1]->as_string().to_integer();
		this->lower = this->upper;
	}
	else {
		this->upper = parced[0]->as_string().to_integer();
		this->upper = parced[1]->as_string().to_integer();
	}
}

Port::Port(const Port& other) {
	this->lower = other.lower;
	this->upper = other.upper;
	this->dir = new char[strlen(other.dir) + 1];
	strcpy(this->dir, other.dir);
}

Port::~Port() {
	delete[] this->dir;
}

bool Port::match(const GenericString& packet) const {

	std::string packet_str = packet.as_string();

	size_t startPos = packet_str.find(this->dir);

	if (startPos == std::string::npos) { //i.e it didn't find it
		return false;
	}

	startPos += 9; // Length of "src-port=" or "dst-port="

	// Skip spaces after the '=' sign
	while (startPos < packet_str.length() && std::isspace(packet_str[startPos])) {
		startPos++;
	}

	// Find the end of the value (either a comma or end of string)
	size_t endPos = packet_str.find(',', startPos);
	if (endPos == std::string::npos) {
		endPos = packet_str.length();
	}

	// Extract the IP portion
	std::string extractedPort = packet_str.substr(startPos, endPos - startPos);

	String port_chk = extractedPort;
	int port = port_chk.to_integer();

	return (port <= this->upper && port >= this->lower);

}

void Port::print() const {
	std::cout << dir <<upper<<lower << std::endl;
}
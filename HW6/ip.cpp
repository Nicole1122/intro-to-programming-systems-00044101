#include "ip.h"
#include <cctype> // For isspace
#include <algorithm> // For std::find_if
#include <iostream>
#include "string.h"
#include <string.h>
#include <string>
#include "string-array.h"
#include <arpa/inet.h>

Ip::Ip(int loc, const String& ip, int mask) {

	this->ip_str = ip;
	this->mask = mask;
	this->dir = new char[4];

	if (loc == 0) {
		strcpy(this->dir, (char*)("src"));
	}
	else {
		strcpy(this->dir, (char*)("dst"));
	}

}

Ip::Ip(const Ip& other) {
	this->dir = new char[strlen(other.dir) + 1];
	strcpy(this->dir, other.dir);
	this->mask = other.mask;
	this->ip_str = other.ip_str;
}

Ip::~Ip() {
	delete[] this->dir;
}

bool Ip::match(const GenericString& packet) const {

	std::string packet_str = packet.as_string();

	size_t startPos = packet_str.find(this->dir);

	if (startPos == std::string::npos) { //i.e it didn't find it
		
		return false;
	}

	startPos += 7; // Length of "src-ip=" or "dst-ip="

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
	std::string extractedIp = packet_str.substr(startPos, endPos - startPos);

	String ip_chk = extractedIp;
	ip_chk.trim();

	unsigned int ip = ipToBinary(ip_chk);
	unsigned int rule_ip = ipToBinary(this->ip_str);

	return ip_matches_rule(ip, rule_ip, this->mask);
}

unsigned int Ip::ipToBinary(const String& ip) const {
	StringArray octetsArray = ip.split("."); // Split by dots
	unsigned int ipBinary = 0;

	for (size_t i = 0; i < octetsArray.size(); ++i) {
		ipBinary |= (octetsArray[i]->as_string().to_integer() << (24 - 8 * i));
	}

	return ipBinary;
}


// Function to check if an IP address matches a network rule
bool Ip::ip_matches_rule(unsigned int ip, unsigned int rule_ip, int prefix) const {
	int suffix = 32 - prefix;                 // Suffix of zeros
	unsigned int msk = -1U << suffix;         // -1U == 0xFFFFFFFF, SL fills zeros
	unsigned int lo = rule_ip & msk;          // Get low range of IP rule
	unsigned int hi = lo | (~msk);            // Get high range of IP rule
	return (ip >= lo) && (ip <= hi);          // Return true if ip is within range
}

void Ip::print() const {
	this->ip_str.as_string().print();
}

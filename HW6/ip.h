#ifndef IP_H
#define IP_H

#include "generic-field.h"
#include "string.h"

class Ip : public GenericField {
private:

    int mask = 32;
    //int loc; // src or dst
    String ip_str;
    char* dir;

public:
    Ip(int loc, const String& ip, int mask);
    Ip(const Ip& other);
    ~Ip();

    bool match(const GenericString& packet) const override;
    void print() const;

private:
    bool ip_matches_rule(unsigned int ip, unsigned int rule_ip, int prefix) const;
    unsigned int ipToBinary(const String& ip) const;
};

#endif // IP_H

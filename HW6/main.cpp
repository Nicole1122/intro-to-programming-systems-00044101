#include "input.h"
#include "string-array.h"
#include "generic-string.h"
#include "generic-field.h"
#include "string.h"
#include "ip.h"
#include "port.h"
#include <string.h>
#include <cstring>
#include <iostream>

int main(int argc, char* argv[]) {


    if (argv[1] == nullptr) {
        return -1;
    }

    String rule = argv[1];
    int loc;

    StringArray split_rule = rule.split("=");
    
    StringArray location_components = split_rule[0]->as_string().split("-");

    //  0=src, 1=dst
    if (location_components[0]->as_string().trim() == (char*)"src") {
        loc = 0;
    }
    else {
        loc = 1;
    }

    GenericField* rule_obj;

    if (location_components[1]->as_string() == (char*)"ip") {

        StringArray ip_comps = split_rule[1]->as_string().split("/");
        rule_obj = new Ip(loc, ip_comps[0]->as_string(), ip_comps[1]->to_integer());
        parse_input(*rule_obj);
    }

    else if (location_components[1]->as_string() == (char*)"port") {

        rule_obj = new Port(loc, split_rule[1]->as_string());
        parse_input(*rule_obj);
    }
    delete rule_obj; // Free the memory

}
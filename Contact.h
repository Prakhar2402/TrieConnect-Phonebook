#ifndef CONTACT_H
#define CONTACT_H

#include <string>

struct Contact {
    std::string firstName;
    std::string lastName;
    std::string phoneNumber;
    std::string email;

    Contact() = default;
    
    Contact(std::string fName, std::string lName, std::string phone, std::string mail = "") 
        : firstName(fName), lastName(lName), phoneNumber(phone), email(mail) {}
};

#endif

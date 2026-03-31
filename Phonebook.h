#ifndef PHONEBOOK_H
#define PHONEBOOK_H

#include "TrieNode.h"
#include <vector>
#include <string>

class Phonebook {
private:
    TrieNode* root;
    TrieNode* phoneRoot;

    // Helper for Depth First Search (DFS) traversal
    void findAllContacts(TrieNode* node, std::vector<Contact>& results);
    // Helper for recursively deleting nodes
    bool deleteHelper(TrieNode* current, const std::string& key, size_t depth);

public:
    Phonebook();
    ~Phonebook();

    // Utility
    std::string toLowerCase(const std::string& str);

    // Business Logic
    void insertContact(const Contact& contact);
    bool searchExact(const std::string& name, Contact& result);
    std::vector<Contact> autocomplete(const std::string& prefix);
    std::vector<Contact> searchByPhone(const std::string& prefix);
    void displayAll();
    bool deleteContact(const std::string& name);
    bool updateContact(const std::string& name, const std::string& newPhone, const std::string& newEmail);
    
    // File I/O Persistence
    void loadFromFile(const std::string& filename);
    void saveToFile(const std::string& filename);
};

#endif

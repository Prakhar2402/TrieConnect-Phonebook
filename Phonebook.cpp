#include "Phonebook.h"
#include <iostream>
#include <algorithm>
#include <fstream>
#include <sstream>

Phonebook::Phonebook() {
    root = new TrieNode();
    phoneRoot = new TrieNode();
}

Phonebook::~Phonebook() {
    // The ~TrieNode destructor recursively deletes all children.
    delete root; 
    delete phoneRoot;
}

std::string Phonebook::toLowerCase(const std::string& str) {
    std::string lowerStr = str;
    std::transform(lowerStr.begin(), lowerStr.end(), lowerStr.begin(),
                   [](unsigned char c){ return std::tolower(c); });
    return lowerStr;
}

void Phonebook::insertContact(const Contact& contact) {
    // 1. Insert into Name Trie (root)
    std::string fullName = contact.firstName;
    if (!contact.lastName.empty()) {
        fullName += " " + contact.lastName;
    }
    std::string searchName = toLowerCase(fullName);
    
    TrieNode* current = root;
    for (char c : searchName) {
        if (current->children.find(c) == current->children.end()) {
            current->children[c] = new TrieNode();
        }
        current = current->children[c];
    }
    current->isEndOfContact = true;
    current->contactDetails = contact;

    // 2. Insert into Phone Trie (phoneRoot)
    // Strip non-digit characters for the key (except +)
    std::string cleanPhone = "";
    for (char c : contact.phoneNumber) {
        if (std::isdigit(c) || c == '+') cleanPhone += c;
    }

    TrieNode* pCurrent = phoneRoot;
    for (char c : cleanPhone) {
        if (pCurrent->children.find(c) == pCurrent->children.end()) {
            pCurrent->children[c] = new TrieNode();
        }
        pCurrent = pCurrent->children[c];
    }
    pCurrent->isEndOfContact = true;
    pCurrent->contactDetails = contact;
}

bool Phonebook::searchExact(const std::string& name, Contact& result) {
    std::string searchName = toLowerCase(name);
    TrieNode* current = root;

    for (char c : searchName) {
        if (current->children.find(c) == current->children.end()) {
            return false; // Character path doesn't exist
        }
        current = current->children[c];
    }

    if (current->isEndOfContact) {
        result = current->contactDetails;
        return true;
    }
    return false;
}

void Phonebook::findAllContacts(TrieNode* node, std::vector<Contact>& results) {
    if (node == nullptr) return;

    if (node->isEndOfContact) {
        results.push_back(node->contactDetails);
    }

    // Sort the keys so we traverse alphabetically (unordered_map isn't sorted)
    std::vector<char> keys;
    for (auto const& pair : node->children) {
        keys.push_back(pair.first);
    }
    std::sort(keys.begin(), keys.end());

    // Recursive DFS
    for (char c : keys) {
        findAllContacts(node->children[c], results);
    }
}

std::vector<Contact> Phonebook::autocomplete(const std::string& prefix) {
    std::string searchPrefix = toLowerCase(prefix);
    TrieNode* current = root;
    std::vector<Contact> results;

    // Step 1: Traverse the prefix
    for (char c : searchPrefix) {
        if (current->children.find(c) == current->children.end()) {
            return results; // Return empty vector if prefix broken
        }
        current = current->children[c];
    }

    // Step 2: Found the prefix node, now perform DFS to find all complete words from here
    findAllContacts(current, results);
    return results;
}

std::vector<Contact> Phonebook::searchByPhone(const std::string& prefix) {
    std::vector<Contact> results;
    if (prefix.empty()) return results;

    // Clean the search prefix (digits and + only)
    auto clean = [](const std::string& s) {
        std::string res = "";
        for (char c : s) if (std::isdigit(c) || c == '+') res += c;
        return res;
    };

    std::string cleanPrefix = clean(prefix);
    if (cleanPrefix.empty()) return results;

    // Helper lambda to search the Trie for a given cleaned prefix
    auto searchTrie = [&](TrieNode* rootNode, const std::string& p) -> std::vector<Contact> {
        TrieNode* current = rootNode;
        std::vector<Contact> res;
        for (char c : p) {
            if (current->children.find(c) == current->children.end()) return res;
            current = current->children[c];
        }
        findAllContacts(current, res);
        return res;
    };

    // Attempt 1: Direct search
    results = searchTrie(phoneRoot, cleanPrefix);

    // Attempt 2: Smart Fallback - If no results and prefix started with a digit, try prepending '+'
    // This helps if user types '91' but it's stored as '+91'
    if (results.empty() && std::isdigit(cleanPrefix[0])) {
        results = searchTrie(phoneRoot, "+" + cleanPrefix);
    }

    return results;
}

void Phonebook::displayAll() {
    std::vector<Contact> allContacts;
    findAllContacts(root, allContacts);

    if (allContacts.empty()) {
        std::cout << "Phonebook is currently empty.\n";
        return;
    }

    std::cout << "\n--- All Contacts (A-Z) ---\n";
    for (const auto& contact : allContacts) {
        std::cout << "Name:  " << contact.firstName << " " << contact.lastName << "\n";
        std::cout << "Phone: " << contact.phoneNumber << "\n";
        if (!contact.email.empty()) {
            std::cout << "Email: " << contact.email << "\n";
        }
        std::cout << "--------------------------\n";
    }
}

bool Phonebook::deleteContact(const std::string& name) {
    Contact contact;
    // Fast check to see if the contact is actually in the Trie
    if (!searchExact(name, contact)) {
        return false; 
    }

    // 1. Delete from Name Trie
    std::string searchName = toLowerCase(name);
    deleteHelper(root, searchName, 0); 

    // 2. Delete from Phone Trie
    std::string cleanPhone = "";
    for (char c : contact.phoneNumber) {
        if (std::isdigit(c) || c == '+') cleanPhone += c;
    }
    deleteHelper(phoneRoot, cleanPhone, 0);

    return true; 
}

bool Phonebook::deleteHelper(TrieNode* current, const std::string& key, size_t depth) {
    // Safety check
    if (current == nullptr) return false;

    // Base Case: We have recursed to the exact length of the word (found the leaf)
    if (depth == key.length()) {
        // Technically validated in searchExact, but good practice
        if (current->isEndOfContact) {
            current->isEndOfContact = false; 
        }

        // Return true if it has no children. That means it's safe to free this node from memory
        // because no other longer names share this path.
        return current->children.empty(); 
    }

    char c = key[depth];
    
    if (current->children.find(c) == current->children.end()) {
        return false; // Path doesn't exist
    }

    TrieNode* nextNode = current->children[c];
    bool shouldDeleteChild = deleteHelper(nextNode, key, depth + 1);

    // If the recursive call says the child can be deleted
    if (shouldDeleteChild) {
        delete nextNode;                  // Free memory dynamically allocated
        current->children.erase(c);      // Sever the link from the parent

        // ONLY tell the parent to delete THIS node if THIS node doesn't hold another word
        // AND it doesn't have any other child branches left.
        return !current->isEndOfContact && current->children.empty();
    }

    return false;
}

bool Phonebook::updateContact(const std::string& name, const std::string& newPhone, const std::string& newEmail) {
    std::string searchName = toLowerCase(name);
    TrieNode* current = root;

    for (char c : searchName) {
        if (current->children.find(c) == current->children.end()) {
            return false; // Contact does not exist
        }
        current = current->children[c];
    }

    // Found the exact node, mutate the details
    if (current->isEndOfContact) {
        Contact oldContact = current->contactDetails;
        
        // If phone changed, we must update the Phone Trie too
        if (!newPhone.empty() && newPhone != oldContact.phoneNumber) {
            // Delete old phone index
            std::string oldClean = "";
            for (char c : oldContact.phoneNumber) {
                if (std::isdigit(c) || c == '+') oldClean += c;
            }
            deleteHelper(phoneRoot, oldClean, 0);
            
            // Update name trie details
            current->contactDetails.phoneNumber = newPhone;
            if (!newEmail.empty()) current->contactDetails.email = newEmail;
            
            // Re-insert into Phone Trie with new number
            std::string newClean = "";
            for (char c : newPhone) {
                if (std::isdigit(c) || c == '+') newClean += c;
            }
            
            TrieNode* pCurrent = phoneRoot;
            for (char c : newClean) {
                if (pCurrent->children.find(c) == pCurrent->children.end()) {
                    pCurrent->children[c] = new TrieNode();
                }
                pCurrent = pCurrent->children[c];
            }
            pCurrent->isEndOfContact = true;
            pCurrent->contactDetails = current->contactDetails;
        } else {
            // Just update email
            if (!newEmail.empty()) current->contactDetails.email = newEmail;
            
            // Update phone trie too (same phone number but maybe email changed)
            std::string cleanPhone = "";
            for (char c : oldContact.phoneNumber) {
                if (std::isdigit(c) || c == '+') cleanPhone += c;
            }
            TrieNode* pCurrent = phoneRoot;
            for (char c : cleanPhone) {
                if (pCurrent->children.find(c) == pCurrent->children.end()) {
                    pCurrent->children[c] = new TrieNode();
                }
                pCurrent = pCurrent->children[c];
            }
            if (pCurrent->isEndOfContact) {
                pCurrent->contactDetails.email = current->contactDetails.email;
            }
        }
        return true;
    }
    return false;
}

void Phonebook::saveToFile(const std::string& filename) {
    std::vector<Contact> allContacts;
    findAllContacts(root, allContacts); // Generate alphabetical array of our state

    std::ofstream outFile(filename);
    if (!outFile.is_open()) {
        std::cerr << "[ERROR] Could not open " << filename << " for saving. Please check folder permissions.\n";
        return;
    }

    for (const auto& c : allContacts) {
        // Use a pipe character as a safe delimiter for CSV serialization
        outFile << c.firstName << "|" << c.lastName << "|" 
                << c.phoneNumber << "|" << c.email << "\n";
    }
    outFile.close();
}

void Phonebook::loadFromFile(const std::string& filename) {
    std::ifstream inFile(filename);
    
    // File not existing on first launch is completely fine
    if (!inFile.is_open()) return; 

    std::string line;
    while (std::getline(inFile, line)) {
        if (line.empty()) continue;

        std::stringstream ss(line);
        std::string first, last, phone, email;
        
        std::getline(ss, first, '|');
        std::getline(ss, last, '|');
        std::getline(ss, phone, '|');
        std::getline(ss, email, '|');

        // Re-construct the Trie
        insertContact(Contact(first, last, phone, email));
    }
    inFile.close();
}

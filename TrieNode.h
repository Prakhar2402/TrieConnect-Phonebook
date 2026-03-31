#ifndef TRIENODE_H
#define TRIENODE_H

#include <unordered_map>
#include "Contact.h"

struct TrieNode {
    // Maps a character to its child node
    std::unordered_map<char, TrieNode*> children;
    
    // True if a contact's name ends at this node
    bool isEndOfContact;
    
    // Store the details if it's the end of a contact
    Contact contactDetails;

    TrieNode() {
        isEndOfContact = false;
    }

    // Custom destructor to cleanly free memory (impressive for a resume)
    ~TrieNode() {
        for (auto& pair : children) {
            delete pair.second;
        }
    }
};

#endif

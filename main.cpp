#include <iostream>
#include <string>
#include <regex>
#include <cstdlib>
#include "Phonebook.h"

void clearScreen() {
    system("cls"); // Wipes the windows terminal clean
}

void pauseMenu() {
    std::cout << "\nPress Enter to return to the interactive menu...";
    std::string dummy;
    std::getline(std::cin, dummy);
}

void printMenu() {
    clearScreen();
    std::cout << "===== 📱 INTERACTIVE PHONEBOOK APP 📱 =====\n";
    std::cout << "1. Add a New Contact\n";
    std::cout << "2. Search for a Contact (Exact Name)\n";
    std::cout << "3. Autocomplete Search (By Prefix)\n";
    std::cout << "4. Display All Contacts (A-Z)\n";
    std::cout << "5. Edit an Existing Contact\n";
    std::cout << "6. Delete a Contact\n";
    std::cout << "7. Save and Exit\n";
    std::cout << "===========================================\n";
    std::cout << "Enter your choice: ";
}

bool isValidPhone(const std::string& phone) {
    // 7-15 digits with optional spaces or hyphens defensively
    std::regex phone_pattern("^[0-9\\s\\-]{7,15}$");
    return std::regex_match(phone, phone_pattern);
}

bool isValidEmail(const std::string& email) {
    if (email.empty()) return true; // Allows skipping
    std::regex email_pattern(R"(^[a-zA-Z0-9_.+-]+@[a-zA-Z0-9-]+\.[a-zA-Z0-9-.]+$)");
    return std::regex_match(email, email_pattern);
}

int main() {
    Phonebook phonebook;
    int choice;
    const std::string DATA_FILE = "contacts_db.txt";

    // 1. Data Persistence load!
    phonebook.loadFromFile(DATA_FILE);

    do {
        printMenu();
        if (!(std::cin >> choice)) {
            std::cin.clear();
            std::cin.ignore(10000, '\n');
            continue;
        }
        std::cin.ignore(10000, '\n'); 

        switch (choice) {
            case 1: {
                std::string first, last, phone, email;
                std::cout << "Enter First Name: ";
                std::getline(std::cin, first);
                std::cout << "Enter Last Name (or hit Enter to skip): ";
                std::getline(std::cin, last);
                
                // Regex Validation Catch loop
                while (true) {
                    std::cout << "Enter Phone Number (e.g. 555-0123): ";
                    std::getline(std::cin, phone);
                    if (isValidPhone(phone)) break;
                    std::cout << "  -> [ERROR] Must be 7-15 digits and use only hyphens.\n";
                }

                while (true) {
                    std::cout << "Enter Email (or hit Enter to skip): ";
                    std::getline(std::cin, email);
                    if (isValidEmail(email)) break;
                    std::cout << "  -> [ERROR] Invalid email. Missing '@' or domain.\n";
                }

                phonebook.insertContact(Contact(first, last, phone, email));
                
                // Auto-save
                phonebook.saveToFile(DATA_FILE);
                std::cout << "\n[SUCCESS] Contact added securely & DB Auto-Saved back to disk!\n";
                pauseMenu();
                break;
            }
            case 2: {
                std::string searchName;
                std::cout << "Enter Full Name to Search: ";
                std::getline(std::cin, searchName);

                Contact result;
                if (phonebook.searchExact(searchName, result)) {
                    std::cout << "\n--- [Contact Found] ---\n";
                    std::cout << "Name:  " << result.firstName << " " << result.lastName << "\n";
                    std::cout << "Phone: " << result.phoneNumber << "\n";
                    if (!result.email.empty()) std::cout << "Email: " << result.email << "\n";
                    std::cout << "-----------------------\n";
                } else {
                    std::cout << "\n[ERROR] Contact not perfectly matched.\n";
                }
                pauseMenu();
                break;
            }
            case 3: {
                std::string prefix;
                std::cout << "Enter Prefix (e.g. 'A'): ";
                std::getline(std::cin, prefix);

                std::vector<Contact> results = phonebook.autocomplete(prefix);
                if (results.empty()) {
                    std::cout << "\nNo contacts found in Memory matching '" << prefix << "'.\n";
                } else {
                    std::cout << "\n--- [Autocomplete Match: " << results.size() << " records] ---\n";
                    for (const auto& c : results) {
                        std::cout << "- " << c.firstName << " " << c.lastName << " | " << c.phoneNumber << "\n";
                    }
                    std::cout << "------------------------------------------\n";
                }
                pauseMenu();
                break;
            }
            case 4:
                phonebook.displayAll();
                pauseMenu();
                break;
            case 5: { // Edit logic
                std::string editName;
                std::cout << "Enter Exact Name of the Contact you wish to Edit: ";
                std::getline(std::cin, editName);

                Contact dummy;
                if (!phonebook.searchExact(editName, dummy)) {
                    std::cout << "\n[ERROR] That name isn't backed in the memory.\n";
                } else {
                    std::string newPhone, newEmail;
                    
                    std::cout << "Enter New Phone (or hold Enter to keep [" << dummy.phoneNumber << "]): ";
                    std::getline(std::cin, newPhone);
                    if (!newPhone.empty() && !isValidPhone(newPhone)) {
                         std::cout << "[ERROR] Safety abort. Editing Failed due to invalid formatting.\n";
                         pauseMenu();
                         break;
                    }

                    std::cout << "Enter New Email (or hold Enter to keep current): ";
                    std::getline(std::cin, newEmail);
                    if (!newEmail.empty() && !isValidEmail(newEmail)) {
                         std::cout << "[ERROR] Safety abort. Regex failed on Email format.\n";
                         pauseMenu();
                         break;
                    }

                    if (phonebook.updateContact(editName, newPhone, newEmail)) {
                        phonebook.saveToFile(DATA_FILE);
                        std::cout << "\n[SUCCESS] Memory updated and changes serialized to " << DATA_FILE << "!\n";
                    }
                }
                pauseMenu();
                break;
            }
            case 6: {
                std::string deleteName;
                std::cout << "Enter Full Name to Delete: ";
                std::getline(std::cin, deleteName);

                if (phonebook.deleteContact(deleteName)) {
                    phonebook.saveToFile(DATA_FILE);
                    std::cout << "\n[SUCCESS] Erased from Trie and orphaned nodes truncated.\n";
                } else {
                    std::cout << "\n[ERROR] Contact mismatch. Could not target for deletion.\n";
                }
                pauseMenu();
                break;
            }
            case 7:
                phonebook.saveToFile(DATA_FILE);
                std::cout << "Encrypting DB to text file. Thank you for using Phonebook App.\n";
                break;
            default:
                std::cout << "[ERROR] Out of Bounds. Select 1-7.\n";
                pauseMenu();
        }
    } while (choice != 7);

    return 0;
}

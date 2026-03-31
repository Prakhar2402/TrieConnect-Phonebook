#include "httplib.h"
#include "json.hpp"
#include "Phonebook.h"
#include <iostream>
#include <string>
#include <vector>

using json = nlohmann::json;

int main() {
    // 1. Initialize our backend Core (The Trie Data Structure)
    Phonebook phonebook;
    const std::string DATA_FILE = "contacts_db.txt";
    phonebook.loadFromFile(DATA_FILE);

    // 2. Initialize the Web Server
    httplib::Server svr;

    // 3. Serve the gorgeous Frontend we just wrote automatically
    if (!svr.set_mount_point("/", "./public")) {
        std::cerr << "[CRITICAL] Failed to serve static files. Ensure the 'public' directory exists next to the EXE." << std::endl;
        return 1;
    }

    std::cout << "\n[INFO] Starting C++ Backend API Server...\n";

    // --- API ROUTE 1: GET AUTOCOMPLETE SEARCH (Smart Detection) ---
    svr.Get("/api/search", [&](const httplib::Request& req, httplib::Response& res) {
        res.set_header("Access-Control-Allow-Origin", "*");

        std::string prefix = "";
        if (req.has_param("q")) {
            prefix = req.get_param_value("q");
        }

        // Trim leading/trailing whitespace for Smart Detection
        std::string trimmedPrefix = prefix;
        trimmedPrefix.erase(0, trimmedPrefix.find_first_not_of(" \t\n\r"));
        trimmedPrefix.erase(trimmedPrefix.find_last_not_of(" \t\n\r") + 1);

        std::vector<Contact> results;
        bool isPhoneSearch = false;

        if (!trimmedPrefix.empty()) {
            // Smart Detection: If starts with + or a digit, try phone search
            if (std::isdigit(trimmedPrefix[0]) || trimmedPrefix[0] == '+') {
                results = phonebook.searchByPhone(trimmedPrefix);
                isPhoneSearch = true;
            } else {
                results = phonebook.autocomplete(trimmedPrefix);
            }
        } else {
            // Empty prefix = get all for dashboard/refresh
            results = phonebook.autocomplete("");
        }

        // Map memory C++ vector to JSON Array for the Website Javascript
        json jsonArray = json::array();
        for (const auto& c : results) {
            json item;
            item["firstName"] = c.firstName;
            item["lastName"] = c.lastName;
            item["phone"] = c.phoneNumber;
            item["email"] = c.email;
            jsonArray.push_back(item);
        }

        res.set_content(jsonArray.dump(), "application/json");
        std::cout << "[API/SEARCH] Handled " << (isPhoneSearch ? "Phone" : "Name") 
                  << " prefix '" << prefix << "' found " << results.size() << " results.\n";
    });

    // --- API ROUTE 2: POST ADD NEW CONTACT ---
    svr.Post("/api/add", [&](const httplib::Request& req, httplib::Response& res) {
        res.set_header("Access-Control-Allow-Origin", "*");
        
        try {
            auto j = json::parse(req.body);
            std::string first = j.value("firstName", "");
            std::string last = j.value("lastName", "");
            std::string phone = j.value("phone", "");
            std::string email = j.value("email", "");

            if (first.empty() || phone.empty()) {
                res.status = 400;
                res.set_content("Missing required fields", "text/plain");
                return;
            }

            phonebook.insertContact(Contact(first, last, phone, email));
            phonebook.saveToFile(DATA_FILE); 
            
            res.status = 200;
            res.set_content("{\"status\": \"success\"}", "application/json");
            std::cout << "[API/ADD] Successfully injected " << first << " to Trie structures.\n";

        } catch (json::exception& e) {
            res.status = 400;
            res.set_content("Invalid JSON data format", "text/plain");
        }
    });

    // --- API ROUTE 2.1: POST BULK ADD ---
    svr.Post("/api/bulk_add", [&](const httplib::Request& req, httplib::Response& res) {
        res.set_header("Access-Control-Allow-Origin", "*");
        try {
            auto j = json::parse(req.body);
            if (!j.is_array()) {
                res.status = 400;
                res.set_content("Expected an array of contacts", "text/plain");
                return;
            }

            int count = 0;
            for (const auto& item : j) {
                std::string first = item.value("firstName", "");
                std::string last = item.value("lastName", "");
                std::string phone = item.value("phone", "");
                std::string email = item.value("email", "");

                if (!first.empty() && !phone.empty()) {
                    phonebook.insertContact(Contact(first, last, phone, email));
                    count++;
                }
            }

            // Save once after all insertions for performance
            phonebook.saveToFile(DATA_FILE);
            
            res.status = 200;
            res.set_content("{\"status\": \"success\", \"count\": " + std::to_string(count) + "}", "application/json");
            std::cout << "[API/BULK_ADD] Successfully processed " << count << " contacts.\n";

        } catch (...) {
            res.status = 400;
            res.set_content("Data processing error", "text/plain");
        }
    });

    // --- API ROUTE 3: POST DELETE CONTACT ---
    svr.Post("/api/delete", [&](const httplib::Request& req, httplib::Response& res) {
        res.set_header("Access-Control-Allow-Origin", "*");
        try {
            auto j = json::parse(req.body);
            std::string name = j.value("name", "");

            if (phonebook.deleteContact(name)) {
                phonebook.saveToFile(DATA_FILE);
                res.status = 200;
                res.set_content("{\"status\": \"success\"}", "application/json");
                std::cout << "[API/DELETE] Securely erased " << name << " from Trie bounds.\n";
            } else {
                res.status = 404;
                res.set_content("Not found", "text/plain");
            }
        } catch (...) { res.status = 400; }
    });

    // --- API ROUTE 4: POST EDIT CONTACT ---
    svr.Post("/api/edit", [&](const httplib::Request& req, httplib::Response& res) {
        res.set_header("Access-Control-Allow-Origin", "*");
        try {
            auto j = json::parse(req.body);
            std::string name = j.value("name", "");
            std::string newPhone = j.value("phone", "");
            std::string newEmail = j.value("email", "");

            if (phonebook.updateContact(name, newPhone, newEmail)) {
                phonebook.saveToFile(DATA_FILE);
                res.status = 200;
                res.set_content("{\"status\": \"success\"}", "application/json");
                std::cout << "[API/EDIT] Dynamically updated struct details for " << name << "\n";
            } else {
                res.status = 404;
                res.set_content("Not found", "text/plain");
            }
        } catch (...) { res.status = 400; }
    });

    std::cout << "\n======================================================\n";
    std::cout << "🌐 SERVER SECURELY HOSTED: http://localhost:8080\n";
    std::cout << "Open Google Chrome and paste that exact URL to view app!\n";
    std::cout << "======================================================\n\n";

    // Bind port 8080 and listen infinitely
    svr.listen("127.0.0.1", 8080);
    
    return 0;
}

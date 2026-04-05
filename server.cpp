#define _WIN32_WINNT 0x0A00
#include "httplib.h"
#include <iostream>
#include "database.h"

using namespace httplib;
using namespace std;

int main() {
    Server svr;
    Database db;

    static int id = 1;

    svr.Get("/hello", [](const Request& req, Response& res) {
        res.set_content("Hello from C++ server!", "text/plain");
    });

    svr.Get("/create", [&](const Request& req, Response& res) {
        db.createTable("students", {"id", "name"});
        res.set_content("Table created!", "text/plain");
        cout << "Table created\n";
    });

    svr.Get("/insert", [&](const Request& req, Response& res) {
        if (!req.has_param("name")) {
            res.set_content("Error: name parameter missing", "text/plain");
            return;
        }

        string name = req.get_param_value("name");
        if (name.empty()) {
            res.set_content("Error: name is empty", "text/plain");
            return;
        }

        db.insertIntoTable("students", {to_string(id++), name});
        res.set_content("Inserted: " + name, "text/plain");
        cout << "Inserted: " << name << endl;
    });

    svr.Get("/select", [&](const Request& req, Response& res) {
        res.set_header("Access-Control-Allow-Origin", "*");
        res.set_header("Content-Type", "application/json");

        vector<pair<string,string>> rows = db.selectAllFromTable("students");

        string json = "[";
        for (size_t i = 0; i < rows.size(); ++i) {
            json += "{";
            json += "\"id\":\"" + rows[i].first + "\",";
            json += "\"name\":\"" + rows[i].second + "\"";
            json += "}";
            if (i != rows.size() - 1) json += ",";
        }
        json += "]";

        res.set_content(json, "application/json");
        cout << "Select API called\n";
    });

    cout << "Server running on http://localhost:8080\n";
    svr.listen("0.0.0.0", 8080);
}
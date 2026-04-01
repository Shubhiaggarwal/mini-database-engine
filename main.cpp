#include <iostream>
#include <sstream>
#include "database.h"

using namespace std;

int main() {
    Database db;
    string input;

    while(true) {
        cout << "\nEnter Command: ";
        getline(cin, input);

        stringstream ss(input);
        string command;
        ss >> command;

        if(command == "CREATE") {
            string table;
            ss >> table;

            vector<string> cols;
            string col;

            while(ss >> col) cols.push_back(col);

            db.createTable(table, cols);
        }

        else if(command == "INSERT") {
            string table;
            ss >> table;

            vector<string> values;
            string val;

            while(ss >> val) values.push_back(val);

            db.insertIntoTable(table, values);
        }

        else if(command == "SELECT") {
            string table;
            ss >> table;

            string next;
            if(!(ss >> next)) {
                db.selectAllFromTable(table);
            }
            else if(next == "WHERE") {
                string col, op, val;
                ss >> col >> op >> val;
                db.selectWhere(table, col, op, val);
            }
        }

        else if(command == "UPDATE") {
            string table, col, newVal, where, condCol, condVal;
            ss >> table >> col >> newVal >> where >> condCol >> condVal;

            db.updateWhere(table, col, newVal, condCol, condVal);
        }

        else if(command == "DELETE") {
            string table, where, col, val;
            ss >> table >> where >> col >> val;

            db.deleteWhere(table, col, val);
        }

        else if(command == "EXIT") break;

        else cout << "Invalid Command\n";
    }
}
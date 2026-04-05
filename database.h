#ifndef DATABASE_H
#define DATABASE_H

#include <bits/stdc++.h>
using namespace std;

class Database {
public:
    void createTable(string tableName, vector<string> columns);
    void insertIntoTable(string tableName, vector<string> values);
    vector<pair<string,string>> selectAllFromTable(string tableName); // ✅ return <id,name> for JSON
    void selectWhere(string tableName, string col, string op, string val);
    void updateWhere(string tableName, string col, string newVal, string condCol, string condVal);
    void deleteWhere(string tableName, string col, string val);
};

#endif
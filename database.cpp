#include "database.h"
#include <fstream>
#include <sstream>
#include <iomanip>
#include <unordered_map>

using namespace std;

// Helper: get column indices
unordered_map<string, int> getColumnIndex(string tableName) {
    ifstream file(tableName + "_schema.txt");
    string line;
    unordered_map<string, int> mp;

    if(getline(file, line)) {
        stringstream ss(line);
        string col;
        int i = 0;
        while(getline(ss, col, ',')) mp[col] = i++;
    }
    return mp;
}

// CREATE
void Database::createTable(string tableName, vector<string> columns) {
    ofstream schema(tableName + "_schema.txt");
    for(int i=0;i<columns.size();i++){
        schema << columns[i];
        if(i != columns.size()-1) schema << ",";
    }
    schema.close();

    ofstream data(tableName + "_data.txt");
    data.close();
}

// INSERT
void Database::insertIntoTable(string tableName, vector<string> values) {
    ifstream check(tableName + "_data.txt");
    if(!check) return;
    check.close();

    ifstream schema(tableName + "_schema.txt");
    string line;
    getline(schema, line);

    int colCount = 1;
    for(char c : line) if(c==',') colCount++;

    if(values.size() != colCount) return;

    ofstream file(tableName + "_data.txt", ios::app);
    for(int i=0;i<values.size();i++){
        file << values[i];
        if(i != values.size()-1) file << ",";
    }
    file << endl;
}

// SELECT ALL → returns vector<pair<id,name>>
vector<pair<string,string>> Database::selectAllFromTable(string tableName){
    ifstream dataFile(tableName + "_data.txt");
    ifstream schemaFile(tableName + "_schema.txt");

    vector<pair<string,string>> rows;
    if(!dataFile || !schemaFile) return rows;

    string schemaLine;
    getline(schemaFile, schemaLine); // skip header

    string line;
    while(getline(dataFile, line)){
        stringstream ss(line);
        string id, name;
        if(getline(ss,id,',') && getline(ss,name,',')){
            rows.push_back({id,name});
        }
    }
    return rows;
}

// SELECT WHERE
void Database::selectWhere(string tableName, string col, string op, string val){
    ifstream file(tableName + "_data.txt");
    if(!file) return;

    auto colIndex = getColumnIndex(tableName);
    if(colIndex.find(col) == colIndex.end()) return;

    int idx = colIndex[col];
    string line;
    while(getline(file,line)){
        stringstream ss(line);
        vector<string> row;
        string field;
        while(getline(ss,field,',')) row.push_back(field);

        if(row[idx] == val){
            for(string f:row) cout << setw(12) << f;
            cout << endl;
        }
    }
}

// UPDATE
void Database::updateWhere(string tableName,string col,string newVal,string condCol,string condVal){
    ifstream file(tableName + "_data.txt");
    if(!file) return;

    vector<string> records;
    string line;

    auto colIndex = getColumnIndex(tableName);
    int idx = colIndex[col];
    int condIdx = colIndex[condCol];

    while(getline(file,line)){
        stringstream ss(line);
        vector<string> row;
        string field;
        while(getline(ss,field,',')) row.push_back(field);

        if(row[condIdx]==condVal) row[idx] = newVal;

        string newLine = "";
        for(int i=0;i<row.size();i++){
            newLine += row[i];
            if(i!=row.size()-1) newLine += ",";
        }
        records.push_back(newLine);
    }

    file.close();

    ofstream out(tableName + "_data.txt");
    for(string r:records) out << r << endl;
}

// DELETE
void Database::deleteWhere(string tableName,string col,string val){
    ifstream file(tableName + "_data.txt");
    if(!file) return;

    vector<string> records;
    string line;

    auto colIndex = getColumnIndex(tableName);
    int idx = colIndex[col];

    while(getline(file,line)){
        stringstream ss(line);
        vector<string> row;
        string field;
        while(getline(ss,field,',')) row.push_back(field);

        if(row[idx]!=val) records.push_back(line);
    }

    file.close();

    ofstream out(tableName + "_data.txt");
    for(string r:records) out << r << endl;
}
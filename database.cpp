#include "database.h"
#include <iomanip>

// Helper: get column index
unordered_map<string, int> getColumnIndex(string tableName) {
    ifstream file(tableName + "_schema.txt");
    string line;
    unordered_map<string, int> mp;

    if(getline(file, line)) {
        stringstream ss(line);
        string col;
        int i = 0;

        while(getline(ss, col, ',')) {
            mp[col] = i++;
        }
    }
    return mp;
}

// CREATE TABLE
void Database::createTable(string tableName, vector<string> columns) {
    ofstream schema(tableName + "_schema.txt");

    for(int i = 0; i < columns.size(); i++) {
        schema << columns[i];
        if(i != columns.size()-1) schema << ",";
    }
    schema.close();

    ofstream data(tableName + "_data.txt");
    data.close();

    cout << "Table created: " << tableName << endl;
}

// INSERT
void Database::insertIntoTable(string tableName, vector<string> values) {
    ifstream check(tableName + "_data.txt");
    if(!check) {
        cout << "Table does not exist!\n";
        return;
    }
    check.close();

    // column count check
    ifstream schema(tableName + "_schema.txt");
    string line;
    getline(schema, line);

    int colCount = 1;
    for(char c : line) if(c == ',') colCount++;

    if(values.size() != colCount) {
        cout << "Column count mismatch!\n";
        return;
    }

    ofstream file(tableName + "_data.txt", ios::app);

    for(int i = 0; i < values.size(); i++) {
        file << values[i];
        if(i != values.size()-1) file << ",";
    }
    file << endl;
}

// SELECT ALL (TABLE FORMAT)
void Database::selectAllFromTable(string tableName) {
    ifstream schemaFile(tableName + "_schema.txt");
    ifstream dataFile(tableName + "_data.txt");

    if(!dataFile) {
        cout << "Table does not exist!\n";
        return;
    }

    string schemaLine;
    vector<string> columns;

    if(getline(schemaFile, schemaLine)) {
        stringstream ss(schemaLine);
        string col;
        while(getline(ss, col, ',')) {
            columns.push_back(col);
        }
    }

    cout << "---------------------------------\n";
    for(string col : columns) {
        cout << setw(12) << col;
    }
    cout << "\n---------------------------------\n";

    string line;
    while(getline(dataFile, line)) {
        stringstream ss(line);
        string field;

        while(getline(ss, field, ',')) {
            cout << setw(12) << field;
        }
        cout << endl;
    }

    cout << "---------------------------------\n";
}

// SELECT WHERE
void Database::selectWhere(string tableName, string col, string op, string val) {
    ifstream file(tableName + "_data.txt");
    if(!file) {
        cout << "Table does not exist!\n";
        return;
    }

    auto colIndex = getColumnIndex(tableName);

    if(colIndex.find(col) == colIndex.end()) {
        cout << "Column not found!\n";
        return;
    }

    int idx = colIndex[col];
    string line;

    while(getline(file, line)) {
        stringstream ss(line);
        vector<string> row;
        string field;

        while(getline(ss, field, ',')) {
            row.push_back(field);
        }

        string cell = row[idx];
        bool condition = false;

        if(op == "=") {
            condition = (cell == val);
        }
        else if(op == ">" || op == "<") {
            try {
                int a = stoi(cell);
                int b = stoi(val);

                if(op == ">") condition = (a > b);
                if(op == "<") condition = (a < b);
            } catch(...) {
                cout << "Invalid numeric comparison!\n";
                return;
            }
        }

        if(condition) {
            for(string f : row) cout << setw(12) << f;
            cout << endl;
        }
    }
}

// UPDATE WHERE
void Database::updateWhere(string tableName, string col, string newVal, string condCol, string condVal) {
    ifstream file(tableName + "_data.txt");
    if(!file) {
        cout << "Table does not exist!\n";
        return;
    }

    vector<string> records;
    string line;

    auto colIndex = getColumnIndex(tableName);

    if(colIndex.find(col) == colIndex.end() || 
       colIndex.find(condCol) == colIndex.end()) {
        cout << "Column not found!\n";
        return;
    }

    int idx = colIndex[col];
    int condIdx = colIndex[condCol];

    while(getline(file, line)) {
        stringstream ss(line);
        vector<string> row;
        string field;

        while(getline(ss, field, ',')) {
            row.push_back(field);
        }

        if(row[condIdx] == condVal) {
            row[idx] = newVal;
        }

        string newLine = "";
        for(int i = 0; i < row.size(); i++) {
            newLine += row[i];
            if(i != row.size()-1) newLine += ",";
        }

        records.push_back(newLine);
    }

    file.close();

    ofstream out(tableName + "_data.txt");
    for(string r : records) out << r << endl;
}

// DELETE WHERE
void Database::deleteWhere(string tableName, string col, string val) {
    ifstream file(tableName + "_data.txt");
    if(!file) {
        cout << "Table does not exist!\n";
        return;
    }

    vector<string> records;
    string line;

    auto colIndex = getColumnIndex(tableName);

    if(colIndex.find(col) == colIndex.end()) {
        cout << "Column not found!\n";
        return;
    }

    int idx = colIndex[col];

    while(getline(file, line)) {
        stringstream ss(line);
        vector<string> row;
        string field;

        while(getline(ss, field, ',')) {
            row.push_back(field);
        }

        if(row[idx] != val) {
            records.push_back(line);
        }
    }

    file.close();

    ofstream out(tableName + "_data.txt");
    for(string r : records) out << r << endl;
}
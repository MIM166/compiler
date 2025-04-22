#ifndef SYMBOL_TABLE_H
#define SYMBOL_TABLE_H

#include <iostream>
#include <string>
#include <sstream>
#include <fstream>
using namespace std;

extern ofstream cc; // Declare the output file stream

class SymbolInfo {
private:
    string name;
    string type;
    SymbolInfo* next;

public:
    SymbolInfo(string name, string type) {
        this->name = name;
        this->type = type;
        this->next = nullptr;
    }

    string getName() {
        return name;
    }

    void setName(string name) {
        this->name = name;
    }

    string getType() {
        return type;
    }

    void setType(string type) {
        this->type = type;
    }

    SymbolInfo* getNext() {
        return next;
    }

    void setNext(SymbolInfo* nextSymbol) {
        this->next = nextSymbol;
    }

    ~SymbolInfo() {}
};

class ScopeTable {
private:
    SymbolInfo** table;
    int numBuckets;
    int id;
    ScopeTable* parentScope;

    unsigned int SDBMHash ( string str , unsigned int num_buckets ) {
         unsigned int hash = 0;
         unsigned int len = str. length ();
        
         for ( unsigned int i = 0; i < len ; i ++)
         {
         hash = (( str[i]) + ( hash << 6) + ( hash << 16) - hash ) %
         num_buckets ;
         }
        
         return hash ;
         }
    
    unsigned long long djb2Hash(string str) {
        unsigned long long hash = 5381;
        for (size_t i = 0; i < str.length(); i++) {
            char c = str[i];
            hash = ((hash << 5) + hash) + c;
        }
        return hash;
    }
    
    unsigned long long jenkinsHash(string str) {
        unsigned long hash = 0;
        for (size_t i = 0; i < str.length(); i++) {
            char c = str[i];
            hash += c;
            hash += (hash << 10);
            hash ^= (hash >> 6);
        }
        hash += (hash << 3);
        hash ^= (hash >> 11);
        hash += (hash << 15);
        return hash;
    }
    

public:
    ScopeTable(int n) {
        numBuckets = n;
        table = new SymbolInfo*[numBuckets];
        for (int i = 0; i < numBuckets; i++) {
            table[i] = nullptr;
        }
        parentScope = nullptr;
        id = 0;
    }

    ~ScopeTable() {
        for (int i = 0; i < numBuckets; i++) {
            SymbolInfo* curr = table[i];
            while (curr != nullptr) {
                SymbolInfo* temp = curr;
                curr = curr->getNext();
                delete temp;
            }
        }
        delete[] table;
    }

    void setParentScope(ScopeTable* parent) { parentScope = parent; }
    ScopeTable* getParentScope() const { return parentScope; }
    void setId(int i) { this->id = i; }
    int getId() const { return id; }

    bool insert(string name, string type) {
        int index = SDBMHash(name,numBuckets) % numBuckets + 1;
        SymbolInfo* head = table[index];
        int serial = 0;
        SymbolInfo* curr = head;
        SymbolInfo* prev = nullptr;
        while (curr != nullptr) {
            if (curr->getName() == name) {
                return false; // already exists
            }
            prev = curr;
            curr = curr->getNext();
        
        }

        SymbolInfo* newSymbol = new SymbolInfo(name, type);
        if (prev == nullptr) {
            table[index] = newSymbol;
        } else {
            prev->setNext(newSymbol);
        }
        return true;
    }
    int getSerial(string name){
        int index = SDBMHash(name,numBuckets) % numBuckets + 1;
        SymbolInfo* curr = table[index];
        int serial = 0;
        while (curr != nullptr) {
            if (curr->getName() == name) {
                return serial+1;
            }
            curr = curr->getNext();
            serial++;
        }
        return -1;

    }

    SymbolInfo* lookUp(string name) {
        int index = SDBMHash(name,numBuckets) % numBuckets + 1;
        SymbolInfo* curr = table[index];
        while (curr != nullptr) {
            
            if (curr->getName() == name) {
                return curr;
            }
            curr = curr->getNext();
        }
        return nullptr;
    }

    int getIndex(string name) {
        SymbolInfo* symbol = lookUp(name);
        if (symbol != nullptr) {
            int index = SDBMHash(name,numBuckets) % numBuckets  + 1;
            return index;
        }
        return -1;
    }

    bool deleteSymbol(string name) {
        int index = SDBMHash(name,numBuckets) % numBuckets + 1 ;
        SymbolInfo* curr = table[index];
        SymbolInfo* prev = nullptr;

        while (curr != nullptr) {
            if (curr->getName() == name) {
                if (prev == nullptr) {
                    table[index] = curr->getNext();
                } else {
                    prev->setNext(curr->getNext());
                }
                delete curr;
                return true;
            }
            prev = curr;
            curr = curr->getNext();
        }
        return false;
    }

    void print(int indent = 0) {
        cc << "\t";
        cc << "ScopeTable# " << this->id << endl;
        for (int i = 1; i <= numBuckets; i++) {
            
            for (int space = 0; space < indent; ++space) {
                cc << "\t";
            }
            cc << "\t" << i << "--> ";
            SymbolInfo* curr = table[i];
            
            while (curr != nullptr) {
                string name = curr->getName();
                string type = curr->getType();
                stringstream ss(type);
                string first_word;
                ss >> first_word;

                if (first_word == "FUNCTION") {
                    string returnType;
                    ss >> returnType;
                    string argType, formattedArgs;
                    bool first = true;

                    while (ss >> argType) {
                        if (!first) formattedArgs += ",";
                        formattedArgs += argType;
                        first = false;
                    }

                    cc << "<" << name << "," << first_word << "," << returnType << "<==(" << formattedArgs << ")> ";
                }
                else if (first_word == "STRUCT" || first_word == "UNION") {
                    string typeName, varName, formattedMembers;
                    bool first = true;

                    while (ss >> typeName >> varName) {
                        if (!first) formattedMembers += ",";
                        formattedMembers += "(" + typeName + "," + varName + ")";
                        first = false;
                    }

                    cc << "<" << name << "," << first_word << ",{" << formattedMembers << "}> ";
                }
                else {
                    cc << "<" << name << "," << type << "> ";
                }

                curr = curr->getNext();
            }
            cc << endl;
        }
    }
    

};

class SymboleTable {
    private:
        ScopeTable* currentScopeTable;
        int n;
        int Scope_id;
        
    public:
        SymboleTable(int n) {
            this->n = n;
            
            Scope_id = 0;
            //currentScopeTable->setId(Scope_id);
            enterScope();          //cout<<Scope_id << endl;
            
        }
        void enterScope() {
            ScopeTable* newScope = new ScopeTable(n);
            if (currentScopeTable != nullptr) {
                newScope->setParentScope(currentScopeTable);
            }
            currentScopeTable = newScope;
            Scope_id++;
            newScope->setId(Scope_id);
            currentScopeTable = newScope;
            cc << "\tScopeTable# " << currentScopeTable->getId() << " created" << endl;
            
            return;
        }

        void exitScope() {
            if (currentScopeTable == nullptr) return;
            ScopeTable* parent = currentScopeTable->getParentScope();
            int id = currentScopeTable->getId();
            
            if (parent != nullptr) {
                
                
                delete currentScopeTable;
                currentScopeTable = parent;
                cc << "\tScopeTable# " << id << " removed" << endl;
            }
            else{
                
            }
            
            return;
        }

        bool insert(string name, string type) {
            if (currentScopeTable == nullptr) {
                return false;
            }

            bool isSuccess = currentScopeTable->insert(name, type);
            if (isSuccess) {
                int index = currentScopeTable->getIndex(name);
                cc << "\tInserted in ScopeTable# " << currentScopeTable->getId() << " at position " << index << ", " << currentScopeTable -> getSerial(name) << endl;
                return true;
            }

            cc << "\t'" << name << "' already exists in the current ScopeTable" << endl;
            return false;
        }

        bool remove(string name) {
            if (currentScopeTable == nullptr) {
                return false;
            }
            int deleteId = currentScopeTable->getIndex(name);
            int deleteSerial = currentScopeTable->getSerial(name);
            bool isSuccess = currentScopeTable->deleteSymbol(name);
            if (isSuccess) {
                cc << "\tDeleted '" << name << "' from ScopeTable# " << currentScopeTable->getId()<< " at position " << deleteId<< ", " << deleteSerial << endl;
                return true;
            }

            cc << "\tNot found in the current ScopeTable" << endl;
            return false;
        }

        SymbolInfo* lookUp(string name) {
            ScopeTable* temp = currentScopeTable;
            while (temp != nullptr) {
                SymbolInfo* symbol = temp->lookUp(name);
                if (symbol != nullptr) {
                    int index = temp->getIndex(name);
                    cc << "\t'" << name << "' found in ScopeTable# " << temp->getId() << " at position " << index << ", " << temp -> getSerial(name) << endl;
                    return symbol;
                }
                temp = temp->getParentScope();
            }
            cc << "\t'" << name << "' not found in any of the ScopeTables" << endl;
            return nullptr;
        }

        void printCurrentScopeTable() {
            if (currentScopeTable != nullptr) {
                currentScopeTable->print();
            }
        }

        void printAllScopeTable() {
            ScopeTable* temp = currentScopeTable;
            int indentLevel = 0;

            while (temp != nullptr) {
                // Print indentation based on how deep this scope is
                for (int i = 0; i < indentLevel; ++i) {
                    cc << "\t";
                }

                // Pass the indent level to print to handle child indentation
                temp->print(indentLevel);

                temp = temp->getParentScope();
                indentLevel++;
            }
        }

        void quit() {
            if (currentScopeTable == nullptr) return;
            //cout<<currentScopeTable -> getId();
            while (currentScopeTable->getParentScope() != nullptr) {
                cout<< currentScopeTable -> getId();
                exitScope();
            }
            cout << currentScopeTable -> getId();
            cc << "\tScopeTable# 1 removed" << endl;
            ScopeTable* temp = currentScopeTable ;
            temp = nullptr;
            delete currentScopeTable;
            currentScopeTable = temp;
            return;
        }

        ~SymboleTable() {
            while (currentScopeTable != nullptr) {
                ScopeTable* temp = currentScopeTable;
                currentScopeTable = currentScopeTable->getParentScope();
                delete temp;
            }
        }
};
#endif // SYMBOL_TABLE_H
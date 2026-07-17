#include <iostream>
#include <string>
#include <fstream>
#include <sstream> 
using namespace std;

class SymbolInfo {
private:
    string name;
    string type;
    SymbolInfo* next;

public:
   

    // Parameterized constructor
    SymbolInfo(string name, string type) {
        this->name = name;
        this->type = type;
        this->next = nullptr;
    }

    // Getter and Setter for name
    string getName() {
        return name;
    }

    void setName(string name) {
        this->name = name;
    }

    // Getter and Setter for type
    string getType() {
        return type;
    }

    void setType(string type) {
        this->type = type;
    }

    // Getter and Setter for next
    SymbolInfo* getNext() {
        return next;
    }

    void setNext(SymbolInfo* nextSymbol) {

        this -> next = nextSymbol;
    }

    ~SymbolInfo() {
       
    }
};
class ScopeTable {
    private:
        SymbolInfo** table;
        int numBuckets;
        int id;
        ScopeTable* parentScope;
    
        unsigned long long sdbmHash(string str) {
            unsigned long long hash = 0;
            for (char c : str) {
                hash = c + (hash << 6) + (hash << 16) - hash;
            }
            return hash;
        }
        // DJB2 Hash Function
    unsigned long long djb2Hash(string str) {
        unsigned long long hash = 5381;
        for (char c : str) {
            hash = ((hash << 5) + hash) + c; // hash * 33 + c
        }
        return hash;
    }

    // Jenkins One-at-a-Time Hash
    unsigned long long jenkinsHash(string str) {
        unsigned long hash = 0;
        for (char c : str) {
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
            int index = sdbmHash(name) % numBuckets;
            SymbolInfo* head = table[index];
    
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
            prev -> setNext(newSymbol);
            return true;
        }
    
        SymbolInfo* lookUp(string name) {
            int index = sdbmHash(name) % numBuckets;
            SymbolInfo* curr = table[index];
            while (curr != nullptr) {
                if (curr->getName() == name) {
                    return curr;
                }
                curr = curr->getNext();
            }
            return nullptr;
        }
        int getIndex(string name){
            SymbolInfo* symbol = lookUp(name);
            if(symbol != nullptr){
                int index = sdbmHash(name) % numBuckets;
                return index;
            }
            return -1;
        }
       
    
        bool deleteSymbol(string name) {
            int index = sdbmHash(name) % numBuckets;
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
    
        void print() {
            
            
            for (int i = 0; i < numBuckets; i++) {
                cout << "\t" << i << "--> ";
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
        
                        cout << "<" << name << "," << first_word << "," << returnType << "<==>(" << formattedArgs << ")> ";
                    }
                    else if (first_word == "STRUCT" || first_word == "UNION") {
                        string typeName, varName, formattedMembers;
                        bool first = true;
        
                        while (ss >> typeName >> varName) {
                            if (!first) formattedMembers += ",";
                            formattedMembers += "(" + typeName + "," + varName + ")";
                            first = false;
                        }
        
                        cout << "<" << name << "," << first_word << ",{" << formattedMembers << "}> ";
                    }
                    else {
                        cout << "<" << name << "," << type << "> ";
                    }
        
                    curr = curr->getNext();
                }
                cout << endl;
            }
        }
        
    };
    class SymboleTable{
        private:
        ScopeTable* currentScopeTable;
        int n;
        int Scope_id;
        public:
        SymboleTable(int n){
            this->n = n;
            currentScopeTable = new ScopeTable(n);
            Scope_id = 1;
            currentScopeTable -> setId(Scope_id);
            currentScopeTable -> setParentScope(nullptr);
            cout << "    ScopeTable# " << currentScopeTable -> getId() << " created" << endl;
            
        }
        void enterScope(){
            
            ScopeTable* newScope = new ScopeTable(n);
            if(currentScopeTable != nullptr) {
                newScope -> setParentScope(currentScopeTable);
            }
            Scope_id++;
            newScope -> setId(Scope_id);
            currentScopeTable = newScope;
            return ;
            }
        void exitScope(){
            if(currentScopeTable == nullptr) return ;
            ScopeTable* parent = currentScopeTable -> getParentScope(); 
            int id = currentScopeTable -> getId();
            delete currentScopeTable;
            if(parent != nullptr) {
                currentScopeTable = parent;
            } 
            cout << "    ScopeTable# " << id << " removed" << endl;
            return ;
        }
        bool insert(string name, string type){
            if(currentScopeTable == nullptr) {
                return false;
            }

            bool isSuccess = currentScopeTable -> insert(name, type);
            if ( isSuccess ){
                int index =  currentScopeTable -> getIndex(name);
                cout << "    Inserted in ScopeTable# " << currentScopeTable -> getId()  <<" at position " << index << ", " << currentScopeTable -> getId() <<" " << endl ;
                return true;
            }
          
                cout << "    '" << name << "' already exists in the current ScopeTable" ;
                return false;
        }
        bool remove(string name){
            if(currentScopeTable == nullptr) {
                return false;
            }
            bool isSuccess = currentScopeTable -> deleteSymbol(name);
            if ( isSuccess ){
                cout << "    Deleted '" << name << "' from ScopeTable# " << currentScopeTable -> getId() << " at position " << currentScopeTable -> getIndex(name) << ", " << currentScopeTable -> getId() <<" " << endl;
                return true;
                }
            
                cout << "    Not found in the current ScopeTable";
                return false;  
            
        }
        SymbolInfo* lookUp(string name){
            ScopeTable* temp = currentScopeTable;
            while(temp != nullptr) {
                SymbolInfo* symbol = temp -> lookUp(name);
                if(symbol != nullptr) {

                    int index =  currentScopeTable -> getIndex(name);
                    cout << "    '" << name <<"' found in ScopeTable#" << currentScopeTable -> getId()  <<" at position " << index << ", " << currentScopeTable -> getId() <<" " << endl ;
            
                    return symbol;
                }
                temp = temp -> getParentScope();
            }
            cout << "    '" << name << "' not found in any of the ScopeTables";
            return nullptr;
        }
        
        void printCurrentScopeTable(){
            if(currentScopeTable != nullptr) {
                currentScopeTable -> print();
            }
        }
        void printAllScopeTable() {
            ScopeTable* temp = currentScopeTable;
            int indentLevel = 0;
        
            while (temp != nullptr) {
                // Print indentation based on how deep this scope is
                for (int i = 0; i < indentLevel; ++i) {
                    cout << "\t";
                }
        
                // Pass the indent level to print to handle child indentation
                temp->print();
                
                temp = temp->getParentScope();
                indentLevel++;
            }
            }
        
        void quit(){
            if(currentScopeTable == nullptr) return;
            while (currentScopeTable -> getParentScope() != nullptr) {
                ScopeTable* temp = currentScopeTable;
                currentScopeTable = currentScopeTable->getParentScope();
                delete temp;
            }
            delete currentScopeTable;
            cout << "    ScopeTable# 1 removed" << endl;
        }
        ~SymboleTable() {
            while (currentScopeTable != nullptr) {
                ScopeTable* temp = currentScopeTable;
                currentScopeTable = currentScopeTable->getParentScope();
                delete temp;
            }
        }




    };


#include <iostream>
#include <string>
#include <fstream>
#include <sstream>
#include "Symbole_Table.h" // make sure you have this header set up correctly
using namespace std;
int main(){
    ifstream inputFile("input.txt");
    ofstream outputFile("output.txt");
    if (!inputFile || !outputFile) {
        cerr << "Error opening input/output file." << endl;
        return 1;
    }
    int bucketCount;
    inputFile >> bucketCount;
    inputFile.ignore();
    SymboleTable table(bucketCount);
    string line;
    while (getline(inputFile, line)) {
        if (line.empty()) continue;
        stringstream ss(line);
        string command;
        ss >> command;
        string extra;
        if (command == "I") {
            string name;
            string type;
            ss >> name >> type;
            string complete_type ; 
            if( type == "FUNCTION"){
                string return_type;
                ss >> return_type;
                complete_type = type + " " + return_type;
                string arguement_type;
                while( ss >> arguement_type){
                    complete_type += " " + arguement_type;
                }

            }
            else if( type == "UNION" || type == "STRUCT" ){
                string type2 , name2 ;  
                complete_type = type;
                while ( ss >> type2 >> name2){
                    complete_type +=" " + type2 + " " + name2;
                }
                if ( type2 != "" && name2 == ""){
                    cout << "Number of parameters mismatch for the command I" ;
                    continue;
                }

            }
            else {
                complete_type = type;
            }
            table.insert(name, complete_type);
            
        }
        else if ( command == "L"){
            string name ;
            ss >> name ;
            if ( ss >> extra ){
                cout << "Number of parameters mismatch for the command L" ;
                continue;
            }
            table.lookUp(name);
        }
        else if( command == "D"){
            string name ;
            ss >> name ;
            if ( ss >> extra ){
                cout << "Number of parameters mismatch for the command D" ;
                continue;
            }
            table.remove(name);

        }
        else if ( command == "P"){
            string scope_print_style ;
            ss >> scope_print_style ;
            if( ss >> extra || scope_print_style != "A" || scope_print_style != "C"){
                cout << "Number of parameters mismatch for the command P" ;
                continue;
            }
            if ( scope_print_style == "A"){
                table.printAllScopeTable();
            }
            else if ( scope_print_style == "C"){
                table.printCurrentScopeTable();
            }

        }
        else if ( command == "S"){
            string extra;
            if( ss >> extra ){
                cout << "Number of parameters mismatch for the command S" ;
                continue;
            }
            table.enterScope();
        }
        else if( command == "E"){
            if( ss >> extra ){
                cout << "Number of parameters mismatch for the command E" ;
                continue;
            }
            table.exitScope();

        }
        else if ( command == "Q"){
            table.quit();
            break;
        }

        }
    }

#include <iostream>
#include <string>
#include <fstream>
#include <sstream>
#include "Symbole_Table2.h"
using namespace std;

ofstream cc("output2.txt");

int main() {

    ifstream inputFile("input.txt");

    if (!inputFile || !cc) {
        cerr << "Error opening input/output file." << endl;
        return 1;
    }

    int bucketCount;
    inputFile >> bucketCount;
    inputFile.ignore();
    SymboleTable table(bucketCount);
    //cc << "\tScopeTable# 1 created" << endl;
    string line;
    int line_count=0;
     while (getline(inputFile, line)) {
         line_count++;
         cc << "Cmd "<<line_count << ": " << line << endl; 
         if (line.empty()) continue;

         stringstream ss(line);
         string command;
         ss >> command;

        string extra;
        if (command == "I") {
            string name, type;
            ss >> name >> type;
            string complete_type;

            if (type == "FUNCTION") {
                string return_type;
                ss >> return_type;
                complete_type = type + " " + return_type;
                string argument_type;
                while (ss >> argument_type) {
                    complete_type += " " + argument_type;
                }
            } else if (type == "UNION" || type == "STRUCT") {
                string type2, name2;
                complete_type = type;
                while (ss >> type2 >> name2) {
                    complete_type += " " + type2 + " " + name2;
                }
                if (type2 != "" && name2 == "") {
                    cc << "\tNumber of parameters mismatch for the command I" << endl;
                    continue;
                }
            } else {
                complete_type = type;
            }

            table.insert(name, complete_type);
        }

        else if (command == "L") {
            string name;
            ss >> name;
            if (ss >> extra || name == "") {
                cc << "\tNumber of parameters mismatch for the command L" << endl;
                continue;
            }
            table.lookUp(name);
        }

        else if (command == "D") {
            string name;
            ss >> name;
            if (ss >> extra || name == "") {
                cc << "\tNumber of parameters mismatch for the command D" << endl;
                continue;
            }
            table.remove(name);
        }

        else if (command == "P") {
            string scope_print_style;
            ss >> scope_print_style;
            if (ss >> extra || (scope_print_style != "A" && scope_print_style != "C")) {
                cc << "\tNumber of parameters mismatch for the command P" << endl;
                continue;
            }
            if (scope_print_style == "A") {
                table.printAllScopeTable();
            } else if (scope_print_style == "C") {
                table.printCurrentScopeTable();
            }
        }

        else if (command == "S") {
            if (ss >> extra) {
                cc << "\tNumber of parameters mismatch for the command S" << endl;
                continue;
            }
            table.enterScope();
        }

        else if (command == "E") {
            if (ss >> extra) {
                cc << "\tNumber of parameters mismatch for the command E" << endl;
                continue;
            }
            table.exitScope();
        }

        else if (command == "Q") {
            table.quit();
            break;
        }
     }

    cc.close();
    return 0;
}

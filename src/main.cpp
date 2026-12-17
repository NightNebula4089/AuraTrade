#include <bits/stdc++.h>
#include "../include/itch/parser.hpp"

using namespace std;

int main(int argc, char **argv){
    
    if(argc < 2){
        cout << "Please provide a input file for the parser\n";
        return -1;
    }

    string filename = argv[1];
    Parser p(filename); 
    p.parse_file();
    return 0;

}
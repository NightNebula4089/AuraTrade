#include <bits/stdc++.h>

using namespace std;

enum class Side{
    Buy,
    Sell
};

enum messageType{
    S, // System event
    R, // Stock dirtectory
    H, // Stock trading action
    A, // Add order (without attribution)
    F, // Add order (with attribution)
    E, // order executed
    C, // order executed with price
    X, // order cancelled
    D, // order deleted 
    U, // order replaced
    P, // trade
    Q // cross trade
};



class Parser {
    public :
        Parser(string filename){

            #if defined(__BYTE_ORDER__) && __BYTE_ORDER__ == __ORDER_LITTLE_ENDIAN__
                little_endian = true;
            #elif defined(__BYTE_ORDER__) && __BYTE_ORDER__ == __ORDER_BIG_ENDIAN__
                little_endian = false; 
            #elif defined(__BYTE_ORDER__) && __BYTE_ORDER__ == __ORDER_PDP_ENDIAN__
                little_endian = false ; // Bro what ?
            #else
                #error "Unknown endianness"
            #endif

            file = filename;
            finished = false;
        } // constructor
        ~Parser(); // deconstructor
        void parse_file();
    private : 
        bool little_endian;
        string file;
        ifstream fileStream;
        bool finished;
        void parse_header();
        void parse_S();
        void parse_R();
        void parse_H();
        void parse_A();
        void parse_F();
        void parse_E();
        void parse_C();
        void parse_X();
        void parse_D();
        void parse_U();
        void parse_P();
        void parse_Q();
};

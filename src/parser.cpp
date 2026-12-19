#include "../include/itch/parser.hpp"

#define header_size 11

using namespace std;

Parser::~Parser() {
    // No dynamic memory allocated yet
}

void Parser::parse_file(){
    // TODO
    fileStream.open(file, ios::in | ios::binary);

    if(!fileStream){
        cerr << "Failed to open file " << file << "\n";
        return;
    }
    while(!finished){
        parse_header();
    }

}

void Parser::parse_header(){
    uint16_t msg_header_be; 
    uint16_t msg_header_le;
    if(fileStream.read(reinterpret_cast<char*>(&msg_header_be),2)){
        // swapping endianess for my x64 machine since it stores bytes in little endian and the itch files store bytes in big endia order
        msg_header_le = (msg_header_be << 8)|((msg_header_be & 0xFF00)>> 8);
        cout << "Number of bytes in the next payload : " << dec << msg_header_le << '\n';
    } else {
        finished = true;
    }
    vector<uint8_t> header(header_size); // headersized buffer;
    if(fileStream.read(reinterpret_cast<char*>(header.data()),header_size)){
            cout << "Stock Locate : " << hex << header[1] << hex << header[2] << "\n";
            cout << "Tracking number : " << hex << header[3] << header[4] << "\n";
            uint64_t timestamp = 0;
            for (size_t index = 5; index < header.size(); ++index) {
                timestamp = (timestamp << 8) | header[index];
            }
            cout << "Timestamp : " <<  dec << timestamp << '\n';
            switch(((char)header[0])){
                case A : parse_A(); break;
                // case F : parse_F(); break;
                // case E : parse_E(); break;
                // case C : parse_C(); break;
                // case X : parse_X(); break;
                // case D : parse_D(); break;
                // case U : parse_U(); break;
                // case P : parse_P(); break;
                // case Q : parse_Q(); break;
                // case S : parse_S(); break;
                // case R : parse_R(); break;
                // case H : parse_H(); break;
                default : {
                    vector<uint8_t> buffer(msg_header_le);
                    if(fileStream.read(reinterpret_cast<char*>(buffer.data()),msg_header_le - header_size)){
                        cout << "Non supported message type : " << header[0] <<  " of length " << dec << msg_header_le <<" bytes \n";
                    }
                    break;
                }
            }
    } else {
        finished = true;
    }
}

void Parser::parse_A(){
    // Parse add order with no MPID attribution
    vector<uint8_t> add_order(36-header_size); // TODO : define the sizes somewhere
    if(fileStream.read(reinterpret_cast<char*>(add_order.data()),36-header_size)){
        uint64_t order_ref; 
        memcpy(&order_ref,add_order.data(),8);
        cout << "Order reference number : " << dec << order_ref << "\n";
        cout << "Order type : " << (static_cast<char>(add_order[9])) << "\n";
        uint32_t shares;
        memcpy(&shares,add_order.data()+10,4);
        cout << "Shares : " << dec << shares << '\n';
        string_view sv(reinterpret_cast<char*>(&add_order[14]),8);
        cout << "Stock : " << sv << '\n';
        double val;
        memcpy(&val,add_order.data()+22,8);
        cout << "Price : " << fixed << setprecision(4) << val << '\n';
    }
}


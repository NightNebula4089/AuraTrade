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
        msg_header_le = little_endian ? (msg_header_be << 8)|((msg_header_be & 0xFF00)>> 8) : msg_header_be;
        cout << "Number of bytes in the next payload : " << dec << msg_header_le << '\n';
    } else {
        finished = true;
    }
    vector<uint8_t> header(header_size); // headersized buffer;
    if(fileStream.read(reinterpret_cast<char*>(header.data()),header_size)){
            uint16_t stock_locate;
            memcpy(&stock_locate,header.data()+1,2);
            if(little_endian) stock_locate = __builtin_bswap16(stock_locate);
            cout << "Stock Locate : " << dec << stock_locate << "\n";
            cout << "Tracking number : " << hex << header[3] << header[4] << "\n";
            uint64_t timestamp = 0;
            for (size_t index = 5; index < header.size(); ++index) {
                timestamp = (timestamp << 8) | header[index];
            }
            cout << "Timestamp : " <<  dec << timestamp << '\n';
            switch(((char)header[0])){
                case 'A' : parse_A(); break;
                case 'F' : parse_F(); break;
                case 'E' : parse_E(); break;
                case 'C' : parse_C(); break;
                case 'X' : parse_X(); break;
                case 'D' : parse_D(); break;
                case 'U' : parse_U(); break;
                // case P : parse_P(); break;
                // case Q : parse_Q(); break;
                // case S : parse_S(); break;
                // case R : parse_R(); break;
                // case H : parse_H(); break;
                default : {
                    vector<uint8_t> buffer(msg_header_le);
                    if(fileStream.read(reinterpret_cast<char*>(buffer.data()),msg_header_le - header_size)){
                        cout << "Non supported message type : " << header[0] <<  " of length " << dec << msg_header_le <<" bytes \n";
                        cout << '\n';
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
        if(little_endian) order_ref = __builtin_bswap64(order_ref);
        cout << "Order reference number : " << dec << order_ref << "\n";
        cout << "Order type : " << (static_cast<char>(add_order[8])) << "\n";
        uint32_t shares;
        memcpy(&shares,add_order.data()+9,4);
        if(little_endian) shares = __builtin_bswap32(shares);
        cout << "Shares : " << dec << shares << '\n';
        string_view sv(reinterpret_cast<char*>(&add_order[13]),8);
        cout << "Stock : " << sv << '\n';
        uint32_t val;
        memcpy(&val,add_order.data()+21,4);
        if(little_endian) val = __builtin_bswap32(val);
        cout << "Price : " << fixed << setprecision(4) << val / 10000.0 << '\n';
        cout << "\n";
    }
}

void Parser::parse_F(){
    vector<uint8_t> add_order(40-header_size); // TODO : define the sizes somewhere
    if(fileStream.read(reinterpret_cast<char*>(add_order.data()),40-header_size)){
        uint64_t order_ref; 
        memcpy(&order_ref,add_order.data(),8);
        if(little_endian) order_ref = __builtin_bswap64(order_ref);
        cout << "Order reference number : " << dec << order_ref << "\n";
        cout << "Order type : " << (static_cast<char>(add_order[8])) << "\n";
        uint32_t shares;
        memcpy(&shares,add_order.data()+9,4);
        if(little_endian) shares = __builtin_bswap32(shares);
        cout << "Shares : " << dec << shares << '\n';
        string_view sv(reinterpret_cast<char*>(&add_order[13]),8);
        cout << "Stock : " << sv << '\n';
        uint32_t val;
        memcpy(&val,add_order.data()+21,4);
        if(little_endian) val = __builtin_bswap32(val);
        cout << "Price : " << fixed << setprecision(4) << val / 10000.0 << '\n';
        string_view attribution(reinterpret_cast<char*>(&add_order[25]),4);
        cout << "Attribution :" << attribution << '\n';
        cout << "\n";
    }
}

void Parser::parse_E(){
    vector<uint8_t> modify_order(31-header_size); 
    if(fileStream.read(reinterpret_cast<char*>(modify_order.data()),31-header_size)){
        uint64_t order_ref;
        memcpy(&order_ref,modify_order.data(),8);
        if(little_endian) order_ref = __builtin_bswap64(order_ref);
        cout << "Order reference number : " << dec << order_ref << "\n";
        uint32_t shares;
        memcpy(&shares,modify_order.data()+8,4);
        if(little_endian) shares = __builtin_bswap32(shares);
        cout << "Number of shares executed : " << shares << '\n';
        uint64_t matchnumber;
        memcpy(&matchnumber,modify_order.data()+12,8);
        if(little_endian) matchnumber = __builtin_bswap64(matchnumber);
        cout << "Match number : " << matchnumber << '\n';
        cout << "\n";
    }
}

void Parser::parse_C(){
    vector<uint8_t> modify_order(36-header_size); 
    if(fileStream.read(reinterpret_cast<char*>(modify_order.data()),36-header_size)){
        uint64_t order_ref;
        memcpy(&order_ref,modify_order.data(),8);
        if(little_endian) order_ref = __builtin_bswap64(order_ref);
        cout << "Order reference number : " << dec << order_ref << "\n";
        uint32_t shares;
        memcpy(&shares,modify_order.data()+8,4);
        if(little_endian) shares = __builtin_bswap32(shares);
        cout << "Number of shares executed : " << shares << '\n';
        uint64_t matchnumber;
        memcpy(&matchnumber,modify_order.data()+12,8);
        if(little_endian) matchnumber = __builtin_bswap64(matchnumber);
        cout << "Match number : " << matchnumber << '\n';
        cout << "Printable : " << (static_cast<char>(modify_order[20])) << '\n';
        uint32_t execution_price;
        memcpy(&execution_price,modify_order.data()+21,4);
        if(little_endian) execution_price = __builtin_bswap32(execution_price);
        cout << "Execution price : " << fixed << setprecision(4) << execution_price / 10000.0 << '\n'; 
        cout << "\n";
    }
}


void Parser::parse_X(){
    vector<uint8_t> modify_order(23-header_size); 
    if(fileStream.read(reinterpret_cast<char*>(modify_order.data()),23-header_size)){
        uint64_t order_ref;
        memcpy(&order_ref,modify_order.data(),8);
        if(little_endian) order_ref = __builtin_bswap64(order_ref);
        cout << "Order reference number : " << dec << order_ref << "\n";
        uint32_t shares;
        memcpy(&shares,modify_order.data()+8,4);
        if(little_endian) shares = __builtin_bswap32(shares);
        cout << "Number of shares cancelled : " << shares << '\n';
        cout << "\n";
    }
}

void Parser::parse_D(){
    vector<uint8_t> order_deleted(19-header_size);
    if(fileStream.read(reinterpret_cast<char*>(order_deleted.data()),19-header_size)){
        uint64_t order_ref;
        memcpy(&order_ref,order_deleted.data(),8);
        if(little_endian) order_ref = __builtin_bswap64(order_ref);
        cout << "Delete order reference : " << dec << order_ref << '\n';
        cout << "\n";
    }
}

void Parser::parse_U(){
    vector<uint8_t> order_replaced(35-header_size);
    if(fileStream.read(reinterpret_cast<char*>(order_replaced.data()),35-header_size)){
        uint64_t order_ref;
        uint64_t new_order_ref;
        memcpy(&order_ref,order_replaced.data(),8);
        if(little_endian) order_ref = __builtin_bswap64(order_ref);
        memcpy(&new_order_ref,order_replaced.data()+8,8);
        if(little_endian) new_order_ref = __builtin_bswap64(new_order_ref);
        cout << "Original Order reference : " << dec << order_ref << '\n';
        cout << "New Order reference : " << dec << new_order_ref << '\n';
        uint32_t shares,price;
        memcpy(&shares,order_replaced.data()+16,4);
        if(little_endian) shares = __builtin_bswap32(shares);
        memcpy(&price,order_replaced.data()+20,4);
        if(little_endian) price = __builtin_bswap32(price);
        cout << "Shares : " << shares << '\n';
        cout << "Price : " << fixed << setprecision(4) << price / 10000.0 << '\n';
        cout << "\n";
    }
}




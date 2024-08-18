#include <iostream>
#include <string>
#include <fstream>
#include <cstring>
#include <vector>
#include <algorithm>
#include <unordered_map>
#include <cctype>
#include <utility>
#include <typeinfo>
#include <multimap>

enum class ActionType{
    New,
    Amend,
    Cancel,
    Match,
    Query,
    Error
};
enum class OrderType{
    Market,
    Limit,
    IOC,
    Error
};
enum class Side{
    Buy,
    Sell,
    Error
};
ActionType getActiontype(const char* c)
{
   switch(*c){
       case 'N' : return ActionType::New;
       case 'A' : return ActionType::Amend;
       case 'X' : return ActionType::Cancel;
       case 'M' : return ActionType::Match;
       case 'Q' : return ActionType::Query;
       default : return ActionType::Error;
   }
}
OrderType getOrderType(const char* c)
{
    switch(*c){
        case 'M' : return OrderType::Market;
        case 'L' : return OrderType::Limit;
        case 'I' : return OrderType::IOC;
        default : return OrderType::Error;
    }
}
Side getSide(const char* c)
{
    switch(*c){
        case 'B' : return Side::Buy;
        case 'S' : return Side::Sell;
        default : return Side::Error;
    }
}
struct message{
    ActionType actionType{};
    unsigned long orderId{};
    int timestamp{};
    std::string symbol{};
    OrderType orderType{};
    Side side{};
    double price{};
    unsigned long quantity{}; 
};
class Message{
std::unordered_map<unsigned int,message> m1{};
protected:
void display(const message& msg)
{
   std::cout << static_cast<int>(msg.actionType) << " " << msg.orderId 
             << msg.timestamp  << " " << msg.symbol
             << static_cast<int>(msg.orderType)  << " " << static_cast<int>(msg.side)
             << msg.price      << " " << msg.quantity << '\n';
}
void displayMap(){
    for(auto itr=m1.begin();itr!=m1.end();++itr)
    {
        std::cout << itr->first << '\n';
        display(itr->second);
    }
}
bool checkDigit(std::string& s){
    for(char ch : s)
    {
        if(!std::isdigit(ch) || ch =='.')
        return false;
    }
    return true;
}
public:
Message()=default;
~Message()=default;
template <typename T>
auto convert(std::string& s) {
    T num = 0;
    int length = s.length();
    
    if(!checkDigit(s)) return T(-1);
    for(int i=0;i<length;i++)
    {
         num = num*10 + (int(s[i])-48);
    }
   

    return num;
}
template <ActionType type>
std::vector<std::string> parseMessage(std::string& s);
template <ActionType type>
bool processMessage(std::string& query);
template <ActionType type>
std::string onMessage(std::string& query);
};
template <>
std::vector<std::string> Message::parseMessage<ActionType::New>(std::string& s)
{
    std::vector<std::string> vec{};
    std::string delimiter_char = ",";
    size_t pos = 0;
    std::string token;
    while ((pos = s.find(delimiter_char)) != std::string::npos) 
    {
        token = s.substr(0, pos);
        vec.push_back(token);
        s.erase(0, pos + delimiter_char.length());
    }
    vec.push_back(s);

    return vec;
}
template <>
bool Message::processMessage<ActionType::New>(std::string& query){
    std::vector<std::string> vec = Message::parseMessage<ActionType::New>(query);
    message msg{};
    msg.actionType = getActiontype(vec[0].c_str());
    msg.orderId = convert<unsigned long>(vec[1]);
    msg.timestamp = convert<int>(vec[2]);
    msg.symbol = vec[3];
    msg.orderType = getOrderType(vec[4].c_str());
    msg.side = getSide(vec[5].c_str());
    msg.price = std::stod(vec[6]);
    msg.quantity = convert<unsigned long>(vec[7]);;
    
    if(m1.find(msg.orderId) != m1.end())
    return false;
    if((msg.actionType == ActionType::Error) || (msg.orderType == OrderType::Error) || (msg.side == Side::Error))
    return false;
    if(msg.orderId == -1 || msg.quantity == -1 || msg.timestamp == -1)
    return false;
    
    
    m1.try_emplace(msg.orderId,msg);
    display(msg);
    return true;
}
template <>
std::string Message::onMessage<ActionType::New>(std::string& query)
{
    
    if(Message::processMessage<ActionType::New>(query))
    return "Accept";
    else
    return "Not Accept";
}
int main()
{
    std::string query{"N,2x,0000002,XYZ,L,B,104.53,100.60"};
    Message Msg;
    std::cout << Msg.onMessage<ActionType::New>(query) << '\n';
    return 0;
}
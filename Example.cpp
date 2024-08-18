#include <iostream>
#include <string>
#include <vector>
#include <algorithm>
#include <unordered_map>

using namespace std;

enum class Action{
    New,
    Amend,
    Cancel,
    Match,
    Query,
};
struct message{
    char actionType{};
    unsigned long orderId{};
    int timestamp{};
    string symbol{};
    char orderType{};
    char side{};
    double price{};
    unsigned long quantity{}; 
};
template <typename Action>
class Message{
    std::unordered_map<unsigned long,message> map1{};
    public:
    Message()=default;
    ~Message()=default;
    vector<string> parse(const std::string& q)
    {
        
        return vec;
    }
    template <typename Action>
    const message& parseMessage(const std::string& query);
    template <typename Action>
    bool processMessage(const std::string& query);
    template <typename Action>
    void onMessage(const message& msg);
};

template <>
message Message::parseMessage<Action::New>(const std::string& query)
{
    vector<string> vec{};
    std::string delimiter_char = ",";
    size_t pos = 0;
    std::string token;
    while ((pos = s.find(delimiter_char)) != std::string::npos) 
    {
        token = s.substr(0, pos);
        //std::cout << token << std::endl;
        vec.push_back(token);
        s.erase(0, pos + delimiter_char.length());
    }
    message msg{};
    msg.actionType = vec[0];
    msg.orderId = stoul(vec[1].c_str());
    msg.timestamp = stoi(vec[2].c_str());
    msg.symbol = vec[3];
    msg.orderType = vec[4];
    msg.side = vec[5];
    msg.price = stod(vec[6].c_str());
    msg.quantity = stoul(vec[7].c_str());

    return message;
}
template <>
bool Message::processMessage<Action::New>(const std::string& query)
{
    message msg = parseMessage<Action::New>(query);
    if(std::find(m1.begin(),m1.end(),msg.order_id) != m1.end())
    return false;
    

}
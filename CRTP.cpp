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

class Order
{
    virtual void place_order(){}
};
class SpecificOrder : public Order
{
    virtual void place_order() override{
        // specific implementation
    }
};

template <typename actual_type>
class Order{
    void place_order(){
        static_cast<actual_type*>(this)->actual_place();
    }
    void actual_place()
    {
        //Generic Implementation...
        //Execution of Order
    }
};
class AddOrder : public Order<AddOrder>
{
    void actual_place(){
        //specific implementation for adding order...
    }
}
class ReplaceOrder : public Order<ReplaceOrder>
{
    void actual_place(){
        //specific implementation for replacing order...
    }
}
class ReduceOrder : public Order<ReduceOrder>
{
    void actual_place(){
        //specific implementation for reducing order...
    }
}
class CancelOrder : public Order<CancelOrder>
{
    void actual_place(){
        //specific implementation for cancel order
    }
}
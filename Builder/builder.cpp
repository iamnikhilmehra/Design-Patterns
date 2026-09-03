#include<bits/stdc++.h>
using namespace std;

class BurgerMeal{
    //Required
    private:
        const string bunType;
        const string patty;
    
    //Optional
        const string side;
        const bool hasCheese;
        const vector<string> toppings;
        const string drink;
        
    //Private constructor
    
        BurgerMeal(const class BurgerBuilder& builder)
           :bunType(builder.bunType),
            patty(builder.patty),
            side(builder.side),
            hasCheese(builder.hasCheese),
            toppings(builder.toppings),
            drink(builder.drink){
        }
    
    public:
        class BurgerBuilder{
            //Required
            private:
               string bunType;
               string patty;
            
            //Optional
                string side;
                bool hasCheese;
                vector<string> toppings;
                string drink;
                
                
            public:
                friend class BurgerMeal;

                BurgerBuilder(string bunType, string patty){
                    this -> bunType = bunType;
                    this -> patty = patty;
                }
                
                BurgerBuilder& hasCheese(bool hasCheese){
                    this -> hasCheese = hasCheese;
                    return *this;
                }
                
                BurgerBuilder& withToppings(vector<string> &toppings){
                    this -> toppings = toppings;
                    return *this;
                }
                BurgerBuilder& withDrink(string drink){
                    this -> drink = drink;
                    return *this;
                }
                BurgerBuilder& withSide(string side){
                    this -> side = side;
                    return *this;
                }
                BurgerMeal build(){
                    return BurgerMeal(*this);
                }
        };
};


int main(){
    BurgerMeal burgerMeal = BurgerMeal::BurgerBuilder("Wheat", "Veg").build();
    BurgerMeal burgerMealWithCheese = BurgerMeal::BurgerBuilder("Wheat", "Veg").withCheese(true).build();
    
    
    return 0;
}

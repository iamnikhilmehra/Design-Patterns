import java.util.*;
import java.lang.*;
import java.io.*;


class BurgerMeal{
    //Required
    private final String bunType;
    private final String patty;
    
    //Optional
    private final boolean hasCheese;
    private final List<String> toppings;
    private final String side;
    private final String drink;
    
    //private constructor
    private BurgerMeal(BurgerBuilder builder){
        this.bunType = builder.bunType;
        this.patty = builder.patty;
        this.hasCheese = builder.hasCheese;
        // defensive copy: otherwise the caller can still change the list after build()
        this.toppings = builder.toppings == null ? List.of() : List.copyOf(builder.toppings);
        this.side = builder.side;
        this.drink = builder.drink;
    }
    
    public static class BurgerBuilder{
        //Required
        private String bunType;
        private String patty;
        
        //Optional
        private boolean hasCheese;
        private List<String> toppings;
        private String side;
        private String drink;
        
        public BurgerBuilder(String bunType, String patty){
            this.bunType = bunType;
            this.patty = patty;
        }
        
        public BurgerBuilder withCheese(boolean hasCheese){
            this.hasCheese = hasCheese;
            return this;
        }   
        public BurgerBuilder withToppings(List<String> toppings){
            this.toppings = toppings;
            return this;
        }
        public BurgerBuilder withSide(String side){
            this.side = side;
            return this;
        }
        public BurgerBuilder withDrink(String drink){
            this.drink = drink;
            return this;
        }
        public BurgerMeal build(){
            return new BurgerMeal(this);
        }
    }
}


class Main
{
	public static void main (String[] args) throws java.lang.Exception
	{
	    //without .build() it gives me object of BurgerBuild class
	    //with .build() it gives me object of BurgerMeal class 
        BurgerMeal burgerMeal = new BurgerMeal.BurgerBuilder("wheat", "veg").build();
        BurgerMeal burgerMealWithCheese = new BurgerMeal.BurgerBuilder("wheat", "veg").withCheese(true).build();
        BurgerMeal burgerMealWithSide = new BurgerMeal.BurgerBuilder("wheat", "veg").withSide("Fries").build();
        
	}
}

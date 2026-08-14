#include <iostream>
#include "FoodDeliverySystem.h"
#include "UserInterface.h"

int main() {
    FoodDeliverySystem system;
    UserInterface ui(system);
    
    ui.run();
    
    return 0;
}

/*
 * =============================================
 *  Grocery Mart Billing System
 *  Instructor: Umar Khalil
 * =============================================
 */

#include <iostream>
#include <string>
#include <iomanip>
using namespace std;

// ---------------------------------------------
//  Global Customer Data
// ---------------------------------------------
string customerName;
string customerId;
string customerType;
string paymentMethod;

// 1D Arrays: grocery item names and prices
string itemNames[8]  = {"Rice 1 KG", "Sugar 1 KG", "Cooking Oil 1 Litre",
                        "Milk Pack", "Tea Pack",    "Flour 5 KG",
                        "Eggs Dozen", "Detergent"};
double itemPrices[8] = {350, 180, 580, 220, 450, 950, 320, 600};

// Cart storage
int cartItems[100];
int cartQty[100];
int totalCartItems = 0;

// ---------------------------------------------
//  FUNCTION PROTOTYPES
// ---------------------------------------------
void   registerCustomer();
void   displayGroceryList();
void   addItemsToCart();
double calculateGrossBill();
double calculateSalesTax(double grossBill);
double calculateMembershipDiscount(double grossBill);
double calculateBillAmountDiscount(double grossBill);
double calculateCardCharges(double totalBill);
double calculateLoyaltyPoints(double totalBill);
double redeemLoyaltyPoints(double totalBill);
void   displayFinalBill();
void   displayCustomerDetails();
bool   displayMenu();

// ---------------------------------------------
//  1. REGISTER CUSTOMER
// ---------------------------------------------
void registerCustomer() {

    cout << "=====GROCERY MART CUSTOMER REGISTRATION ======"<<endl;

    cout << "Enter Customer Name : ";
    cin  >> customerName;

    cout << "Enter Customer ID   : ";
    cin  >> customerId;

    int typeChoice;
    cout << "Customer Type      (press 1 for regular press 2 for member)"<<endl;
    cin  >> typeChoice;

    if (typeChoice == 1)
        customerType = "Regular";
    else if (typeChoice == 2)
        customerType = "Member";
    else
        cout << "Invalid" << endl;

    int payChoice;
    cout << "Payment Method(press 1 for cash press 2 for card)" << endl;
    cin  >> payChoice;

    if (payChoice == 1)
        paymentMethod = "Cash";
    else
        paymentMethod = "Card";

    cout << "=== Registration Successful ===" << endl;
}

// ---------------------------------------------
//  2. DISPLAY GROCERY LIST
// ---------------------------------------------
void displayGroceryList() {

    cout << "========GROCERY ITEMS======="<<endl;

    cout << " 1. Rice 1 KG              Rs. 350"<<endl;
    cout << " 2. Sugar 1 KG             Rs. 180"<<endl;
    cout << " 3. Cooking Oil 1 Litre    Rs. 580"<<endl;
    cout << " 4. Milk Pack              Rs. 220"<<endl;
    cout << " 5. Tea Pack               Rs. 450"<<endl;
    cout << " 6. Flour 5 KG             Rs. 950"<<endl;
    cout << " 7. Eggs Dozen             Rs. 320"<<endl;
    cout << " 8. Detergent              Rs. 600"<<endl;
    cout << " (Items 1-7 Food  |  Item 8 Non-Food)"<<endl;

}
// ---------------------------------------------
//  3. ADD ITEMS TO CART
// ---------------------------------------------
void addItemsToCart() {
    displayGroceryList();

    cout << "===Add Items to Cart==="<<endl;
    cout << "Enter 0 when done "<<endl;

    int itemChoice;
    while (true) {
        cout << "Enter Item No (1-8) ";
        cin  >> itemChoice;

        if (itemChoice == 0)
            break;

        if (itemChoice < 1 || itemChoice > 8) {
            cout << "Invalid Enter 1-8 or 0 to stop" << endl;
            continue;
        }

        int qty;
        cout << "Enter Quantity      : ";
        cin  >> qty;

        while (qty <= 0) {
            cout << "Invalid Enter at least 1 ";
            cin  >> qty;
        }

        cartItems[totalCartItems] = itemChoice;
        cartQty[totalCartItems]   = qty;
        totalCartItems++;

        cout << "  Added: " << itemNames[itemChoice - 1]
             << " x" << qty << "\n";
    }

    cout << "  Items added to cart  "<<endl;
}

// ---------------------------------------------
//  4. CALCULATE GROSS BILL
// ---------------------------------------------
double calculateGrossBill() {
    double total = 0;
    int i = 0;
    while (i < totalCartItems) {
        int    itemIndex = cartItems[i] - 1;
        double price     = itemPrices[itemIndex];
        int    qty       = cartQty[i];
        total = total + (price * qty);
        i++;
    }
    return total;
}

// ---------------------------------------------
//  5. CALCULATE SALES TAX
// ---------------------------------------------
double calculateSalesTax(double grossBill) {
    double foodTotal    = 0;
    double nonFoodTotal = 0;

    int i = 0;
    while (i < totalCartItems) {
        int    itemIndex = cartItems[i] - 1;
        double price     = itemPrices[itemIndex];
        int    qty       = cartQty[i];

        if (cartItems[i] <= 7)
            foodTotal = foodTotal + (price * qty);
        else
            nonFoodTotal = nonFoodTotal + (price * qty);

        i++;
    }

    double tax = (foodTotal * 5 / 100) + (nonFoodTotal * 10 / 100);
    return tax;
}

// ---------------------------------------------
//  6. CALCULATE MEMBERSHIP DISCOUNT
// ---------------------------------------------
double calculateMembershipDiscount(double grossBill) {
    double discount;
    if (customerType == "Member")
        discount = grossBill * 7 / 100;
    else
        discount = 0;
    return discount;
}

// ---------------------------------------------
//  7. CALCULATE BILL AMOUNT DISCOUNT
// ---------------------------------------------
double calculateBillAmountDiscount(double grossBill) {
    double discount;
    if (grossBill >= 5000 && grossBill <= 10000)
        discount = grossBill * 5 / 100;
    else if (grossBill > 10000)
        discount = grossBill * 10 / 100;
    else
        discount = 0;
    return discount;
}

// ---------------------------------------------
//  8. CALCULATE CARD CHARGES
// ---------------------------------------------
double calculateCardCharges(double totalBill) {
    double cardCharges;
    if (paymentMethod == "Card")
        cardCharges = totalBill * 2 / 100;
    else
        cardCharges = 0;
    return cardCharges;
}

// ---------------------------------------------
//  10. CALCULATE LOYALTY POINTS
// ---------------------------------------------
double calculateLoyaltyPoints(double totalBill) {
    double loyaltyPoints = totalBill / 100;
    return loyaltyPoints;
}

// ---------------------------------------------
//  11. REDEEM LOYALTY POINTS
// ---------------------------------------------
double redeemLoyaltyPoints(double totalBill) {
    double newPoints = calculateLoyaltyPoints(totalBill);
    double existingPoints;

    cout << "Generated Loyalty Points          " << newPoints <<endl;
    cout << "Enter Your Existing Loyalty Points"<<endl;
    cout << "(Enter 0 if new user)     ";
    cin  >> existingPoints;

    double updatedPoints = newPoints + existingPoints;
    cout << "Loyalty Points after Purchase    : " << updatedPoints <<endl;

    int redeemChoice;
    cout << "Press 1 to Redeem Loyalty Points"<<endl;
    cout << "Press 2 to Continue ";
    cin  >> redeemChoice;

    if (redeemChoice == 1) {
        totalBill = totalBill - updatedPoints;
        cout << " Loyalty Points Redeemed Rs " << updatedPoints << " deducted"<<endl;
    }

    return totalBill;
}

// ---------------------------------------------
//  9. DISPLAY FINAL BILL
// ---------------------------------------------
void displayFinalBill() {
    if (totalCartItems == 0) {
        cout << "Cart is empty Add items first"<<endl;
        return;
    }

    double grossBill          = calculateGrossBill();
    double salesTax           = calculateSalesTax(grossBill);
    double membershipDiscount = calculateMembershipDiscount(grossBill);
    double billDiscount       = calculateBillAmountDiscount(grossBill);
    double totalBeforeCard    = grossBill + salesTax
                                - membershipDiscount - billDiscount;
    double cardCharges        = calculateCardCharges(totalBeforeCard);
    double totalPayable       = totalBeforeCard + cardCharges;

    cout << fixed << setprecision(2);
    cout << "========== GROCERY MART BILL =========="<<endl;
    cout << "Customer Name      : " << customerName << endl;
    cout << "Customer ID        : " << customerId << endl;
    cout << "Customer Type      : " << customerType << endl;
    cout << "Payment Method     : " << paymentMethod << endl;
    
    cout << "Items in Cart "<<endl;

    int i = 0;
    while (i < totalCartItems) {
        int    itemIndex = cartItems[i] - 1;
        double price     = itemPrices[itemIndex];
        int    qty       = cartQty[i];
        cout << "  " << itemNames[itemIndex]
             << " x" << qty
             << " = Rs. " << (price * qty) <<endl;
        i++;
    }

 
    cout << "Gross Bill          Rs " << grossBill          << endl;
    cout << "Sales Tax           Rs " << salesTax           << endl;
    cout << "Membership Discount Rs " << membershipDiscount << endl;
    cout << "Bill Discount       Rs " << billDiscount       << endl;
    cout << "Card Charges        Rs " << cardCharges        << endl;
    

    totalPayable = redeemLoyaltyPoints(totalPayable);

    
    cout << "Total Payable      : Rs " << totalPayable << endl;
    
    cout << "      Thank You For Shopping :)        "<<endl;
    
}

// ---------------------------------------------
//  DISPLAY CUSTOMER DETAILS
// ---------------------------------------------
void displayCustomerDetails() {
    cout << "\n======== CUSTOMER DETAILS ========\n";
    cout << "Customer Name   : " << customerName   <<endl;
    cout << "Customer ID     : " << customerId     <<endl;
    cout << "Customer Type   : " << customerType   <<endl;
    cout << "Payment Method  : " << paymentMethod  <<endl;
}

// ---------------------------------------------
//  DISPLAY MENU
// ---------------------------------------------
bool displayMenu() {
    cout << " ====GROCERY MART MAIN MENU ====="<<endl;
    cout << "  1. View Grocery Items\n";
    cout << "  2. Add Items to Cart"<<endl;
    cout << "  3. Calculate Bill"<<endl;
    cout << "  4. View Customer Details"<<endl;
    cout << "  5. Exit"<<endl;
    cout << "Enter your choice: ";

    int choice;
    cin >> choice;

    if (choice == 1)
        displayGroceryList();
    else if (choice == 2)
        addItemsToCart();
    else if (choice == 3)
        displayFinalBill();
    else if (choice == 4)
        displayCustomerDetails();
    else if (choice == 5) {
        cout << "Thank you for shopping! Goodbye"<<endl;
        return false;
    }
    else
        cout << "Invalid choice! Enter 1-5"<<endl;

    return true;
}

int main() {
    registerCustomer();
    while (displayMenu());
    return 0;
}

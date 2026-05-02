#include <iostream>
#include <fstream>
#include <random>
#include <iomanip>
#include <string>

int main() {
    std::ofstream outFile("../data/data.csv");
    if (!outFile.is_open()) {
        std::cerr << "Error: Could not open file.\n";
        return 1;
    }

    // the Header
    outFile << "Timestamp_ns,Action,OrderID,Side,Price,Quantity\n";

    // Setup Random Number Generators
    std::random_device rd;
    std::mt19937 gen(rd());
    
    // Simulating a stock hovering around $150.00
    std::normal_distribution<> priceDist(150.00, 0.50); 
    std::uniform_int_distribution<> qtyDist(1, 10);      // Lots of 100 shares (1=100, 2=200...)
    std::uniform_int_distribution<> actionDist(1, 100);  // 80% Add, 20% Cancel
    std::uniform_int_distribution<> sideDist(0, 1);      // 0=BUY, 1=SELL

    uint64_t timestamp = 1620000000000; 
    uint64_t currentOrderID = 100000000;
    int NUM_ORDERS = 10000;

    std::cout << "Generating " << NUM_ORDERS << " realistic market orders\n";

    for (int i = 0; i < NUM_ORDERS; ++i) {
        // Advance time by a few random nanoseconds
        timestamp += (qtyDist(gen) * 15); 

        // Determine Action (80% ADD, 20% CANCEL)
        std::string action = (actionDist(gen) <= 80) ? "ADD" : "CANCEL";

        // Determine Side
        std::string side = (sideDist(gen) == 0) ? "BUY" : "SELL";

        // Generate Price and Quantity
        double price = priceDist(gen);
        uint64_t quantity = qtyDist(gen) * 100; // e.g., 100, 200, 500 shares

        // Write to CSV with exactly 2 decimal places for price
        outFile << timestamp << ","
                << action << ","
                << currentOrderID << ","
                << side << ","
                << std::fixed << std::setprecision(2) << price << ","
                << quantity << "\n";

        currentOrderID++; // Increment ID for the next order
    }

    outFile.close();
    std::cout << "Success! Saved to data/data.csv\n";

    return 0;
}
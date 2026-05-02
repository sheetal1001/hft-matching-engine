#include "../include/OrderBook.h"
#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <cmath>
#include <chrono>

int main() {
    OrderBook book;
    std::ifstream inputFile("../data/data.csv"); 
    
    if (!inputFile.is_open()) {
        std::cerr << "Error: Could not open data file.\n";
        return 1;
    }

    std::string line;
    std::getline(inputFile, line); // Skip the CSV header row

    std::cout << "Ingesting Data & Program running\n";
    auto start = std::chrono::high_resolution_clock::now();

    while (std::getline(inputFile, line)) {
        std::stringstream ss(line);
        std::string ts_str, action_str, id_str, side_str, price_str, qty_str;

        std::getline(ss, ts_str, ',');
        std::getline(ss, action_str, ',');
        std::getline(ss, id_str, ',');
        std::getline(ss, side_str, ',');
        std::getline(ss, price_str, ',');
        std::getline(ss, qty_str, ',');

        Action action = (action_str == "ADD") ? Action::ADD : Action::CANCEL;
        Side side = (side_str == "BUY") ? Side::BUY : Side::SELL;

        double rawPrice = std::stod(price_str);
        uint64_t integerPrice = static_cast<uint64_t>(std::round(rawPrice * 10000));
        uint64_t orderID = std::stoull(id_str);
        uint64_t quantity = std::stoull(qty_str);

        Order newOrder = {orderID, integerPrice, quantity, side, action};
        book.processOrder(newOrder);
    }
    
    inputFile.close();
    auto end = std::chrono::high_resolution_clock::now();
    auto duration = std::chrono::duration_cast<std::chrono::milliseconds>(end - start);

    std::cout << "BENCHMARK RESULTS\n";
    std::cout << "Total Trades Executed: " << book.getTrades().size() << "\n";
    std::cout << "Time Taken:            " << duration.count() << " ms\n";
    return 0;
}
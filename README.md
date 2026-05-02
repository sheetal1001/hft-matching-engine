# C++ High-Frequency Trading (HFT) Matching Engine

Built in modern C++17, this project mirrors the core infrastructure of a real-world financial exchange. It’s a low-latency Limit Order Book (LOB) and Matching Engine designed to quickly ingest microsecond-resolution tick data, maintain strict price-time priority, and execute partial order fills.

## 1. Performance
* Environment: Built and tested on Windows using CMake and g++.
* Data: 10k data rows, generated using generate_data mimicing real world HFT data with 80% adds, 20% cancellations.
* Execution Time: ~100 Milliseconds. *Note: This total time includes disk I/O, reading the CSV, and parsing strings. 

## 2. Architecture & Features
1. This project uses modern C++ to build a fast OrderBook class. The architecture relies on std::map (Red-Black Trees) to automatically sort buy and sell orders, guaranteeing quick $O(\log N)$ matching and strict "first come, first served" queuing. 
2. To keep the math faster, the code avoids decimals entirely by scaling all prices into 64-bit integers.
3. A custom data generator creates a massive stream of realistic orders, which the main engine then ingests and processes. 
4. Integrated Google Test (GTest) for unit testing. 

## 3. Why was the data generated using a program? Why real world dataset was not used?
Real market data (like Nasdaq ITCH) is often restricted and expensive. Free online data only provides aggregated 1-minute bars. A proper matching engine requires individual Order IDs and nanosecond timestamps to function.

To solve this, I included a Data Generator (generate_data.cpp). It relies on standard normal distributions to simulate a realistic market microstructure, generating thousands of orders to properly stress-test the engine before it runs.

## 4. Steps to Build and Run the project
```bash
mkdir build
cd build
cmake ..
cmake --build .
```
(In Terminal)
Steps to Generate data
Run the command
```bash
.\Debug\generate_data.exe
```

To Run the program
```bash
.\Debug\engine.exe
```

To Run the unit tests
```bash
.\Debug\run_tests.exe
```

## NOTE:
While this repository focuses entirely on the Matching Engine (the core of the exchange itself), a real-world quantitative trading firm's architecture is obviously very complicated involving several other massive systems. 

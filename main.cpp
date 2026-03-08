#include <iostream>
#include <vector>
#include <map>
#include <string>
#include <numeric>
#include <iomanip>

using namespace std;

struct Stock {
    string symbol;
    double currentPrice;
    vector<double> history;

    // Add new price to history and update current price
    void updatePrice(double newPrice) {
              history.push_back(currentPrice);
        currentPrice = newPrice;
    }

    // Calculate simple moving average over N days
    double calculateSMA(int days) const {
              if (history.size() < days) return 0.0;
        double sum = currentPrice;
        for (int i = 1; i < days; ++i) {
            sum += history[history.size() - i];
        }
        return sum / days;
    }
};

class Portfolio {
private:
    double balance;
    map<string, int> holdings; // symbol -> quantity

public:
    Portfolio(double initialBalance) : balance(initialBalance) {}

    double getBalance() const { return balance; }

    int getHoldings(const string& symbol) {
              return holdings[symbol];
    }

    bool buyStock(const string& symbol, int quantity, double price) {
              double cost = quantity * price;
        if (balance >= cost) {
            balance -= cost;
            holdings[symbol] += quantity;
            cout << "Successfully bought " << quantity << " shares of " << symbol << " at $" << price << " each." << endl;
            return true;
        }
        cout << "Insufficient funds to buy " << quantity << " shares of " << symbol << "." << endl;
        return false;
    }

    bool sellStock(const string& symbol, int quantity, double price) {
              if (holdings[symbol] >= quantity) {
            holdings[symbol] -= quantity;
            double revenue = quantity * price;
            balance += revenue;
            cout << "Successfully sold " << quantity << " shares of " << symbol << " at $" << price << " each." << endl;
            return true;
              }
        cout << "Not enough shares to sell." << endl;
        return false;
    }

    void displayPortfolio(const map<string, Stock>& market) const {
              cout << "\n--- Current Portfolio ---" << endl;
        cout << "Cash Balance: $" << fixed << setprecision(2) << balance << endl;
        cout << "Holdings:" << endl;

        double totalValue = balance;
        for (const auto& item : holdings) {
            if (item.second > 0) {
                double value = item.second * market.at(item.first).currentPrice;
                totalValue += value;
                cout << "- " << item.first << ": " << item.second << " shares (Value: $" << value << ")" << endl;
            }
        }
        cout << "Total Portfolio Value: $" << totalValue << endl;
        cout << "-------------------------\n" << endl;
    }
};

class MarketSimulator {
private:
    map<string, Stock> market;

public:
    MarketSimulator() {
        // Initialize with some dummy stocks
        market["AAPL"] = {"AAPL", 150.0, {145.0, 147.0, 149.0, 148.0, 151.0}};
        market["GOOGL"] = {"GOOGL", 2800.0, {2750.0, 2780.0, 2795.0, 2810.0, 2790.0}};
        market["MSFT"] = {"MSFT", 300.0, {290.0, 295.0, 298.0, 302.0, 305.0}};
        market["TSLA"] = {"TSLA", 700.0, {680.0, 690.0, 710.0, 695.0, 705.0}};
    }

    const map<string, Stock>& getMarket() const { return market; }

    void displayMarket() const {
              cout << "\n--- Market Prices ---" << endl;
        for (const auto& pair : market) {
            cout << pair.first << ": $" << fixed << setprecision(2) << pair.second.currentPrice << endl;
        }
        cout << "---------------------\n" << endl;
    }

    void simulateDay() {
              // Random price fluctuations
        for (auto& pair : market) {
            double changePercent = ((rand() % 1000) / 1000.0 - 0.5) * 0.05; // -2.5% to +2.5%
            double newPrice = pair.second.currentPrice * (1.0 + changePercent);
            pair.second.updatePrice(newPrice);
            cout << pair.first << " is now $" << newPrice << " (Change: " << changePercent * 100 << "%)" << endl;
        }
    }

    void evaluateStrategy(Portfolio& portfolio) {
              // Simple strategy: Buy if current price > 5-day SMA, sell if current price < 5-day SMA
        cout << "\nExecuting Moving Average Strategy..." << endl;
        for (const auto& pair : market) {
            const string& symbol = pair.first;
            const Stock& stock = pair.second;
            double sma5 = stock.calculateSMA(5);

            if (sma5 == 0) continue; // Not enough history

            if (stock.currentPrice > sma5 * 1.01) {
                // Bullish signal, buy 1 share if we have enough cash
                if (portfolio.getBalance() >= stock.currentPrice) {
                    cout << "[Strategy] " << symbol << " price ($" << stock.currentPrice << ") > 5-day SMA ($" << sma5 << "). Buying 1 share." << endl;
                    portfolio.buyStock(symbol, 1, stock.currentPrice);
                }
            } else if (stock.currentPrice < sma5 * 0.99) {
                // Bearish signal, sell 1 share if we have any
                if (portfolio.getHoldings(symbol) > 0) {
                    cout << "[Strategy] " << symbol << " price ($" << stock.currentPrice << ") < 5-day SMA ($" << sma5 << "). Selling 1 share." << endl;
                    portfolio.sellStock(symbol, 1, stock.currentPrice);
                }
            }
        }
    }
};

int main() {
      srand(time(0));
    MarketSimulator market;
    Portfolio myPortfolio(10000.0); // Start with $10,000

    cout << "Welcome to the Stock Market Simulator!" << endl;

    int choice;
    do {
        cout << "\n1. View Market" << endl;
        cout << "2. View Portfolio" << endl;
        cout << "3. Buy Stock" << endl;
        cout << "4. Sell Stock" << endl;
        cout << "5. Simulate Next Day" << endl;
        cout << "6. Run Moving Average Strategy" << endl;
        cout << "7. Exit" << endl;
        cout << "Enter choice: ";

        if (!(cin >> choice)) {
            cin.clear();
            cin.ignore(10000, '\n');
            continue;
        }

        switch (choice) {
case 1:
                market.displayMarket();
                break;
case 2:
                myPortfolio.displayPortfolio(market.getMarket());
                break;
case 3: {
                string symbol;
                int qty;
                cout << "Enter Symbol: ";
                cin >> symbol;
                cout << "Enter Quantity: ";
                cin >> qty;
                auto& m = market.getMarket();
                if (m.find(symbol) != m.end()) {
                    myPortfolio.buyStock(symbol, qty, m.at(symbol).currentPrice);
                } else {
                    cout << "Invalid symbol!" << endl;
                }
                break;
}
case 4: {
                string symbol;
                int qty;
                cout << "Enter Symbol: ";
                cin >> symbol;
                cout << "Enter Quantity: ";
                cin >> qty;
                auto& m = market.getMarket();
                if (m.find(symbol) != m.end()) {
                    myPortfolio.sellStock(symbol, qty, m.at(symbol).currentPrice);
                } else {
                    cout << "Invalid symbol!" << endl;
                }
                break;
}
case 5:
                cout << "\nSimulating Market for 1 Day..." << endl;
                market.simulateDay();
                break;
case 6:
                market.evaluateStrategy(myPortfolio);
                break;
case 7:
                cout << "Exiting Simulator. Final Portfolio:" << endl;
                myPortfolio.displayPortfolio(market.getMarket());
                break;
default:
                cout << "Invalid choice." << endl;
        }
    } while (choice != 7);

    return 0;
}

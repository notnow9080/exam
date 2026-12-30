#include <iostream>
#include <fstream>
#include <string>
#include <utility>

using namespace std;

struct Order {
    string name;
    int quantity;
    double price;
}; 

constexpr size_t N = 100;


int readorders(const string& filename, Order* orders) {
    ifstream file(filename);
    if (!file.is_open()) {
        return -1; 
    }

   
    int count = 0; 

   
    while (count < N && file >> orders[count].name >> orders[count].quantity >> orders[count].price) {
  
        if (orders[count].quantity < 0 || orders[count].price <= 0) {
            return -1;
        }
        count++;
    }
    
    return count;
}

double totalsumm(Order* orders, size_t count) {
    double sum = 0;
    for (size_t i = 0; i < count; i++) {
        sum += orders[i].quantity * orders[i].price;
    }
    return sum; 
}

void Sortorders(Order* orders, size_t count) {
    for (size_t i = 0; i < count; i++) {
        for (size_t j = 0; j + 1 < count - i; j++) {
           
            if (orders[j].quantity * orders[j].price < orders[j + 1].quantity * orders[j + 1].price) {
                swap(orders[j], orders[j + 1]);
            }
        }
    }
}

bool writeOrders(const string& filename, Order* orders, size_t count) {
    ofstream file(filename); 
    if (!file.is_open()) {
        return false;
    }
    for (size_t i = 0; i < count; i++) {
        file << orders[i].name << " " << orders[i].quantity << " " << orders[i].price << "\n";
    }
    return true; // 12. Добавлена точка с запятой
}

int main() {
    Order orders[N];
  
    int count = readorders("orders.txt", orders); 
    if (count < 0) {
        cout << "error\n";
        return 1;
    }

  
    cout << "summ: " << totalsumm(orders, count) << "\n";

  
    Sortorders(orders, count);

    if (!writeOrders("sorted_orders.txt", orders, count)) {
        cout << "error\n";
        return 1;
    }
    cout << "vse\n";
    return 0;
}
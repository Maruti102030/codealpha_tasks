#include <cmath>
#include <cstdlib>
#include <ctime>
#include <iostream>
#include <map>
#include <string>
#include <vector>
using namespace std;

// Money is stored in paise (integers) to avoid rounding errors
string money(long long p) {
    string paise = to_string(p % 100);
    if (paise.size() < 2) paise = "0" + paise;
    return "Rs. " + to_string(p / 100) + "." + paise;
}

class Transaction {
    string type, time;
    long long amount, balanceAfter;
public:
    Transaction(const string& t, long long a, long long b)
        : type(t), amount(a), balanceAfter(b) {
        time_t now = std::time(nullptr);
        char buf[20];
        strftime(buf, sizeof buf, "%d-%m-%Y %H:%M", localtime(&now));
        time = buf;
    }
    void display() const {
        cout << time << " | " << type << " | " << money(amount)
             << " | Balance: " << money(balanceAfter) << "\n";
    }
};

class Account {
    int number, customerId;
    long long balance = 0;
    vector<Transaction> history;

    void record(const string& type, long long amount) {
        history.emplace_back(type, amount, balance);
    }
public:
    Account(int n = 0, int c = 0) : number(n), customerId(c) {}
    int getCustomerId() const { return customerId; }

    void deposit(long long amount, const string& type = "Deposit") {
        balance += amount;
        record(type, amount);
    }
    bool withdraw(long long amount, const string& type = "Withdrawal") {
        if (amount > balance) return false;
        balance -= amount;
        record(type, amount);
        return true;
    }
    bool transferTo(Account& other, long long amount) {
        if (&other == this) return false;
        if (!withdraw(amount, "Transfer to " + to_string(other.number))) return false;
        other.deposit(amount, "Transfer from " + to_string(number));
        return true;
    }
    void display() const {
        cout << "Account " << number << " | Balance: " << money(balance) << "\n";
    }
    void showRecent(size_t limit = 5) const {
        if (history.empty()) cout << "No transactions yet.\n";
        size_t start = history.size() > limit ? history.size() - limit : 0;
        for (size_t i = history.size(); i > start; i--) history[i - 1].display();
    }
};

class Customer {
    int id;
    string name, phone;
public:
    Customer(int i = 0, const string& n = "", const string& p = "")
        : id(i), name(n), phone(p) {}
    void display() const {
        cout << "Customer " << id << " | " << name << " | " << phone << "\n";
    }
};

class Bank {
    map<int, Customer> customers;
    map<int, Account> accounts;
    int nextCustomer = 1, nextAccount = 1001;

    static string readLine(const string& prompt) {
        cout << prompt;
        string line;
        if (!getline(cin, line)) {
            cout << "\nInput ended. Exiting.\n";
            exit(0);
        }
        return line;
    }
    static int readId(const string& prompt) {
        string s = readLine(prompt);
        if (s.empty() || s.size() > 9 ||
            s.find_first_not_of("0123456789") != string::npos) return -1;
        return stoi(s);
    }
    static long long readAmount() {
        string s = readLine("Amount (Rs.): ");
        try {
            size_t used;
            double v = stod(s, &used);
            if (used == s.size() && v >= 0.01 && v <= 1e9) return llround(v * 100);
        } catch (const exception&) {}
        cout << "Invalid amount.\n";
        return -1;
    }
    Account* findAccount(const string& prompt = "Account number: ") {
        auto it = accounts.find(readId(prompt));
        if (it == accounts.end()) {
            cout << "Account not found.\n";
            return nullptr;
        }
        return &it->second;
    }
public:
    void createCustomer() {
        string name = readLine("Name: "), phone = readLine("Phone: ");
        if (name.empty() || phone.size() != 10 ||
            phone.find_first_not_of("0123456789") != string::npos) {
            cout << "Enter a name and a 10-digit phone number.\n";
            return;
        }
        int id = nextCustomer++;
        customers[id] = Customer(id, name, phone);
        cout << "Customer created. ID: " << id << "\n";
    }
    void openAccount() {
        int id = readId("Customer ID: ");
        if (!customers.count(id)) {
            cout << "Customer not found.\n";
            return;
        }
        int number = nextAccount++;
        accounts[number] = Account(number, id);
        cout << "Account opened. Number: " << number << "\n";
    }
    void deposit() {
        Account* a = findAccount();
        if (!a) return;
        long long amount = readAmount();
        if (amount < 0) return;
        a->deposit(amount);
        cout << "Deposit successful.\n";
    }
    void withdraw() {
        Account* a = findAccount();
        if (!a) return;
        long long amount = readAmount();
        if (amount < 0) return;
        cout << (a->withdraw(amount) ? "Withdrawal successful.\n" : "Insufficient balance.\n");
    }
    void transfer() {
        Account* from = findAccount("From account: ");
        if (!from) return;
        Account* to = findAccount("To account: ");
        if (!to) return;
        if (from == to) {
            cout << "Cannot transfer to the same account.\n";
            return;
        }
        long long amount = readAmount();
        if (amount < 0) return;
        cout << (from->transferTo(*to, amount) ? "Transfer successful.\n" : "Insufficient balance.\n");
    }
    void showAccount() {
        Account* a = findAccount();
        if (!a) return;
        customers[a->getCustomerId()].display();
        a->display();
        cout << "Recent transactions:\n";
        a->showRecent();
    }
    void run() {
        while (true) {
            cout << "\n1. New customer\n2. Open account\n3. Deposit\n4. Withdraw\n"
                    "5. Transfer\n6. Account details\n7. Exit\n";
            string c = readLine("Choice: ");
            if (c == "1") createCustomer();
            else if (c == "2") openAccount();
            else if (c == "3") deposit();
            else if (c == "4") withdraw();
            else if (c == "5") transfer();
            else if (c == "6") showAccount();
            else if (c == "7") return;
            else cout << "Invalid choice.\n";
        }
    }
};

int main() {
    Bank().run();
    return 0;
}

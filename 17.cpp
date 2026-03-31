#include <iostream>
#include <thread>
#include <mutex>
#include <condition_variable>
#include <queue>
#include <random>

// Constants
const int NUM_ACCOUNTS = 10;
const int NUM_THREADS = 5;
const int NUM_TRANSACTIONS = 100;
const int MAX_AMOUNT = 1000;

// Account class
class Account {
public:
    Account(int balance = 0) : balance(balance) {}

    int getBalance() const {
        return balance;
    }

    void deposit(int amount) {
        balance += amount;
    }

    void withdraw(int amount) {
        balance -= amount;
    }

private:
    int balance;
};

// Bank class
class Bank {
public:
    Bank() : accounts(NUM_ACCOUNTS) {}

    void deposit(int accountNumber, int amount) {
        std::lock_guard<std::mutex> lock(mutex);
        accounts[accountNumber].deposit(amount);
    }

    void withdraw(int accountNumber, int amount) {
        std::lock_guard<std::mutex> lock(mutex);
        if (accounts[accountNumber].getBalance() >= amount) {
            accounts[accountNumber].withdraw(amount);
        } else {
            std::cout << "Insufficient balance in account " << accountNumber << std::endl;
        }
    }

    int getBalance(int accountNumber) const {
        std::lock_guard<std::mutex> lock(mutex);
        return accounts[accountNumber].getBalance();
    }

private:
    std::vector<Account> accounts;
    mutable std::mutex mutex;
};

// Function to perform transactions
void performTransactions(Bank& bank, int threadId) {
    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_int_distribution<> dis(0, NUM_ACCOUNTS - 1);
    std::uniform_int_distribution<> amountDis(1, MAX_AMOUNT);

    for (int i = 0; i < NUM_TRANSACTIONS; ++i) {
        int accountNumber = dis(gen);
        int amount = amountDis(gen);

        if (i % 2 == 0) {
            bank.deposit(accountNumber, amount);
            std::cout << "Thread " << threadId << ": Deposited " << amount << " into account " << accountNumber << std::endl;
        } else {
            bank.withdraw(accountNumber, amount);
            std::cout << "Thread " << threadId << ": Withdrew " << amount << " from account " << accountNumber << std::endl;
        }
    }
}

int main() {
    Bank bank;

    // Create threads to perform transactions
    std::vector<std::thread> threads;
    for (int i = 0; i < NUM_THREADS; ++i) {
        threads.emplace_back(performTransactions, std::ref(bank), i);
    }

    // Wait for threads to finish
    for (auto& thread : threads) {
        thread.join();
    }

    // Print final balances
    for (int i = 0; i < NUM_ACCOUNTS; ++i) {
        std::cout << "Account " << i << ": " << bank.getBalance(i) << std::endl;
    }

    return 0;
}
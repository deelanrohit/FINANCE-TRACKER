#include <iostream>
#include <vector>
#include <string>
#include <memory>
#include <iomanip>
#include <limits>

class Account;

class Transaction
{
protected:
    double amount;
    std::string category;
    std::string date;

public:
    Transaction(double amt, const std::string &cat, const std::string &dt)
        : amount(amt), category(cat), date(dt) {}

    virtual ~Transaction() = default;

    double getAmount() const { return amount; }
    std::string getCategory() const { return category; }
    std::string getDate() const { return date; }

    virtual void apply(Account &account) = 0;

    virtual void display() const
    {
        std::cout << std::fixed << std::setprecision(2);
        std::cout << date << " | " << category << " | " << amount << std::endl;
    }
};

class Account
{
private:
    double balance;
    std::vector<std::unique_ptr<Transaction>> transactions;

public:
    Account() : balance(0.0) {}

    void addTransaction(std::unique_ptr<Transaction> t)
    {
        t->apply(*this);
        transactions.push_back(std::move(t));
    }

    void addBalance(double amount)
    {
        balance += amount;
    }

    double getBalance() const
    {
        return balance;
    }

    const std::vector<std::unique_ptr<Transaction>> &getTransactions() const
    {
        return transactions;
    }
};

class Income : public Transaction
{
public:
    Income(double amount, const std::string &category, const std::string &date)
        : Transaction(amount, category, date) {}

    void apply(Account &account) override
    {
        account.addBalance(amount);
    }

    void display() const override
    {
        std::cout << std::fixed << std::setprecision(2);
        std::cout << "[INCOME] " << date << " | " << category << " | +" << amount << std::endl;
    }
};

class Expense : public Transaction
{
public:
    Expense(double amount, const std::string &category, const std::string &date)
        : Transaction(amount, category, date) {}

    void apply(Account &account) override
    {
        account.addBalance(-amount);
    }

    void display() const override
    {
        std::cout << std::fixed << std::setprecision(2);
        std::cout << "[EXPENSE] " << date << " | " << category << " | -" << amount << std::endl;
    }
};

class ReportGenerator
{
public:
    void generateReport(const Account &account)
    {
        double totalIncome = 0, totalExpense = 0;

        for (const auto &t : account.getTransactions())
        {
            if (dynamic_cast<Income *>(t.get()))
            {
                totalIncome += t->getAmount();
            }
            else if (dynamic_cast<Expense *>(t.get()))
            {
                totalExpense += t->getAmount();
            }
        }

        double net = account.getBalance();

        std::cout << std::fixed << std::setprecision(2);
        std::cout << "\n------ Financial Report ------" << std::endl;
        std::cout << "Total Income : " << totalIncome << std::endl;
        std::cout << "Total Expense: " << totalExpense << std::endl;
        std::cout << "Net Savings  : " << net << std::endl;
        std::cout << "------------------------------" << std::endl;
    }
};

int main()
{
    std::cout << std::fixed << std::setprecision(2);

    Account account;
    ReportGenerator report;

    while (true)
    {
        std::cout << "\n--- Personal Finance Tracker ---" << std::endl;
        std::cout << "1. Add Income" << std::endl;
        std::cout << "2. Add Expense" << std::endl;
        std::cout << "3. View Report" << std::endl;
        std::cout << "4. Exit" << std::endl;
        std::cout << "Enter your choice: ";

        int choice;
        std::cin >> choice;

        if (std::cin.fail())
        {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::cout << "Invalid input. Please enter a number (1-4)." << std::endl;
            continue;
        }

        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

        switch (choice)
        {
        case 1:
        {
            double incAmt;
            std::string incCat, incDate;

            std::cout << "Enter income amount: ";
            std::cin >> incAmt;
            if (std::cin.fail())
            {
                std::cin.clear();
                std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                std::cout << "Invalid amount. Please enter a number." << std::endl;
                break;
            }
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

            std::cout << "Enter category: ";
            std::getline(std::cin, incCat);

            std::cout << "Enter date (YYYY-MM-DD): ";
            std::getline(std::cin, incDate);

            account.addTransaction(std::make_unique<Income>(incAmt, incCat, incDate));
            std::cout << "Income added successfully!" << std::endl;
            break;
        }

        case 2:
        {
            double expAmt;
            std::string expCat, expDate;

            std::cout << "Enter expense amount: ";
            std::cin >> expAmt;
            if (std::cin.fail())
            {
                std::cin.clear();
                std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                std::cout << "Invalid amount. Please enter a number." << std::endl;
                break;
            }
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

            std::cout << "Enter category: ";
            std::getline(std::cin, expCat);

            std::cout << "Enter date (YYYY-MM-DD): ";
            std::getline(std::cin, expDate);

            account.addTransaction(std::make_unique<Expense>(expAmt, expCat, expDate));
            std::cout << "Expense added successfully!" << std::endl;
            break;
        }

        case 3:
            report.generateReport(account);
            break;

        case 4:
            std::cout << "Exiting... Thank you!" << std::endl;
            return 0;

        default:
            std::cout << "Invalid choice, please try again." << std::endl;
        }
    }
}

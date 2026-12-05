#include <iostream>
#include <vector>
#include <cstdlib>
#include <iomanip>
#include <ctime>
#include <unistd.h>
#include <fstream>
#include <sstream>

using namespace std;

void slowPrint(const string& text, int delay = 43000) {
    for (char ch : text) {
        cout << ch << flush;
        if (ch != ' ' && ch != '\n' && ch != '\t')
            usleep(delay);
    }
}

// Exit cleanly when standard input is closed (Ctrl-D or end of piped input).
// Without this, the input-retry loops below spin forever printing errors.
void exitIfInputClosed() {
    if (cin.fail() && cin.eof()) {
        cout << "\033[0m\nInput closed. Exiting.\n";
        exit(0);
    }
}

class User {
private:
    string name;
    string cnic;
    string username;
    string account_number;
    double balance;
    string passwd;

public:
    static vector<string> USER_NAME;
    static vector<int> account_IDs;

private:
    string generate_random_User_id();

public:
    User() : balance(0.0) {}
    User(const string& name, const string& cnic, const string& user_name, const double& initial_balance, const string& passwd);
    void modifypasswd();
    void viewAccountDetails(string date, string time) const;

    string getName() const {
        return name;
    }

    double getBalance() const {
        return balance;
    }

    void setbalance(double amount) {
        balance += amount;
    }

    string getAccount_number() const {
        return account_number;
    }

    string getUser_name() const {
        return username;
    }

    static vector<int> loadAccount_ids() {
        vector<int> ids;
        ifstream file("Account_Ids.csv");
        if (!file.is_open()) return ids;

        string line;
        getline(file, line);

        while (getline(file, line)) {
            if (!line.empty() && line.back() == '\r') line.pop_back();
            if (line.empty()) continue;

            stringstream ss(line);
            string id;
            getline(ss, id, ',');

            if (!id.empty()) {
                // Skip malformed rows instead of crashing on startup.
                try {
                    ids.push_back(stoi(id));
                } catch (const exception&) {
                    cerr << "Warning: skipping invalid account ID in Account_Ids.csv: " << id << endl;
                }
            }
        }
        file.close();
        return ids;
    }

    static vector<string> LoadUser_names() {
        vector<string> names;
        ifstream file("User_names.csv");
        if (!file.is_open()) return names;

        string line;
        getline(file, line);

        while (getline(file, line)) {
            if (!line.empty() && line.back() == '\r') line.pop_back();
            if (line.empty()) continue;

            stringstream ss(line);
            string name;
            getline(ss, name, ',');

            if (!name.empty()) {
                names.push_back(name);
            }
        }
        file.close();
        return names;
    }

    friend User* verify_login(const string userName, const string password, vector<User>& Accounts);
    friend void saveAccount_details(const vector<User>& Accounts);
    friend vector<User> loadAccount_details();
};

vector<int> User::account_IDs = User::loadAccount_ids();
vector<string> User::USER_NAME = User::LoadUser_names();

User::User(const string& name, const string& cnic, const string& user_name, const double& initial_balance, const string& passwd) {
    this->name = name;
    this->cnic = cnic;
    username = user_name;
    USER_NAME.push_back(this->username);
    this->passwd = passwd;
    balance = initial_balance;
    account_number = "PK01-IBAN-0000" + generate_random_User_id();
}

string User::generate_random_User_id() {
    int acc_id;
    while (true) {
        int ID = rand() % 90000000 + 10000000;
        bool unique_id = true;
        for (const int& id : User::account_IDs) {
            if (ID == id) {
                unique_id = false;
                break;
            }
        }
        if (unique_id) {
            acc_id = ID;
            account_IDs.push_back(acc_id);
            break;
        }
    }
    return to_string(acc_id);
}

void User::viewAccountDetails(string date, string time) const {
    slowPrint("\n\t\t\t\t\t\t\t\033[1;94m============================================\033[0m", 20000);
    cout << "\t\t\t\t\t\t\t\033[1;96m Date: \033[1;92m" << date << endl;
    slowPrint("\t\t\t\t\t\t\t\033[1;96m           USER ACCOUNT DETAILS           \033[0m");
    cout << "\t\t\t\t\t\t\t\033[1;96m Time: \033[1;92m" << time << endl;
    slowPrint("\t\t\t\t\t\t\t\033[1;94m============================================\033[0m\n", 20000);
    slowPrint("\t\t\t\t\t\t\t\033[1;93m Name:\033[0m           \033[1;97m");
    slowPrint(name);
    cout << "\033[0m\n";

    slowPrint("\t\t\t\t\t\t\t\033[1;93m CNIC:\033[0m           \033[1;97m");
    for (size_t i = 0; i < cnic.length() && i < 15; i++) {
        if (i < 5 || i >= 13 || i == 5)
            cout << cnic[i];
        else
            cout << "x";
    }
    cout << "\033[0m\n";

    slowPrint("\t\t\t\t\t\t\t\033[1;93m Username:       \033[1;97m");
    slowPrint(username);
    cout << "\033[0m\n";
    slowPrint("\t\t\t\t\t\t\t\033[1;93m Account No:     \033[1;97m");
    slowPrint(account_number);
    cout << "\033[0m\n";
    slowPrint("\t\t\t\t\t\t\t\033[1;93m Password:       \033[1;91m********\033[0m\n");
    slowPrint("\t\t\t\t\t\t\t\033[1;94m============================================\033[0m\n", 20000);
}

void User::modifypasswd() {
    string password;
    slowPrint("\033[1;97mEnter old Password: \033[1;93m");
    cin.ignore();
    getline(cin, password);
    exitIfInputClosed();

    if (passwd == password) {
        do {
            slowPrint("\033[1;97mCreate new Password (must be at least 8 characters and contain 1 uppercase, 1 lowercase, 1 digit, and 1 special character): \033[1;93m");
            getline(cin, password);
            exitIfInputClosed();

            bool hasUpper = false;
            bool hasLower = false;
            bool hasSpecial = false;
            bool hasDigit = false;
            bool hasSpace = false;

            if (password.length() < 8) {
                slowPrint("\033[1;91mError: Password is too short. Must be at least 8 characters!\033[0m\n");
                continue;
            }

            for (size_t i = 0; i < password.length(); i++) {
                char ch = password[i];

                if (ch >= '0' && ch <= '9') {
                    hasDigit = true;
                } else if (ch >= 'A' && ch <= 'Z') {
                    hasUpper = true;
                } else if (ch >= 'a' && ch <= 'z') {
                    hasLower = true;
                } else if (ch == ' ') {
                    hasSpace = true;
                } else {
                    char special_characters[30] = {
                        '!', '@', '#', '$', '%', '^', '&', '*', '(', ')',
                        '_', '-', '+', '=', '{', '}', '[', ']', '|', '\\',
                        ':', ';', '"', '<', '>', '.', '?', '/', '~', '`'
                    };
                    for (int j = 0; j < 30; j++) {
                        if (ch == special_characters[j]) {
                            hasSpecial = true;
                            break;
                        }
                    }
                }
            }

            if (hasSpace) {
                slowPrint("\033[1;91mError: Password should not contain spaces.\033[0m\n");
                continue;
            }
            if (password.find(',') != string::npos) {
                slowPrint("\033[1;91mError: Password should not contain commas.\033[0m\n");
                continue;
            }
            if (!hasDigit) {
                slowPrint("\033[1;91mError: Must include at least 1 digit (1-9)!\033[0m\n");
                continue;
            }
            if (!hasUpper) {
                slowPrint("\033[1;91mError: Must include at least 1 uppercase letter (A-Z)!\033[0m\n");
                continue;
            }
            if (!hasLower) {
                slowPrint("\033[1;91mError: Must include at least 1 lowercase letter (a-z)!\033[0m\n");
                continue;
            }
            if (!hasSpecial) {
                slowPrint("\033[1;91mError: Must include at least 1 special character (!, @, #, etc.)!\033[0m\n");
                continue;
            }
            if (passwd == password) {
                slowPrint("\033[1;91mSame as old!\n");
                continue;
            }

            string temp_passwd;
            slowPrint("\033[1;97mRetype password to confirm: \033[1;93m");
            getline(cin, temp_passwd);
            exitIfInputClosed();
            if (temp_passwd == password) {
                passwd = password;
                slowPrint("\033[1;92mPassword updated successfully!\033[0m\n");
                break;
            } else {
                slowPrint("\033[1;91mError: Password not matched!\n");
                break;
            }
        } while (true);
    } else {
        slowPrint("\033[1;91mInvalid Password.\n");
    }
}

void printwelcome() {
    cout << " \t\t\t\t\t\t\033[1;93;40m---------------Welcome to International Bank---------------\033[0m\n";
}

User Create_account() {
    string Name;
    string CNIC;
    string user_name;
    double initial_amount;
    string password;

    cin.ignore();

    do {
        slowPrint("\n\033[1;97mEnter Name: \033[1;93m");
        getline(cin, Name);
        exitIfInputClosed();

        if (Name.empty() || !(Name[0] >= 'A' && Name[0] <= 'Z')) {
            slowPrint("\033[1;91mError: First letter must be capital.\033[0m\n");
            continue;
        }

        bool hasSpecial = false;
        bool hasDigit = false;

        for (size_t i = 0; i < Name.length(); i++) {
            char ch = Name[i];

            if (ch >= '0' && ch <= '9') {
                hasDigit = true;
            } else if (ch != ' ') {
                char special_characters[30] = {
                    '!', '@', '#', '$', '%', '^', '&', '*', '(', ')',
                    '_', '-', '+', '=', '{', '}', '[', ']', '|', '\\',
                    ':', ';', '"', '<', '>', '.', '?', '/', '~', '`'
                };
                for (int j = 0; j < 30; j++) {
                    if (ch == special_characters[j]) {
                        hasSpecial = true;
                        break;
                    }
                }
            }
        }

        // Commas would corrupt Accounts.csv (comma-separated), so reject them too.
        if (Name.find(',') != string::npos) {
            hasSpecial = true;
        }

        if (hasDigit) {
            slowPrint("\033[1;91mError: Name should not contain  digit (1-9)!\033[0m\n");
            continue;
        }
        if (hasSpecial) {
            slowPrint("\033[1;91mError: Name should not contain special letter (!,@,#,$ etc)\033[0m\n");
            continue;
        }

        slowPrint("\033[1;92mName accepted!\033[0m\n");
        break;
    } while (true);

    do {
        slowPrint("\033[1;97mEnter CNIC-number (format XXXXX-XXXXXXX-X): \033[1;93m");
        getline(cin, CNIC);
        exitIfInputClosed();

        if (CNIC.length() != 15 || CNIC[5] != '-' || CNIC[13] != '-') {
            slowPrint("\033[1;91mIncorrect CNIC format.\033[1;93m\n");
            continue;
        }

        bool invalid = false;
        for (int i = 0; i < 15; i++) {
            if (CNIC[i] >= '0' && CNIC[i] <= '9') {
                continue;
            } else if (CNIC[i] == '-') {
                if (i == 5 || i == 13) {
                    continue;
                } else {
                    invalid = true;
                    break;
                }
            } else {
                invalid = true;
                break;
            }
        }

        if (invalid) {
            slowPrint("\033[1;91mInvalid CNIC.\033[1;93m\n");
            continue;
        }

        slowPrint("\033[1;92mCNIC accepted!\033[0m\n");
        break;
    } while (true);

    do {
        slowPrint("\033[1;97mCreate unique Username (must be at least 6 characters, no uppercase, and no space): \033[1;93m");
        getline(cin, user_name);
        exitIfInputClosed();

        bool unique_username = true;
        for (const string& name : User::USER_NAME) {
            if (user_name == name) {
                slowPrint("\033[1;91mError: Username already exists.Create unique.\033[0m\n");
                unique_username = false;
                break;
            }
        }

        if (!unique_username) {
            continue;
        }

        if (user_name.length() < 6) {
            slowPrint("\033[1;91mError: Username is too short. Must be at least 6 characters!\033[0m\n");
            continue;
        }

        bool has_error = false;

        for (size_t i = 0; i < user_name.length(); i++) {
            if (user_name[i] == ' ') {
                slowPrint("\033[1;91mError: Username should not contain spaces.\033[0m\n");
                has_error = true;
                break;
            }
        }
        if (has_error) continue;

        for (size_t i = 0; i < user_name.length(); i++) {
            if (user_name[i] >= 'A' && user_name[i] <= 'Z') {
                slowPrint("\033[1;91mError: Username should not contain uppercase letters.\033[0m\n");
                has_error = true;
                break;
            }
        }
        if (has_error) continue;

        if (user_name.find(',') != string::npos) {
            slowPrint("\033[1;91mError: Username should not contain commas.\033[0m\n");
            continue;
        }

        slowPrint("\033[1;92mUsername accepted!\033[0m\n");
        break;
    } while (true);

    do {
        slowPrint("\033[1;97mCreate Password (must be at least 8 characters and contain 1 uppercase, 1 lowercase, 1 digit, and 1 special character): \033[1;93m");
        getline(cin, password);
        exitIfInputClosed();

        bool hasUpper = false;
        bool hasLower = false;
        bool hasSpecial = false;
        bool hasDigit = false;
        bool hasSpace = false;

        if (password.length() < 8) {
            slowPrint("\033[1;91mError: Password is too short. Must be at least 8 characters!\033[0m\n");
            continue;
        }

        for (size_t i = 0; i < password.length(); i++) {
            char ch = password[i];

            if (ch >= '0' && ch <= '9') {
                hasDigit = true;
            } else if (ch >= 'A' && ch <= 'Z') {
                hasUpper = true;
            } else if (ch >= 'a' && ch <= 'z') {
                hasLower = true;
            } else if (ch == ' ') {
                hasSpace = true;
            } else {
                char special_characters[30] = {
                    '!', '@', '#', '$', '%', '^', '&', '*', '(', ')',
                    '_', '-', '+', '=', '{', '}', '[', ']', '|', '\\',
                    ':', ';', '"', '<', '>', '.', '?', '/', '~', '`'
                };
                for (int j = 0; j < 30; j++) {
                    if (ch == special_characters[j]) {
                        hasSpecial = true;
                        break;
                    }
                }
            }
        }

        if (hasSpace) {
            slowPrint("\033[1;91mError: Password should not contain spaces.\033[0m\n");
            continue;
        }
        if (password.find(',') != string::npos) {
            slowPrint("\033[1;91mError: Password should not contain commas.\033[0m\n");
            continue;
        }
        if (!hasDigit) {
            slowPrint("\033[1;91mError: Must include at least 1 digit (1-9)!\033[0m\n");
            continue;
        }
        if (!hasUpper) {
            slowPrint("\033[1;91mError: Must include at least 1 uppercase letter (A-Z)!\033[0m\n");
            continue;
        }
        if (!hasLower) {
            slowPrint("\033[1;91mError: Must include at least 1 lowercase letter (a-z)!\033[0m\n");
            continue;
        }
        if (!hasSpecial) {
            slowPrint("\033[1;91mError: Must include at least 1 special character (!, @, #, etc.)!\033[0m\n");
            continue;
        }

        slowPrint("\033[1;92mPassword accepted!\033[0m\n");
        break;
    } while (true);

    bool condition;
    do {
        while (true) {
            slowPrint("\033[1;97mEnter initial balance (minimum 5000): \033[1;93mPKR ");
            cin >> initial_amount;

            if (cin.fail()) {
                exitIfInputClosed();
                cin.clear();
                cin.ignore(1000, '\n');
                slowPrint("\033[1;91mInvalid input.\033[0m\n");
            } else {
                break;
            }
        }

        if (initial_amount < 5000) {
            slowPrint("\033[1;91mError: Minimum Balance to deposit is PKR 5000.\033[0m\n");
            condition = true;
        } else {
            condition = false;

            slowPrint("\n\033[1;92mAccount Created successfully!\n");
            slowPrint("\033[1;97mPress Enter to continue\n\033[0m");
            cin.ignore();
            cin.get();
            system("clear");
            printwelcome();
        }
    } while (condition);

    return User(Name, CNIC, user_name, initial_amount, password);
}

User* verify_login(const string userName, const string password, vector<User>& Accounts) {
    bool username_verification = false, password_verification = false;
    bool verification = false;
    int j = -1;

    for (size_t i = 0; i < Accounts.size(); i++) {
        if (Accounts[i].username == userName) {
            username_verification = true;
            if (Accounts[i].passwd == password) {
                password_verification = true;
                j = (int)i;
            }
            break;
        }
    }

    if (password_verification && username_verification) {
        slowPrint("\t\t\t\t\t\t\t\t\033[1;92m  Account recognized.");
        usleep(500000);
        system("clear");
        printwelcome();

        cout << "\n\t\t\t\t\t\t\t\t\033[1;96mLoading[";
        for (int i = 0; i < 20; i++) {
            usleep(100000);
            cout << "#" << flush;
        }
        cout << "]" << endl;

        slowPrint("\t\t\t\t\t\t\t\t\033[1;92m       Access Granted.\033[0m\n");
        verification = true;
    } else if (!password_verification && username_verification) {
        system("clear");
        printwelcome();
        slowPrint("\n\t\t\t\t\t\t\t\t\033[1;92m    Username identified.\n");
        slowPrint("\t\t\t\t\t\t\t\t\033[1;91m      Invalid Password.\033[0m\n");
        slowPrint("\033[1;97mPress Enter to Return...\033[0m");
        cin.get();
        system("clear");
        printwelcome();
    } else {
        system("clear");
        printwelcome();
        slowPrint("\n\t\t\t\t\t\t\t\t\033[1;91mInvalid username or password.\033[0m\n");
        slowPrint("\033[1;97mPress Enter to Return...\033[0m");
        cin.get();
        system("clear");
        printwelcome();
    }

    if (verification && j >= 0) {
        return &Accounts[j];
    } else {
        return nullptr;
    }
}

class Transactions {
public:
    virtual void execute(User& user, string date, string time) = 0;

    void showTransactions_History(const string user_name) {
        string file_name = user_name + "_Transactions.txt";

        ifstream file(file_name);
        if (file.is_open()) {
            vector<string> lines;
            string line;
            while (getline(file, line)) {
                lines.push_back(line);
            }
            file.close();

            for (int i = (int)lines.size() - 1; i >= 0; i--) {
                cout << lines[i] << endl;
            }
        } else {
            cout << "\033[1;91mNo Transaction found.\033[0m" << endl;
        }
    }

    virtual ~Transactions() {}
};

class Check_balance : public Transactions {
public:
    void execute(User& user, string date, string time) override {
        slowPrint("\n\t\t\t\t\t\t\t\033[1;94m===========================================", 20000);
        cout << "\t\t\t\t\t\t\t\033[1;96m Date: \033[1;92m" << date << endl;
        slowPrint("\t\t\t\t\t\t\t\033[1;96m        Account Balance Information        ");
        cout << "\t\t\t\t\t\t\t\033[1;96m Time: \033[1;92m" << time << endl;
        slowPrint("\t\t\t\t\t\t\t\033[1;94m===========================================\n", 20000);
        cout << fixed << setprecision(2);
        slowPrint("\t\t\t\t\t\t\t\033[1;93m Current Balance:  \033[1;97mPKR ");
        cout << user.getBalance();
        cout << endl;
        slowPrint("\t\t\t\t\t\t\t\033[1;94m===========================================\033[0m\n", 20000);
    }
};

class Deposit : public Transactions {
    double deposit_amount;

public:
    Deposit(double Amount) {
        deposit_amount = Amount;
    }

    void execute(User& user, string date, string time) override {
        slowPrint("\n\t\t\t\t\t\t\t\033[1;94m===========================================", 20000);
        cout << "\t\t\t\t\t\t\t\033[1;96m Date: \033[1;92m" << date << endl;
        slowPrint("\t\t\t\t\t\t\t\033[1;96m        Deposit Transaction Summary        ");
        cout << "\t\t\t\t\t\t\t\033[1;96m Time: \033[1;92m" << time << endl;
        slowPrint("\t\t\t\t\t\t\t\033[1;94m===========================================\n", 20000);
        cout << fixed << setprecision(2);
        slowPrint("\t\t\t\t\t\t\t\033[1;93m Previous Balance:  \033[1;97mPKR ");
        cout << user.getBalance() << endl;
        slowPrint("\t\t\t\t\t\t\t\033[1;93m Deposit Amount:    \033[1;97mPKR ");
        cout << deposit_amount << endl;
        user.setbalance(deposit_amount);
        slowPrint("\t\t\t\t\t\t\t\033[1;93m Updated Balance:   \033[1;97mPKR ");
        cout << user.getBalance() << endl;
        slowPrint("\t\t\t\t\t\t\t\033[1;94m===========================================\033[0m\n", 20000);
        slowPrint("\t\t\t\t\t\t\t\033[1;92m          Transaction Successful!\033[0m");
        cout << endl;
    }
};

class Withdraw : public Transactions {
    double withdraw_amount;

public:
    Withdraw(double Amount) {
        withdraw_amount = Amount;
    }

    void execute(User& user, string date, string time) override {
        if (withdraw_amount <= user.getBalance()) {
            slowPrint("\n\t\t\t\t\t\t\t\033[1;94m===========================================", 20000);
            cout << "\t\t\t\t\t\t\t\033[1;96m Date: \033[1;92m" << date << endl;
            slowPrint("\t\t\t\t\t\t\t\033[1;96m        Withdraw Transaction Summary        ");
            cout << "\t\t\t\t\t\t\t\033[1;96m Time: \033[1;92m" << time << endl;
            slowPrint("\t\t\t\t\t\t\t\033[1;94m===========================================\n", 20000);
            cout << fixed << setprecision(2);
            slowPrint("\t\t\t\t\t\t\t\033[1;93m Previous Balance:   \033[1;97mPKR ");
            cout << user.getBalance() << endl;
            slowPrint("\t\t\t\t\t\t\t\033[1;93m Withdrawal Amount:  \033[1;97mPKR ");
            cout << withdraw_amount << endl;
            user.setbalance(-1.0 * withdraw_amount);
            slowPrint("\t\t\t\t\t\t\t\033[1;93m New Balance:        \033[1;97mPKR ");
            cout << user.getBalance() << endl;
            slowPrint("\t\t\t\t\t\t\t\033[1;94m===========================================\033[0m\n", 20000);
            slowPrint("\t\t\t\t\t\t\t\033[1;92m          Transaction Successful!\033[0m");
            cout << endl;
        } else {
            cout << endl;
            slowPrint("\t\t\t\t\t\t\t\t\033[1;91mInsufficient Balance.\033[0m");
            cout << endl;
        }
    }
};

class Transfer : public Transactions {
private:
    double transfer_amount;
    string name;

public:
    Transfer() : transfer_amount(0.0) {}

    Transfer(double amount, string name) {
        transfer_amount = amount;
        this->name = name;
    }

    void execute(User& user, string date, string time) override {
        slowPrint("\n\t\t\t\t\t\t\t\033[1;94m===========================================", 20000);
        cout << "\t\t\t\t\t\t\t\033[1;96m Date: \033[1;92m" << date << endl;
        slowPrint("\t\t\t\t\t\t\t\033[1;96m        Transfer Transaction Summary        ");
        cout << "\t\t\t\t\t\t\t\033[1;96m Time: \033[1;92m" << time << endl;
        slowPrint("\t\t\t\t\t\t\t\033[1;94m===========================================\n", 20000);

        cout << fixed << setprecision(2);

        slowPrint("\t\t\t\t\t\t\t\033[1;93m Previous Balance:    \033[1;97mPKR ");
        cout << user.getBalance() << endl;

        slowPrint("\t\t\t\t\t\t\t\033[1;93m Transfer Amount:     \033[1;97mPKR ");
        cout << transfer_amount << endl;
        user.setbalance(-1.0 * transfer_amount);
        slowPrint("\t\t\t\t\t\t\t\033[1;93m Updated Balance:     \033[1;97mPKR ");
        cout << user.getBalance() << endl;

        slowPrint("\t\t\t\t\t\t\t\033[1;94m===========================================\n", 20000);

        slowPrint("\t\t\t\t\t\t\t\033[1;92m         Transaction Successful! \033[0m\n");

        slowPrint("\t\t\t\t\t\033[1;95m============================================================================\n", 20000);
        slowPrint("\t\t\t\t\t\033[1;96m   Amount \033[1;93mPKR ");
        cout << transfer_amount;
        slowPrint("\033[1;96m has been successfully transferred to \033[1;93m");
        cout << name;
        slowPrint("\033[1;96m.\n");
        slowPrint("\t\t\t\t\t\033[1;95m============================================================================\033[0m\n", 20000);
    }
};

void saveAccount_Ids() {
    ofstream file("Account_Ids.csv");
    if (file.is_open()) {
        file << "Account-IDs" << endl;
        for (const int& id : User::account_IDs) {
            file << id << endl;
        }
        file.close();
    }
}

void saveUser_names() {
    ofstream file("User_names.csv");
    if (file.is_open()) {
        file << "User_Name" << endl;
        for (const string& name : User::USER_NAME) {
            file << name << endl;
        }
        file.close();
    }
}

void saveAccount_details(const vector<User>& Accounts) {
    ofstream file("Accounts.csv");
    if (file.is_open()) {
        file << "Name,Cnic,Username,Password,Account-Number,Balance" << endl;
        // Write balances in fixed notation; the default stream format keeps only
        // 6 significant digits (e.g. 1.25957e+06), silently losing money on reload.
        file << fixed << setprecision(2);
        for (size_t i = 0; i < Accounts.size(); i++) {
            file << Accounts[i].name << ","
                 << Accounts[i].cnic << ","
                 << Accounts[i].username << ","
                 << Accounts[i].passwd << ","
                 << Accounts[i].account_number << ","
                 << Accounts[i].balance << endl;
        }
        file.close();
    }
}

vector<User> loadAccount_details() {
    ifstream file("Accounts.csv");
    vector<User> Accounts;
    if (!file.is_open()) return Accounts;

    string line;
    getline(file, line);
    bool has_malformed_rows = false;

    while (getline(file, line)) {
        if (!line.empty() && line.back() == '\r') line.pop_back();
        if (line.empty()) continue;

        stringstream ss(line);
        string Name, Cnic, Username, Passwd, Account_Number, Balance;

        getline(ss, Name, ',');
        getline(ss, Cnic, ',');
        getline(ss, Username, ',');
        getline(ss, Passwd, ',');
        getline(ss, Account_Number, ',');
        getline(ss, Balance, ',');

        if (Name.empty() || Balance.empty()) continue;

        User user;
        user.name = Name;
        user.cnic = Cnic;
        user.username = Username;
        user.passwd = Passwd;
        user.account_number = Account_Number;
        // A malformed row (e.g. extra commas) must not crash the whole program.
        try {
            user.balance = stod(Balance);
        } catch (const exception&) {
            cerr << "Warning: skipping malformed row in Accounts.csv for user: " << Username << endl;
            has_malformed_rows = true;
            continue;
        }

        Accounts.push_back(user);
    }
    file.close();

    // Accounts.csv is rewritten on the next save, which would drop skipped
    // rows; keep a copy of the original so they can be repaired by hand.
    if (has_malformed_rows) {
        ifstream src("Accounts.csv", ios::binary);
        ofstream dst("Accounts.csv.bak", ios::binary);
        dst << src.rdbuf();
        cerr << "Warning: original file backed up to Accounts.csv.bak" << endl;
    }
    return Accounts;
}

void saveTransactions_History(const string user_name, const string type, const double amount, const double initial_balance, const double final_balance, const string date, const string time, string receiver_name = "") {
    string file_name = user_name + "_Transactions.txt";

    ofstream file(file_name, ios::app);

    if (file.is_open()) {
        cout << endl;
        file << fixed << setprecision(2);
        if (type == "Deposit") {
            file << "\033[1;96m-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------" << endl << endl;
            file << "\t\t\t\t\t\t\t\033[1;94m=================================================" << endl;
            file << "\t\t\t\t\t\t\t\033[1;97m   New Balance: \033[1;93mPKR " << final_balance << endl;
            file << "\t\t\t\t\t\t           \033[1;97mDeposited:  \033[1;93mPKR " << amount << endl;
            file << "\t\t\t\t\t\t\t\033[1;97m   Balance Before Deposit: \033[1;93mPKR " << initial_balance << endl;
            file << "\t\t\t\t\t\t\t\033[1;94m=================================================\033[0m" << endl;
            file << "\t\t\t\t\t\t\t\033[1;96mDate: \033[1;92m" << date;
            file << "\t\t\033[1;96mTime: \033[1;92m" << time << endl << endl;
        } else if (type == "Withdraw") {
            file << "\033[1;96m-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------" << endl << endl;
            file << "\t\t\t\t\t\t\t\033[1;94m=================================================" << endl;
            file << "\t\t\t\t\t\t\t\033[1;97m   Updated Balance: \033[1;93mPKR " << final_balance << endl;
            file << "\t\t\t\t\t\t           \033[1;97mWithdrawn: \033[1;93mPKR " << amount << endl;
            file << "\t\t\t\t\t\t\t\033[1;97m   Balance Before Withdraw: \033[1;93mPKR " << initial_balance << endl;
            file << "\t\t\t\t\t\t\t\033[1;94m=================================================\033[0m" << endl;
            file << "\t\t\t\t\t\t\t\033[1;96mDate: \033[1;92m" << date;
            file << "\t\t\033[1;96mTime: \033[1;92m" << time << endl << endl;
        } else if (type == "Transfer") {
            file << "\033[1;96m-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------" << endl << endl;
            file << "\t\t\t\t\t\t\t\033[1;94m=================================================" << endl;
            file << "\t\t\t\t\t\t\t\033[1;97m   Updated Balance: \033[1;93mPKR " << final_balance << endl;
            file << "\t\t\t\t\t\t\t  \033[1;97m Transferred \033[1;93mPKR " << amount << " \033[1;97mto \033[1;91m" << receiver_name << endl;
            file << "\t\t\t\t\t\t\t\033[1;97m   Balance Before Transfer: \033[1;93mPKR " << initial_balance << endl;
            file << "\t\t\t\t\t\t\t\033[1;94m=================================================\033[0m" << endl;
            file << "\t\t\t\t\t\t\t\033[1;96mDate: \033[1;92m" << date;
            file << "\t\t\033[1;96mTime: \033[1;92m" << time << endl << endl;
        }
        file.close();
    }
}

void saveRecived_History(const string username, const string sender_name, const double amount, const double initial_balance, const double final_balance, const string date, const string time) {
    string file_name = username + "_Transactions.txt";
    ofstream file(file_name, ios::app);

    if (file.is_open()) {
        cout << endl;
        file << fixed << setprecision(2);
        file << "\033[1;96m-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------" << endl << endl;
        file << "\t\t\t\t\t\t\t\033[1;94m=================================================" << endl;
        file << "\t\t\t\t\t\t\t\033[1;97m   New Balance: \033[1;93mPKR " << final_balance << endl;
        file << "\t\t\t\t\t\t\t  \033[1;97m Received \033[1;93mPKR " << amount << " \033[1;97mfrom \033[1;91m" << sender_name << endl;
        file << "\t\t\t\t\t\t\t\033[1;97m   Old Balance: \033[1;93mPKR " << initial_balance << endl;
        file << "\t\t\t\t\t\t\t\033[1;94m=================================================\033[0m" << endl;
        file << "\t\t\t\t\t\t\t\033[1;96mDate: \033[1;92m" << date;
        file << "\t\t\033[1;96mTime: \033[1;92m" << time << endl << endl;
        file.close();
    }
}

string getTime() {
    time_t now = time(0);
    tm* ltm = localtime(&now);
    char buffer[20];
    strftime(buffer, sizeof(buffer), "%I:%M:%S %p", ltm);
    return string(buffer);
}

string getDate() {
    time_t now = time(0);
    tm* ltm = localtime(&now);
    char buffer[20];
    strftime(buffer, sizeof(buffer), "%d-%m-%Y", ltm);
    return string(buffer);
}

int main() {
    system("clear");
    srand(time(0));

    printwelcome();

    vector<User> Accounts = loadAccount_details();

    int choice;
    do {
        slowPrint("\n\033[1;97m1-Create acccount");
        slowPrint("\n2-Login");
        slowPrint("\n3-Exit\033[0m\n");

        while (true) {
            slowPrint("\033[1;94mEnter choice(1,2,3): ", 30000);
            cin >> choice;

            if (cin.fail()) {
                exitIfInputClosed();
                cin.clear();
                cin.ignore(1000, '\n');
                slowPrint("\033[1;91mInvalid input.\033[0m\n");
            } else {
                break;
            }
        }

        switch (choice) {
        case 1: {
            User newUser = Create_account();
            Accounts.push_back(newUser);
            saveAccount_details(Accounts);
            saveAccount_Ids();
            saveUser_names();
            break;
        }
        case 2: {
            string entered_username, entered_passwd;

            cin.ignore();

            slowPrint("\n\033[1;97mEnter Username: \033[1;93m");
            getline(cin, entered_username);
            exitIfInputClosed();

            slowPrint("\033[1;97mEnter Password: \033[1;93m");
            getline(cin, entered_passwd);
            exitIfInputClosed();

            User* login_user = verify_login(entered_username, entered_passwd, Accounts);
            if (login_user != nullptr) {
                int choice_2;
                do {
                    slowPrint("\n\033[1;95m1-View Account Details", 10000);
                    slowPrint("\n2-Check Balance", 10000);
                    slowPrint("\n3-Deposit Money", 10000);
                    slowPrint("\n4-Withdraw Money", 10000);
                    slowPrint("\n5-Transfer Money to Another Account", 10000);
                    slowPrint("\n6-Change Password", 10000);
                    slowPrint("\n7-Transaction History", 10000);
                    slowPrint("\n8-Logout\033[0m\n", 10000);

                    while (true) {
                        slowPrint("\033[1;94mEnter choice(1,2,3,4,5,6,7,8): ", 25000);
                        cin >> choice_2;

                        if (cin.fail()) {
                            exitIfInputClosed();
                            cin.clear();
                            cin.ignore(1000, '\n');
                            slowPrint("\033[1;91mInvalid input.\033[0m\n");
                        } else {
                            break;
                        }
                    }

                    if (choice_2 == 1) {
                        login_user->viewAccountDetails(getDate(), getTime());
                        slowPrint("\033[1;97mPress Enter to go back to main menu....\n\033[0m");
                        cin.ignore();
                        cin.get();
                        system("clear");
                        printwelcome();
                    } else if (choice_2 == 2) {
                        Transactions* t = new Check_balance();
                        string date = getDate();
                        string time = getTime();
                        t->execute(*login_user, date, time);
                        delete t;

                        slowPrint("\033[1;97mPress Enter to go back to main menu....\n\033[0m");
                        cin.ignore();
                        cin.get();
                        system("clear");
                        printwelcome();
                    } else if (choice_2 == 3) {
                        double amount;

                        while (true) {
                            slowPrint("\033[1;97mEnter amount to deposit: \033[1;93mPKR ");
                            cin >> amount;

                            if (cin.fail()) {
                                exitIfInputClosed();
                                cin.clear();
                                cin.ignore(1000, '\n');
                                slowPrint("\033[1;91mInvalid input.\033[0m\n");
                            } else {
                                break;
                            }
                        }

                        if (amount > 0) {
                            Transactions* t = new Deposit(amount);
                            double initial_balance = login_user->getBalance();
                            string date = getDate();
                            string time = getTime();
                            t->execute(*login_user, date, time);
                            double final_balance = login_user->getBalance();
                            delete t;

                            saveTransactions_History(login_user->getUser_name(), "Deposit", amount, initial_balance, final_balance, date, time);
                            saveAccount_details(Accounts);
                        } else {
                            slowPrint("\033[1;91mError: Invalid Deposit Amount Entered.\033[0m\n");
                        }

                        slowPrint("\033[1;97mPress Enter to go back to main menu....\n\033[0m");
                        cin.ignore();
                        cin.get();
                        system("clear");
                        printwelcome();
                    } else if (choice_2 == 4) {
                        double amount;

                        while (true) {
                            slowPrint("\033[1;97mEnter amount to withdraw: \033[1;93mPKR ");
                            cin >> amount;

                            if (cin.fail()) {
                                exitIfInputClosed();
                                cin.clear();
                                cin.ignore(1000, '\n');
                                slowPrint("\033[1;91mInvalid input.\033[0m\n");
                            } else {
                                break;
                            }
                        }

                        if (amount > 0) {
                            Transactions* t = new Withdraw(amount);
                            double initial_balance = login_user->getBalance();
                            string date = getDate();
                            string time = getTime();
                            t->execute(*login_user, date, time);
                            double final_balance = login_user->getBalance();
                            delete t;

                            if (final_balance < initial_balance) {
                                saveTransactions_History(login_user->getUser_name(), "Withdraw", amount, initial_balance, final_balance, date, time);
                                saveAccount_details(Accounts);
                            }
                        } else {
                            slowPrint("\033[1;91mError: Invalid Withdrawal Amount Entered.\033[0m\n");
                        }

                        slowPrint("\033[1;97mPress Enter to go back to main menu....\n\033[0m");
                        cin.ignore();
                        cin.get();
                        system("clear");
                        printwelcome();
                    } else if (choice_2 == 5) {
                        int accountId;
                        string acc_num;
                        while (true) {
                            slowPrint("\n\n\t\t\t\t\t\t\033[1;97m   Enter Receiver's account number:\033[1;93m PK01-IBAN-0000");
                            cin >> accountId;

                            if (cin.fail()) {
                                exitIfInputClosed();
                                cin.clear();
                                cin.ignore(1000, '\n');
                                slowPrint("\033[1;91mInvalid input.\033[0m\n");
                            } else {
                                break;
                            }
                        }

                        bool id_verify = false;

                        for (size_t i = 0; i < User::account_IDs.size(); i++) {
                            if (User::account_IDs[i] == accountId) {
                                slowPrint("\n\t\t\t\t\t\t\t\t\033[1;92m  Account-ID matched.\033[0m\n");
                                acc_num = "PK01-IBAN-0000" + to_string(accountId);
                                id_verify = true;
                                break;
                            }
                        }

                        bool account_verify = false;
                        int index = -1;
                        bool invalid_account = false;

                        if (id_verify) {
                            if (acc_num == login_user->getAccount_number()) {
                                slowPrint("\t\t\t\t\t\t\t\033[1;91mError: You cannot transfer money to your own account.\n");
                                invalid_account = true;
                            } else {
                                slowPrint("\t\t\t\t\t\t\t\033[1;96mConfirming Account");
                                for (int i = 0; i < 15; i++) {
                                    usleep(50000);
                                    cout << "." << flush;
                                }
                                for (size_t i = 0; i < Accounts.size(); i++) {
                                    if (Accounts[i].getAccount_number() == acc_num) {
                                        slowPrint("\n\t\t\t\t\t\t\t\t\033[1;92m  Account confirmed.\033[0m\n");
                                        account_verify = true;
                                        index = (int)i;
                                        break;
                                    }
                                }
                            }
                        } else {
                            slowPrint("\t\t\t\t\t\t\t\t\033[1;91mError: Invalid Account Number.\n");
                            invalid_account = true;
                        }

                        string input = "";
                        if (account_verify && index >= 0) {
                            while (true) {
                                slowPrint("\n\t\t\t\t\t\033[1;92m      Please confirm: \033[1;97mIs the recipient's name \033[1;91m");
                                cout << Accounts[index].getName() << " \033[1;93m?[y/n] : ";
                                cin >> input;

                                if (cin.fail()) {
                                    exitIfInputClosed();
                                    cin.clear();
                                    cin.ignore(1000, '\n');
                                    slowPrint("\033[1;91mInvalid input.\033[0m\n");
                                } else {
                                    break;
                                }
                            }
                        }

                        if (input == "y" || input == "Y" || input == "yes" || input == "Yes" || input == "YES") {
                            double amount;

                            while (true) {
                                slowPrint("\t\t\t\t\t\t\t\033[1;97m   Enter amount to transfer: \033[1;93mPKR ");
                                cin >> amount;

                                if (cin.fail()) {
                                    exitIfInputClosed();
                                    cin.clear();
                                    cin.ignore(1000, '\n');
                                    slowPrint("\033[1;91mInvalid input.\033[0m\n");
                                } else {
                                    break;
                                }
                            }

                            if (amount > 0 && amount <= login_user->getBalance()) {
                                Transactions* t = new Transfer(amount, Accounts[index].getName());
                                double receiver_initial_balance = Accounts[index].getBalance();
                                Accounts[index].setbalance(amount);
                                double initial_balance = login_user->getBalance();
                                string date = getDate();
                                string time = getTime();
                                t->execute(*login_user, date, time);
                                double final_balance = login_user->getBalance();

                                delete t;
                                saveTransactions_History(login_user->getUser_name(), "Transfer", amount, initial_balance, final_balance, date, time, Accounts[index].getName());
                                saveRecived_History(Accounts[index].getUser_name(), login_user->getName(), amount, receiver_initial_balance, Accounts[index].getBalance(), date, time);

                                saveAccount_details(Accounts);
                            } else if (amount > login_user->getBalance()) {
                                slowPrint("\t\t\t\t\t\t\t\t\033[1;91mError: Insufficient Balance.\033[0m\n");
                            } else {
                                slowPrint("\t\t\t\t\t\t\t\t\033[1;91mError: Invalid amount entered.\033[0m\n");
                            }
                        } else if (account_verify) {
                            slowPrint("\t\t\t\t\t\t\t\033[1;91mTransfer cancelled.\033[0m\n");
                        } else {
                            if (!invalid_account) {
                                slowPrint("\t\t\t\t\t\t\t\033[1;91m Error: User not found with this account number.\033[0m\n");
                            }
                        }

                        slowPrint("\033[1;97mPress Enter to go back to main menu....\n\033[0m");
                        cin.ignore();
                        cin.get();
                        system("clear");
                        printwelcome();
                    } else if (choice_2 == 6) {
                        login_user->modifypasswd();
                        saveAccount_details(Accounts);
                        slowPrint("\033[1;97mPress Enter to go back to main menu....\n\033[0m");
                        cin.get();
                        system("clear");
                        printwelcome();
                    } else if (choice_2 == 7) {
                        Transactions* t = new Check_balance();
                        cout << endl << "\033[1;96m-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------" << endl;

                        t->showTransactions_History(login_user->getUser_name());
                        delete t;

                        slowPrint("\033[1;97mPress Enter to go back to main menu....\n\033[0m");
                        cin.ignore();
                        cin.get();
                        system("clear");
                        printwelcome();
                    } else if (choice_2 == 8) {
                        cout << "\033[1;93m";
                        slowPrint("\t\t\t\t\t\t\t===========================================\n", 20000);
                        cout << "\033[1;92m";
                        slowPrint("\t\t\t\t\t\t\t         Logging Out of the System         \n");
                        cout << "\033[1;93m";
                        slowPrint("\t\t\t\t\t\t\t===========================================\n", 20000);
                        cout << "\033[0m";

                        char spinner[] = {'|', '/', '-', '\\'};
                        cout << "\033[1;92m";

                        for (int i = 0; i < 15; i++) {
                            cout << "\r\t\t\t\t\t\t\t                Processing " << spinner[i % 4] << flush;
                            usleep(150000);
                        }
                        cout << "\033[0m";

                        usleep(500000);
                        cout << endl;

                        cout << "\033[1;95m";
                        slowPrint("\n\t\t\t\t\t\t\tSaving session data...\n");
                        usleep(400000);

                        cout << "\033[1;91m";
                        slowPrint("\t\t\t\t\t\t\tTerminating processes...\n");
                        usleep(400000);

                        cout << "\033[1;96m";
                        slowPrint("\n\t\t\t\t\t\t\tLogout successful. Have a nice day!\n");
                        cout << "\033[0m" << endl;
                        usleep(1000000);
                    }

                    system("clear");
                    printwelcome();

                } while (choice_2 != 8);
            }
            break;
        }
        case 3:
            slowPrint("\n\t\t\t\t\t\t\t       \033[1;92mExiting");
            for (int i = 0; i < 22; i++) {
                usleep(70000);
                cout << "." << flush;
            }
            slowPrint("\n\t\t\t\t\t\t\t\t      Exit successful!\033[0m");
            cout << endl << endl;
            break;

        default:
            slowPrint("\n\033[1;91mInvalid choice.\033[0m\n");
            break;
        }

    } while (choice != 3);

    saveAccount_details(Accounts);

    return 0;
}

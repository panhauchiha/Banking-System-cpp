#include <iostream>
// #include <cstring>
#include <fstream>
#include <sstream>
using namespace std;

class account
{
private:
    string phone_number;
    string password, confirmPassword, username, firstName, lastName, dob, place;
    float money = 0, withdraw = 0;
    float balance = 0;
    string verify;
    string answer;
    string accountID;
    bool verified = false;

public:
    void CreateAccount()
    {
        cout << "Enter Account Name : ";
        cin.ignore();
        getline(cin, username);
        cout << "Enter Phone Number : ";
        cin >> phone_number;
        accountID = phone_number;
        cin.ignore();
        do
        {
            cout << "Enter Password: ";
            getline(cin, password);

            cout << "Confirm Password: ";
            getline(cin, confirmPassword);

            if (password != confirmPassword)
            {
                cout << "\033[31m||---------------------------------------------------||" << endl;
                cout << "||      Password does not match. Try again!         ||" << endl;
                cout << "||---------------------------------------------------||\033[0m" << endl
                     << endl;
            }

        } while (password != confirmPassword);

        cout << "\033[34m||---------------------------------------------------||" << endl;
        cout << "||       Password confirmed successfully!            ||" << endl;
        cout << "||       Account Created!!                           ||" << endl;
        cout << "||---------------------------------------------------||\033[0m" << endl
             << endl;
        cout << "Do you want to verify your account ? -> ";
        cin >> answer;

        if (answer == "yes" || answer == "YES" || answer == "Yes")
        {
            cout << "Enter Your First Name : ";
            cin >> firstName;

            cout << "Enter Your Last Name : ";
            cin >> lastName;

            cout << "Enter Your Date of Birth : ";
            cin.ignore();
            getline(cin, dob);

            cout << "Enter Your Place Of Birth : ";
            getline(cin, place);

            verified = true;
            balance += 1;
            cout << "\033[35m||---------------------------------------------------||" << endl;
            cout << "||           You received $1 promotion!              ||" << endl;
            cout << "||---------------------------------------------------||\033[0m" << endl
                 << endl;
        }
    }
    void showAcc()
    {
        cout << "Account ID : " << accountID << endl;
        cout << "Account : " << username << endl;
    }
    void Deposit()
    {
        cout << "Enter ammount that you want to deposit : ";
        cin >> money;
        if (money < 0)
        {
            cout << "\033[31m||---------------------------------------------------||" << endl;
            cout << "||                 Invalid Money!!                   ||" << endl;
            cout << "||---------------------------------------------------||\033[0m" << endl
                 << endl;
        }
        else
        {
            balance += money;
            cout << "\n";
            cout << "\033[32m||---------------------------------------------------||" << endl;
            cout << "||              Deposit Successfully!!               ||" << endl;
            cout << "||---------------------------------------------------||\033[0m" << endl
                 << endl;
        }
    }
    void Withdraw()
    {
        cout << "Enter ammount that you want to withdraw : ";
        cin >> withdraw;
        if (withdraw <= 0)
        {
            cout << "\033[31m||---------------------------------------------------||" << endl;
            cout << "||               Invalid Amount!!!!                  ||" << endl;
            cout << "||---------------------------------------------------||\033[0m" << endl
                 << endl;
        }
        else if (withdraw > balance)
        {
            cout << "\033[31m||---------------------------------------------------||" << endl;
            cout << "||        You do not have enough money!!!!           ||" << endl;
            cout << "||---------------------------------------------------||\033[0m" << endl
                 << endl;
        }
        else
        {
            balance -= withdraw;
            cout << "\n";
            cout << "\033[31m||---------------------------------------------------||" << endl;
            cout << "||             Withdraw Successfully!!               ||" << endl;
            cout << "||---------------------------------------------------||\033[0m" << endl
                 << endl;
        }
    }
    void Check_balance()
    {
        cout << "Account ID : " << accountID << endl;
        cout << "Account : " << username << endl;
        cout << "Balance : " << balance << "$" << endl;
    }
    bool Login()
    {
        string passLogin;
        cout << "Enter Password : ";
        cin >> passLogin;
        if (passLogin == GetPassword())
        {
            cout << "\033[34m||---------------------------------------------------||" << endl;
            cout << "||               Login Successfull!!                 ||" << endl;
            cout << "||---------------------------------------------------||\033[0m" << endl
                 << endl;
            return true;
        }

        else
        {
            cout << "\033[31m||---------------------------------------------------||" << endl;
            cout << "||               Incorrect Password!!                ||" << endl;
            cout << "||---------------------------------------------------||\033[0m" << endl
                 << endl;
            return false;
        }
    }
    void SubstracBalance(float transfer)
    {
        balance -= transfer;
    }
    void AddTransfer(float transfer)
    {
        balance += transfer;
    }
    string GetAccID()
    {
        return this->accountID;
    }
    string GetName()
    {
        return this->username;
    }
    string GetPassword()
    {
        return this->password;
    }
    float GetBalance()
    {
        return this->balance;
    }
    float GetWithdraw()
    {
        return this->withdraw;
    }
    float Getdeposit()
    {
        return this->money;
    }
    void SetID(string id)
    {
        accountID = id;
    }
    void SetName(string name)
    {
        username = name;
    }
    void SetPassword(string pass)
    {
        password = pass;
    }
    void SetBalance(float bal)
    {
        balance = bal;
    }
    void SetWithdraw(float wid)
    {
        withdraw = wid;
    }
    void SetDeposit(float dep)
    {
        money = dep;
    }
};
void SaveFile(account acc[], int count)
{
    ofstream file("BankingSystem.txt");
    if (!file)
    {
        cout << "Cannot open file for saving!\n";
        return;
    }

    file << "ID|NAME|PASSWORD|BALANCE|DEPOSIT|WITHDRAW\n";
    for (int i = 0; i < count; i++)
    {
        file << acc[i].GetAccID() << "|";
        file << acc[i].GetName() << "|";
        file << acc[i].GetPassword() << "|";
        file << acc[i].GetBalance() << "|";
        file << acc[i].Getdeposit() << "|";
        file << acc[i].GetWithdraw() << endl;
    }
    file.close();
}
void LoadFile(account acc[], int &count)
{
    ifstream file("BankingSystem.txt");
    if (!file)
    {
        count = 0;
        return;
    }

    string line;
    count = 0;

    while (getline(file, line) && count < 100)
    {
        if (line.empty())
            continue;

        if (line.rfind("ID|", 0) == 0)
            continue;

        string id, name, pass, balStr, depstr, widstr;
        stringstream ss(line);

        getline(ss, id, '|');
        getline(ss, name, '|');
        getline(ss, pass, '|');
        getline(ss, balStr, '|');
        getline(ss, depstr, '|');
        getline(ss, widstr, '|');

        acc[count].SetID(id);
        acc[count].SetName(name);
        acc[count].SetPassword(pass);
        acc[count].SetBalance(stof(balStr));
        acc[count].SetDeposit(stof(depstr));
        acc[count].SetWithdraw(stof(widstr));

        count++;
    }

    file.close();
}
int main()
{
    account acc[100];
    int option;
    int count = 0;
    LoadFile(acc, count);
    do
    {
        cout << "||=====================>Nha Bank<====================||" << endl;
        cout << "||                  1.Create Account                 ||" << endl;
        cout << "||                  2.Create New Account             ||" << endl;
        cout << "||                  3.Show Account                   ||" << endl;
        cout << "||                  4.Account Login                  ||" << endl;
        cout << "||                  0.Exit                           ||" << endl;
        cout << "||===================================================||" << endl;
        cout << "Choose One Option : ";
        cin >> option;
        switch (option)
        {
        case 1:
        {
            cout << "---------------><Create Your Account><---------------" << endl;
            if (count < 100)
            {
                account temp;
                temp.CreateAccount();
                bool duplicate = false;
                for (int i = 0; i < count; i++)
                {
                    if (temp.GetAccID() == acc[i].GetAccID())
                    {
                        duplicate = true;
                        break;
                    }
                }
                if (duplicate)
                {
                    cout << "\033[31m||---------------------------------------------------||" << endl;
                    cout << "||          Account already exist. Try again!        ||" << endl;
                    cout << "||---------------------------------------------------||\033[0m" << endl
                         << endl;
                }
                else
                {
                    acc[count] = temp;

                    count++;
                    SaveFile(acc, count);
                    cout << "\033[34m||---------------------------------------------------||" << endl;
                    cout << "||           Create account successfully!!           ||" << endl;
                    cout << "||---------------------------------------------------||\033[0m" << endl
                         << endl;
                }
            }
            else
            {
                cout << "\033[31m||---------------------------------------------------||" << endl;
                cout << "||           Create account reach limit!!            ||" << endl;
                cout << "||---------------------------------------------------||\033[0m" << endl
                     << endl;
            }

            break;
        }

        case 2:
        {

            cout << "\033[33m||---------------------------------------------------||" << endl;
            cout << "||       Create New Account Up to 100 account        ||" << endl;
            cout << "||---------------------------------------------------||\033[0m" << endl;
            if (count < 100)
            {
                account temp;
                temp.CreateAccount();
                bool duplicate = false;
                for (int i = 0; i < count; i++)
                {
                    if (temp.GetAccID() == acc[i].GetAccID())
                    {
                        duplicate = true;
                        break;
                    }
                }
                if (duplicate)
                {
                    cout << "\033[31m||---------------------------------------------------||" << endl;
                    cout << "||          Account already exist. Try again!        ||" << endl;
                    cout << "||---------------------------------------------------||\033[0m" << endl
                         << endl;
                }
                else
                {
                    acc[count] = temp;
                    count++;
                    SaveFile(acc, count);
                    cout << "\033[34m||---------------------------------------------------||" << endl;
                    cout << "||           Create account successfully!!           ||" << endl;
                    cout << "||---------------------------------------------------||\033[0m" << endl;
                }
            }
            else
            {
                cout << "\033[31m||---------------------------------------------------||" << endl;
                cout << "||           Create account reach limit!!            ||" << endl;
                cout << "||---------------------------------------------------||\033[0m" << endl;
            }
            break;
        }
        case 3:
        {
            for (int i = 0; i < count; i++)
            {
                acc[i].showAcc();
            }
            break;
        }
        case 4:
        {
            string idLogin;
            int op;
            bool check = false;
            cout << "||-----------------------Login-----------------------||" << endl;
            cout << "Enter Account ID : ";
            cin >> idLogin;
            cout << "||---------------------------------------------------||" << endl;
            for (int i = 0; i < count; i++)
            {

                if (idLogin == acc[i].GetAccID())
                {
                    check = true;
                    if (acc[i].Login())

                    {

                        do
                        {
                            cout << "||===========>" << "Account Name : " << acc[i].GetName() << "<==========||" << endl;
                            cout << "||                  1.Deposit Money                  ||" << endl;
                            cout << "||                  2.Check Balance Account          ||" << endl;
                            cout << "||                  3.Withdraw Money                 ||" << endl;
                            cout << "||                  4.Transfer Money                 ||" << endl;
                            cout << "||                  0.Exit                           ||" << endl;
                            cout << "||===================================================||" << endl;
                            cout << "Choose One Option : ";
                            cin >> op;
                            switch (op)
                            {
                            case 1:
                            {
                                acc[i].Deposit();
                                SaveFile(acc, count);
                                break;
                            }
                            case 2:
                            {
                                acc[i].Check_balance();
                                break;
                            }
                            case 3:
                            {
                                acc[i].Withdraw();
                                SaveFile(acc, count);
                                break;
                            }
                            case 4:
                            {
                                bool found = false;
                                string findID;
                                float transfer;
                                cout << "Enter ID to Transfer : ";
                                cin >> findID;
                                if (findID == acc[i].GetAccID())
                                {
                                    cout << "\033[31m||---------------------------------------------------||" << endl;
                                    cout << "||     You can not transfer to your own account!!    ||" << endl;
                                    cout << "||---------------------------------------------------||\033[0m" << endl
                                         << endl;
                                    break;
                                }
                                for (int j = 0; j < count; j++)
                                {
                                    if (findID == acc[j].GetAccID())
                                    {
                                        cout << "Enter Amount of Transfer : ";
                                        cin >> transfer;
                                        if (transfer <= 0)
                                        {
                                            cout << "\033[31m||---------------------------------------------------||" << endl;
                                            cout << "||                Invalid amount!!                   ||" << endl;
                                            cout << "||---------------------------------------------------||\033[0m" << endl
                                                 << endl;
                                        }
                                        else if (acc[i].GetBalance() < transfer)
                                        {
                                            cout << "\033[31m||---------------------------------------------------||" << endl;
                                            cout << "||                Not Enough Money!!                 ||" << endl;
                                            cout << "||---------------------------------------------------||\033[0m" << endl
                                                 << endl;
                                        }
                                        else
                                        {
                                            acc[i].SubstracBalance(transfer); // sender
                                            acc[j].AddTransfer(transfer);     // receiver
                                            SaveFile(acc, count);
                                            found = true;
                                            cout << "\033[34m||---------------------------------------------------||" << endl;
                                            cout << "||              Transfer Successfull!!               ||" << endl;
                                            cout << "||---------------------------------------------------||\033[0m" << endl
                                                 << endl;
                                            break;
                                        }
                                    }
                                }
                                if (!found)
                                {
                                    cout << "\033[31m||---------------------------------------------------||" << endl;
                                    cout << "||               Not Found That ID!!                 ||" << endl;
                                    cout << "||---------------------------------------------------||\033[0m" << endl
                                         << endl;
                                    found = false;
                                }
                                break;
                            }
                            case 0:
                            {
                                cout << "\033[36m||---------------------------------------------------||" << endl;
                                cout << "||               Return to Main Menu                 ||" << endl;
                                cout << "||---------------------------------------------------||\033[0m" << endl
                                     << endl;
                                break;
                            }
                            default:
                            {
                                cout << "\033[31m||---------------------------------------------------||" << endl;
                                cout << "||                 Invalid Option!                   ||" << endl;
                                cout << "||---------------------------------------------------||\033[0m" << endl
                                     << endl;
                            }
                            }
                        } while (op != 0);
                    }
                }
            }
            if (!check)
            {
                cout << "\033[31m||---------------------------------------------------||" << endl;
                cout << "||              Incorrect Account ID!!               ||" << endl;
                cout << "||---------------------------------------------------||\033[0m" << endl
                     << endl;
                check = false;
            }

            break;
        }
        case 0:
        {
            cout << "\033[35m||---------------------------------------------------||" << endl;
            cout << "||                    Thank You!!                    ||" << endl;
            cout << "||---------------------------------------------------||\033[0m" << endl
                 << endl;
            break;
        }
        default:
        {
            cout << "\033[31m||---------------------------------------------------||" << endl;
            cout << "||                 Invalid Option!!                  ||" << endl;
            cout << "||---------------------------------------------------||\033[0m" << endl
                 << endl;
            break;
        }
        }
    } while (option != 0);
}

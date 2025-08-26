#include <iostream>
#include <string>
#include <conio.h>
#include <Windows.h>
#include <vector>
#include <cstdlib>
#include <ctime>
#include <limits>
#include <thread>

int main()
{
    srand(time(0));

    //объ€вл€ем все массивы

    std::vector<std::string> Client_names;

    std::vector<std::string> client_card_numbers;

    std::vector<int> client_Pin_codes;

    std::vector<int> Balance_on_the_card;

    std::vector<int> Cash_balance;

    Client_names.push_back("zolot");
    client_card_numbers.push_back("1234 5678 9010 1112");
    client_Pin_codes.push_back(1888);
    Balance_on_the_card.push_back(1000);
    Cash_balance.push_back(1888);

    //объ€влени€ всех переменных

    int choice_for_login = 1;
    char key_for_login;
    std::string Client_name_for_the_start;
    bool examination;

    std::string card_numbers;

    int Pin_codes = 0000;

    int First_money;

    int number_of_accounts = 0;
    std::string Card_number;
    int pin = 0;
    bool user_menu = true;
    int amount = 0;
    std::string enter_card_numbers;
    bool found_1 = false;
    int id_1 = -1;
    bool Is_there_a_debt = false;
    int account_for_long = 0;
    bool ban = false;

    int borrow = 0;

    while (true)
    {
        do
        {
            //меню регистрации/входа

            user_menu = true;

            system("cls");

            std::cout << "ATM\n";

            std::cout << (choice_for_login == 1 ? "->" : "   ") << "registration\n";
            std::cout << (choice_for_login == 2 ? "->" : "   ") << "login\n";

            key_for_login = _getch();

            if (key_for_login == 72 && choice_for_login > 1) choice_for_login--;
            if (key_for_login == 80 && choice_for_login < 2) choice_for_login++;
        }

        while (key_for_login != 13);
        {
            switch (choice_for_login)
            {
                //регистраци€
            case(1):
                if (number_of_accounts < 2)
                {
                    system("cls");

                    std::cout << "enter name: ";

                    std::cin >> Client_name_for_the_start;

                    //проверка ≈сли в имени есть цифры
                    examination = true;

                    for (char c : Client_name_for_the_start)
                        if (c >= '0' && c <= '9')
                        {
                            examination = false;
                            break;
                        }

                    if (examination == true)
                        Client_names.push_back(Client_name_for_the_start);
                    else
                    {
                        system("cls");

                        std::cout << "error in the name there should be no number!\n";

                        Sleep(5000);

                        break;
                    }

                    system("cls");

                    //генераци€ номера банковской карты

                    card_numbers = "";

                    for (int i = 0; i < 16; i++)
                    {
                        card_numbers += std::to_string(rand() % 10);
                        if ((i + 1) % 4 == 0 && i != 15) card_numbers += " ";
                    }

                    client_card_numbers.push_back(card_numbers);

                    std::cout << "your card number: " << card_numbers;

                    std::cout << "\nTo continue press Enter\n";

                    system("pause>>0");

                    system("cls");

                    //генераци€ пин-кода

                    Pin_codes = rand() % (2000 - 1000 + 1) + 1000;

                    client_Pin_codes.push_back(Pin_codes);

                    std::cout << "pin code: " << Pin_codes;

                    std::cout << "\nTo continue press Enter\n";

                    system("pause>>0");

                    system("cls");

                    //первоначальные деньги

                    First_money = rand() % 500;

                    Cash_balance.push_back(First_money);

                    Balance_on_the_card.push_back(0);

                    std::cout << "you already have " << First_money << " dollars";

                    std::cout << "\nTo continue press Enter\n";

                    system("pause>>0");

                    system("cls");

                    std::cout << "you opened an account now you can log in";

                    number_of_accounts++;

                    Sleep(2000);

                    break;
                }

                else
                {
                    system("cls");

                    std::cout << "You have too many accounts";

                    Sleep(2000);

                    break;
                }

                //вход
            case(2):
                system("cls");

                std::cout << "To continue press Enter";
                std::cin.ignore();

                system("cls");

                //получение данных от пользовател€
                std::cout << "enter card number: ";
                std::getline(std::cin, Card_number);

                system("cls");

                pin = 0;

                std::cout << "enter pin code: ";
                std::cin >> pin;

                //проверка если така€ карточка существует

                bool found = false;
                int id = -1;

                for (int i = 0; i < client_card_numbers.size(); i++)
                    if (Card_number == client_card_numbers[i] && pin == client_Pin_codes[i]) {
                        found = true;
                        id = i;
                        break;
                    }
                    else
                    {
                        system("cls");

                        std::cout << "You entered an incorrect PIN or card!";

                        Sleep(2000);

                        continue;
                    }


                while (user_menu == true && ban == false)
                {

                    if (found == true)
                    {
                        int choice = 1;

                        char key;

                        do {
                            if (account_for_long == 5) ban = true;

                            system("cls");

                            std::cout << "select option: \n";

                            std::cout << (choice == 1 ? "->" : "   ") << "enter money \n";
                            std::cout << (choice == 2 ? "->" : "   ") << "withdraw money \n";
                            std::cout << (choice == 3 ? "->" : "   ") << "transfer money \n";
                            std::cout << (choice == 4 ? "->" : "   ") << "loans\n";
                            std::cout << (choice == 5 ? "->" : "   ") << "exit \n";

                            key = _getch();

                            if (key == 72 && choice > 1) choice--;
                            if (key == 80 && choice < 5) choice++;

                        }

                        while (key != 13);

                        switch (choice)
                        {
                        case(1):
                            system("cls");

                            std::cout << "enter the amount: ";
                            std::cin >> amount;

                            std::cin.ignore();

                            if (Cash_balance[id] >= amount)
                            {
                                Cash_balance[id] -= amount;
                                Balance_on_the_card[id] += amount;

                                std::cout << "now you have " << Balance_on_the_card[id] << std::endl;
                            }

                            else
                            {
                                system("cls");
                                std::cout << "insufficient funds\n";
                            }

                            if (Is_there_a_debt == true)
                                account_for_long++;

                            Sleep(2000);

                            break;

                        case(2):
                            system("cls");

                            std::cout << "enter the amount: ";
                            std::cin >> amount;

                            std::cin.ignore();

                            if (Balance_on_the_card[id] >= 0 && Balance_on_the_card[id] >= amount)
                            {
                                Cash_balance[id] += amount;
                                Balance_on_the_card[id] -= amount;

                                std::cout << "now you have " << Cash_balance[id] << " on cash\n";
                            }

                            else
                            {
                                system("cls");
                                std::cout << "there are not enough funds on the card\n";
                            }

                            Sleep(2000);

                            if (Is_there_a_debt == true)
                                account_for_long++;

                            break;

                        case(3):
                            std::cin.ignore();

                            std::cout << "enter card numbers: ";
                            std::getline(std::cin, enter_card_numbers);

                            std::cout << "enter the amount: ";
                            std::cin >> amount;

                            if (enter_card_numbers == client_card_numbers[id]) {
                                system("cls");
                                std::cout << "You cannot transfer money to your own card.\n";
                            }
                            else if (amount > Balance_on_the_card[id]) {
                                system("cls");
                                std::cout << "Insufficient funds.\n";
                            }
                            else {
                                found_1 = false;
                                id_1 = -1;

                                for (int i = 0; i < client_card_numbers.size(); i++) {
                                    if (client_card_numbers[i] == enter_card_numbers) {
                                        found_1 = true;
                                        id_1 = i;
                                        break;
                                    }
                                }

                                if (found_1) {
                                    Balance_on_the_card[id] -= amount;
                                    Balance_on_the_card[id_1] += amount;

                                    std::cout << "now you have " << Balance_on_the_card[id]
                                        << " dollars and he/she has "
                                        << Balance_on_the_card[id_1] << std::endl;
                                }
                                else {
                                    system("cls");
                                    std::cout << "Such card number does not exist.\n";
                                }
                            }

                            Sleep(2000);

                            if (Is_there_a_debt)
                                account_for_long++;

                            break;

                        case(4):
                            system("cls");
                            std::cout << "Enter the amount you want to borrow: ";
                            std::cin >> borrow; if (Is_there_a_debt == false)
                            {
                                if (Balance_on_the_card[id] > borrow)
                                {
                                    if (borrow >= 50)
                                    {
                                        std::cout << "your account has been replenished by "
                                            << borrow
                                            << "$ If you do not return the debt after 5 actions you will be blocked. actions are transfers accrual and withdrawals!";
                                        Is_there_a_debt = true;
                                    }

                                    else
                                        std::cout << "you can't take out a loan for less than $50";
                                }
                                else
                                    std::cout << "you can't take on a debt when you don't have the money to pay it\n";
                            }
                            else std::cout << "you can't take on debt when you already have debt";

                            Sleep(3000);

                            break;

                        case(5):
                            user_menu = false;
                            break;
                        }
                    }
                }
            }
        }
    }
}
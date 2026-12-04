
#define TERMCOLOR_USE_ANSI_ESCAPE_SEQUENCES
#include <iostream>
#include <cmath>
#include <windows.h>
#include "termcolor.hpp"
#include <string>
#include <fstream>
#include <cstdlib>
#include <cstring>
#include "Calculator.h"

using namespace std;
using namespace termcolor;

int inputInt(const char* prompt)
{
    char buf[100];
    while (true)
    {
        cout << prompt;
        cin.getline(buf, 100);
        if (cin.fail())
        {
            cin.clear();
            cin.ignore(10000, '\n');
            cout << red << "Error: Input is too long!" << reset << endl;
            continue;
        }
        try
        {
            Validator::checkInt(buf);
            return atoi(buf);
        }
        catch (const char* errorMsg)
        {
            cout << red << errorMsg << reset << endl;
        }
    }
}

double inputDouble(const char* prompt)
{
    char buf[100];
    while (true)
    {
        cout << prompt;
        cin.getline(buf, 100);
        if (cin.fail())
        {
            cin.clear();
            cin.ignore(10000, '\n');
            cout << red << "Error: Input is too long!" << reset << endl;
            continue;
        }
        try
        {
            Validator::checkDouble(buf);
            return atof(buf);
        }
        catch (const char* errorMsg)
        {
            cout << red << errorMsg << reset << endl;
        }
    }
}

char inputMenuChoice()
{
    char buf[100];
    cin.getline(buf, 100);
    if (cin.fail())
    {
        cin.clear();
        cin.ignore(10000, '\n');
        return 0;
    }

    int i = 0;
    while (buf[i] == ' ' || buf[i] == '\t') i++;
    if (buf[i] == '\0') return 0;

    char choice = buf[i];
    i++;
    while (buf[i] == ' ' || buf[i] == '\t') i++;
    if (buf[i] != '\0') return 0;

    return choice;
}

int Menu()
{
    char choice = 0;
    while (true)
    {
        system("cls");
        cout << "===================================================" << endl;
        cout << "                                                   " << endl;
        cout << green << "           Formula calculation program          " << reset << endl;
        cout << "                                                   " << endl;
        cout << "===================================================" << endl;
        cout << "                                                   " << endl;
        cout << "                                                   " << endl;
        cout << "        Welcome to the formula calculating         " << endl;
        cout << "                     program.                      " << endl;
        cout << "                                                   " << endl;
        cout << "        Press 1 to go to the Main menu             " << endl;
        cout << "                                                   " << endl;
        cout << "     *Read `Help` before starting the program*     " << endl;
        cout << "                                                   " << endl;
        cout << "===================================================" << endl;
        choice = inputMenuChoice();

        if (choice == '1')
        {
            return 1;
        }
        cout << "Invalid input. Please try again." << endl;
        system("pause");
    }
}

int MainMenu()
{
    char choice = 0;
    while (true)
    {
        system("cls");
        cout << "===================================================" << endl;
        cout << "                                                   " << endl;
        cout << green << "                     Main menu          " << reset << endl;
        cout << "                                                   " << endl;
        cout << "===================================================" << endl;
        cout << "                                                   " << endl;
        cout << "                                                   " << endl;
        cout << "            1. Run calculations                    " << endl;
        cout << "                                                   " << endl;
        cout << "            2. Management of data                  " << endl;
        cout << "                                                   " << endl;
        cout << "            3. Help                                " << endl;
        cout << "                                                   " << endl;
        cout << "            4. Exit the program                    " << endl;
        cout << "                                                   " << endl;
        cout << "===================================================" << endl;
        cout << "                                                   " << endl;
        cout << "            select an option: ";
        choice = inputMenuChoice();

        if (choice >= '1' && choice <= '4')
        {
            return choice - '0';
        }
        cout << "Invalid input. Please try again." << endl;
        system("pause");
    }
}

int CalculationsMenu()
{
    char choice = 0;
    while (true)
    {
        system("cls");
        cout << "===================================================" << endl;
        cout << "                                                   " << endl;
        cout << green << "               Run calculations          " << reset << endl;
        cout << "                                                   " << endl;
        cout << "===================================================" << endl;
        cout << "                                                   " << endl;
        cout << "                                                   " << endl;
        cout << "            1. Input from a file                    " << endl;
        cout << "                                                   " << endl;
        cout << "            2. Input from a keyboard               " << endl;
        cout << "                                                   " << endl;
        cout << "                                                   " << endl;
        cout << "      ---------------------------------            " << endl;
        cout << "                                                   " << endl;
        cout << "     press 3 to return to the Main menu            " << endl;
        cout << "                                                   " << endl;
        cout << "===================================================" << endl;
        cout << "                                                   " << endl;
        cout << "            select an option : ";
        choice = inputMenuChoice();

        if (choice == '1' || choice == '2' || choice == '3')
        {
            return choice;
        }
        cout << "Invalid choice. Please try again." << endl;
        system("pause");
    }
}

char askToSaveFile(const string& previous_results)
{
    if (previous_results == "")
    {
        return 0;
    }

    while (true)
    {
        cout << endl;
        cout << endl;
        cout << "       Do you want to save the result in a file?" << endl << endl;
        cout << endl;
        cout << "                     1. Yes" << endl;
        cout << "                     2. No" << endl;
        cout << endl;
        cout << "-------------------------------------------------" << endl;
        cout << endl;
        cout << "       Press 3 to return to the Main menu" << endl;
        cout << endl;
        cout << "=================================================" << endl;
        cout << endl;
        cout << "              select an option: ";

        char choice = inputMenuChoice();

        if (choice == '1')
        {
            system("cls");
            string outFileName = "results.txt";
            ofstream outFile(outFileName);
            if (outFile.is_open())
            {
                outFile << previous_results;
                outFile.close();

                cout << "==========================================" << endl << endl;
                cout << cyan << "File \"" << outFileName << "\" saved successfully!" << reset << endl << endl;
                cout << "------------------------------------------" << endl;
                cout << endl;
                cout << "Press any key to return to the previous menu..." << endl;
                cout << endl;
                cout << "==========================================" << endl;
                system("pause > nul");
            }
            else
            {
                cout << endl;
                cout << red << "Error: Could not save the file!" << reset << endl;
                cout << endl;
                system("pause");
            }
            return 0;
        }
        else if (choice == '2')
        {
            return '2';
        }
        else if (choice == '3')
        {
            system("cls");
            return '3';
        }
        cout << red << "Invalid input. Please try again." << reset << endl;
    }
}

char runFileCalculations(string& previous_results, bool& has_data)
{
    char filename[260];
    int n = 0;
    double a = 0.0, b = 0.0, h = 0.0;

    while (true)
    {
        system("cls");
        cout << "===================================================" << endl;
        cout << endl;
        cout << "       Select a file from your device" << endl;
        cout << "         (supported formats .txt, .csv)" << endl;
        cout << endl;
        cout << "---------------------------------------------------" << endl;
        cout << endl;
        cout << "    Press q to return to the previous menu    " << endl;
        cout << endl;
        cout << "---------------------------------------------------" << endl << endl;
        cout << "    Press 3 to return to the Main menu" << endl << endl;
        cout << "===================================================" << endl << endl;
        cout << "    Enter file name (e.g. data.txt) or other option: ";

        cin.getline(filename, 260);
        if (cin.fail())
        {
            cin.clear();
            cin.ignore(10000, '\n');
            cout << endl << red << "Error: File name is too long!" << reset << endl;
            system("pause");
            continue;
        }

        if (strcmp(filename, "3") == 0) return '3';
        if (strcmp(filename, "q") == 0 || strcmp(filename, "Q") == 0) return 'q';

        try
        {
            Validator::checkFileFormat(filename);

            ifstream file(filename);
            if (!file.is_open())
            {
                throw "Error: Could not open file! File might not exist.";
            }

            bool isCsv = Validator::checkExtension(filename, ".csv");
            char bufN[100], bufH[100], bufA[100], bufB[100], extra[100];

            if (!Calculator::readNextWord(file, bufN, isCsv) ||
                !Calculator::readNextWord(file, bufH, isCsv) ||
                !Calculator::readNextWord(file, bufA, isCsv) ||
                !Calculator::readNextWord(file, bufB, isCsv))
            {
                file.close();
                throw "Error in file: File is empty or missing values! Expected 4 values: n, h, a, b.";
            }

            Validator::checkInt(bufN);
            Validator::checkDouble(bufH);
            Validator::checkDouble(bufA);
            Validator::checkDouble(bufB);

            if (Calculator::readNextWord(file, extra, isCsv))
            {
                file.close();
                throw "Error in file: Extra unexpected data found after 'b'!";
            }

            file.close();

            n = atoi(bufN);
            h = atof(bufH);
            a = atof(bufA);
            b = atof(bufB);

            Validator::checkLimits(n, h, a, b);
            break;
        }
        catch (const char* errorMsg)
        {
            cout << endl << red << errorMsg << reset << endl;
            system("pause");
        }
    }

    previous_results = "";
    has_data = true;

    system("cls");
    cout << "====================================================" << endl << endl;
    cout << cyan << "File \"" << filename << "\" added successfully!" << reset << endl << endl;
    cout << "Processing the data..." << endl << endl;
    cout << "----------------------------------------------------" << endl;
    cout << endl << endl << endl;
    cout << "Results for data from " << filename << ":" << endl << endl;

    if (a < b && h >(b - a))
    {
        cout << yellow << "Note: Step 'h' (" << h << ") is larger than interval (b - a = " << (b - a)
            << "). Calculating only 1 step at x = " << a << "." << reset << endl << endl;
    }

    try
    {
        for (double x = a; x <= b + h / 1000.0; x += h)
        {
            double y = Calculator::calculateY(n, x);
            cout << "x = " << x << "  |  y = " << y << endl;
            previous_results += "x = " + to_string(x) + "  |  y = " + to_string(y) + "\n";
        }
    }
    catch (const char* errorMsg)
    {
        cout << endl << red << errorMsg << reset << endl;
        previous_results += "OVERFLOW\n";
    }

    return askToSaveFile(previous_results);
}

int DataMenu()
{
    char choice = 0;
    while (true)
    {
        system("cls");
        cout << "===================================================" << endl;
        cout << "                                                   " << endl;
        cout << green << "              Management of data             " << reset << endl;
        cout << "                                                   " << endl;
        cout << "===================================================" << endl;
        cout << "                                                   " << endl;
        cout << "                                                   " << endl;
        cout << "         1. Show the previous result               " << endl;
        cout << "                                                   " << endl;
        cout << "         2. Clear previous data                    " << endl;
        cout << "                                                   " << endl;
        cout << "                                                   " << endl;
        cout << "      ---------------------------------            " << endl;
        cout << "                                                   " << endl;
        cout << "     press 3 to return to the Main menu            " << endl;
        cout << "                                                   " << endl;
        cout << "===================================================" << endl;
        cout << "                                                   " << endl;
        cout << "            select an option : ";

        choice = inputMenuChoice();

        if (choice == '1' || choice == '2' || choice == '3')
        {
            return choice - '0';
        }
        cout << "Invalid choice. Please try again." << endl;
        system("pause");
    }
}

char showPreviousResults(const string& previous_results, bool has_data)
{
    system("cls");
    cout << "================================================" << endl;
    cout << endl;
    if (!has_data || previous_results == "")
    {
        cout << "No previous data found. Run calculations first!" << endl;
        cout << endl;
        cout << "------------------------------------------------" << endl;
        cout << endl;
        cout << "Press any key to return...";
        system("pause > nul");
        return 0;
    }
    else
    {
        cout << previous_results;
        return askToSaveFile(previous_results);
    }
}

int clearData(string& previous_results, bool& has_data)
{
    char choice;
    while (true)
    {
        system("cls");
        cout << "=======================================" << endl;
        cout << endl;
        cout << "Are you sure you want to clear the data?" << endl;
        cout << endl;
        cout << red << "!Warning: This action will delete your" << endl << "    results permanently!" << reset << endl;
        cout << endl;
        cout << "              1. Yes" << endl;
        cout << "              2. No" << endl;
        cout << endl;
        cout << "=======================================" << endl;
        cout << endl;
        cout << "          select an option: ";

        choice = inputMenuChoice();

        if (choice == '1')
        {
            system("cls");
            cout << "-----------------------------------" << endl;
            cout << endl;
            cout << "      Deleting the data..." << endl;
            cout << endl;

            previous_results = "";
            has_data = false;

            cout << cyan << "     Data cleared successfully!" << endl << reset;
            cout << "-----------------------------------" << endl;
            cout << endl;
            cout << "      Press any key to return..." << endl;
            cout << endl;
            cout << "=======================================" << endl;
            system("pause > nul");
            return 0;
        }
        else if (choice == '2')
        {
            return 0;
        }
        cout << "Invalid input. Please try again." << endl;
        system("pause");
    }
}

int HelpMenu()
{
    char choice = 0;
    while (true)
    {
        system("cls");
        cout << "========================================================================" << endl;
        cout << "                                                            " << endl;
        cout << green << "                                   Help                             " << reset << endl;
        cout << "                                                            " << endl;
        cout << "========================================================================" << endl;
        cout << "PURPOSE OF THE PROGRAM:                                     " << endl;
        cout << "   This program is designed to calculate the values of a    " << endl;
        cout << "   function according to formulae for a given range of data." << endl;
        cout << endl;
        cout << "1. DATA INPUT OPTIONS:                                      " << endl;
        cout << "   - keyboard                                               " << endl;
        cout << "   - file                                                   " << endl;
        cout << endl;
        cout << "2. DATA MANAGEMENT OPTIONS:                                 " << endl;
        cout << "   - View: See the calculated results directly on the screen" << endl;
        cout << "   - Save: Store your results into an output file           " << endl;
        cout << "   - Delete: Clear previous calculation data                " << endl;
        cout << endl;
        cout << "MATHEMATICAL FORMULAE:                                      " << endl;
        cout << "   Depending on 'x' value, the program uses two variants:   " << endl;
        cout << endl;
        cout << "   1) If x < 0:" << endl;
        cout << "      Math form: y = 13 - P_{i=4}^{n-3} (i + x)             " << endl;
        cout << endl;
        cout << "   2) If x >= 0:" << endl;
        cout << "      y = P_{j=1}^{n} [ S_{i=1}^{n+3} (i^2 * (j + (2 - x) / (i + 4))) ]" << endl;
        cout << "=======================================================================" << endl;
        cout << endl;
        cout << "         press 3 to return to the Main menu                  " << endl;

        choice = inputMenuChoice();
        if (choice == '3')
        {
            return '3';
        }
        cout << "Invalid input. Please try again." << endl;
        system("pause");
    }
}

int ExitMenu()
{
    char choice = 0;
    while (true)
    {
        system("cls");
        cout << "=======================================" << endl;
        cout << endl;
        cout << "     Are you sure you want to exit?    " << endl;
        cout << endl;
        cout << "         1. Yes (1)" << endl;
        cout << "         2. No (2)" << endl;
        cout << endl;
        cout << "---------------------------------------" << endl;
        cout << endl;
        cout << "Press 3 to return to the Main menu     " << endl;
        cout << endl;
        cout << "=======================================" << endl;
        cout << endl;
        cout << "      select an option:";

        choice = inputMenuChoice();

        if (choice == '1')
        {
            system("cls");
            cout << endl;
            cout << "-----------------------------------" << endl;
            cout << endl;
            cout << "     Exiting the program..." << endl << endl;
            cout << "-----------------------------------" << endl;
            system("pause");
            return 1;
        }
        if (choice == '2' || choice == '3')
        {
            return 0;
        }
        cout << "Invalid input. Please try again." << endl;
        system("pause");
    }
}

char runCalculations(string& previous_results, bool& has_data)
{
    char choice = 0;
    system("cls");
    int n;
    double a, b, h;
    cout << endl;
    cout << cyan << "                                  MATHEMATICAL FORMULAE                       " << reset << endl;
    cout << endl;
    cout << endl;
    cout << "   Depending on 'x' value, the program uses two variants:   " << endl;
    cout << endl;
    cout << "   1) If x < 0:" << endl;
    cout << "      Math form: y = 13 - P_{i=4}^{n-3} (i + x)             " << endl;
    cout << endl;
    cout << "   2) If x >= 0:" << endl;
    cout << "      y = P_{j=1}^{n} [ S_{i=1}^{n+3} (i^2 * (j + (2 - x) / (i + 4))) ]" << endl;
    cout << endl;
    cout << "-----------------------------------------------------------------------" << endl;
    cout << endl;
    cout << "                   Press q to return to the previous menu    " << endl;
    cout << endl;
    cout << endl << "-----------------------------------------------------------------------" << endl;
    cout << endl;
    cout << "                   Press 3 to return to the Main menu        " << endl;
    cout << endl;
    cout << endl << "-----------------------------------------------------------------------" << endl;
    cout << endl;
    cout << "                   Press any key to start calculations    " << endl;
    cout << endl;
    cout << endl << "-----------------------------------------------------------------------" << endl;
    cout << endl;
    cout << "select an option:";
    choice = inputMenuChoice();
    cout << endl;

    if (choice == '3') return '3';
    if (choice == 'q' || choice == 'Q') return 'q';

    cout << "=======================================================================" << endl;

    do
    {
        cout << endl;
        n = inputInt("Input n - parameter (7 <= n <= 140): ");
        if (n < 7 || n > 140)
        {
            cout << red << "Error: 'n' must be between 7 and 140!" << reset << endl;
        }
    } while (n < 7 || n > 140);

    do
    {
        a = inputDouble("Input a - lower bound (-1000000 <= a <= 1000000): ");
        b = inputDouble("Input b - upper bound (a <= b <= 1000000): ");
        if (a < -1000000.0 || a > 1000000.0 || b < -1000000.0 || b > 1000000.0)
        {
            cout << red << "Error: Bounds 'a' and 'b' must be in [-1000000, 1000000]!" << reset << endl;
        }
        else if (a > b)
        {
            cout << red << "Error: Lower bound 'a' cannot be greater than 'b'!" << reset << endl;
        }
    } while (a > b || a < -1000000.0 || b > 1000000.0);

    while (true)
    {
        h = inputDouble("Input h - step (h >= 0.0001): ");
        try
        {
            Validator::checkLimits(n, h, a, b);
            break;
        }
        catch (const char* errorMsg)
        {
            cout << red << errorMsg << reset << endl;
        }
    }

    previous_results = "";
    has_data = true;

    cout << "=======================================================================" << endl;
    if (a < b && h >(b - a))
    {
        cout << endl << yellow << "Note: Step 'h' (" << h << ") is larger than interval (b - a = " << (b - a)
            << "). Calculating only 1 step at x = " << a << "." << reset << endl;
    }

    try
    {
        for (double x = a; x <= b + h / 1000.0; x += h)
        {
            double y = Calculator::calculateY(n, x);
            cout << endl << "x= " << x << "\ny= " << y << endl;
            previous_results += "x = " + to_string(x) + "  |  y = " + to_string(y) + "\n";
        }
    }
    catch (const char* errorMsg)
    {
        cout << endl << red << errorMsg << reset << endl;
        previous_results += "OVERFLOW\n";
    }

    return askToSaveFile(previous_results);
}

int main()
{
    HANDLE hOut = GetStdHandle(STD_OUTPUT_HANDLE);
    DWORD dwMode = 0;
    GetConsoleMode(hOut, &dwMode);
    SetConsoleMode(hOut, dwMode | ENABLE_VIRTUAL_TERMINAL_PROCESSING);

    string previous_results = "";
    bool has_data = false;

    Menu();
    bool running = true;
    while (running)
    {
        switch (MainMenu())
        {
        case 1:
            while (true)
            {
                char calc = CalculationsMenu();
                if (calc == '3')
                {
                    break;
                }

                char result = 0;
                if (calc == '1')
                {
                    result = runFileCalculations(previous_results, has_data);
                }
                else if (calc == '2')
                {
                    result = runCalculations(previous_results, has_data);
                }

                if (result == '3')
                {
                    break;
                }
            }
            break;

        case 2:
            while (true)
            {
                int dataman = DataMenu();
                if (dataman == 3)
                {
                    break;
                }
                if (dataman == 1)
                {
                    if (showPreviousResults(previous_results, has_data) == '3')
                    {
                        break;
                    }
                }
                else if (dataman == 2)
                {
                    clearData(previous_results, has_data);
                }
            }
            break;

        case 3:
            HelpMenu();
            break;

        case 4:
            if (ExitMenu() == 1)
            {
                running = false;
            }
            break;
        }
    }
    return 0;
}

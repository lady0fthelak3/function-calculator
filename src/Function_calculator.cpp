
#define TERMCOLOR_USE_ANSI_ESCAPE_SEQUENCES
#include <iostream>
#include <cmath>
#include <windows.h>
#include "termcolor.hpp"
#include <string>
#include <fstream>
#include <cstdlib>
#include <cstring>
#include <cctype>

using namespace std;
using namespace termcolor;

// Проверка расширения файла (.txt или .csv)
bool checkExtension(const char* filename, const char* ext)
{
    int lenFile = strlen(filename);
    int lenExt = strlen(ext);
    if (lenFile < lenExt) return false;

    for (int i = 0; i < lenExt; i++)
    {
        if (tolower(filename[lenFile - lenExt + i]) != tolower(ext[i]))
        {
            return false;
        }
    }
    return true;
}

bool readNextWord(ifstream& file, char* outWord, bool isCsv)
{
    char ch;
    int i = 0;

    while (file.get(ch))
    {
        if (ch == ' ' || ch == '\t' || ch == '\r' || ch == '\n' || (isCsv && (ch == ',' || ch == ';')))
        {
            continue;
        }
        outWord[i++] = ch;
        break;
    }

    if (i == 0) return false; 

    while (file.get(ch))
    {
        if (ch == ' ' || ch == '\t' || ch == '\r' || ch == '\n' || (isCsv && (ch == ',' || ch == ';')))
        {
            break;
        }
        if (i < 99)
        {
            outWord[i++] = ch;
        }
    }
    outWord[i] = '\0';
    return true;
}

bool isValidInt(const char* str, const char* paramName)
{
    int i = 0;
    while (str[i] == ' ' || str[i] == '\t') i++;

    if (str[i] == '\0')
    {
        cout << red << "Error in '" << paramName << "': Input is empty! Enter an integer." << reset << endl;
        return false;
    }

    if (str[i] == '-' || str[i] == '+') i++;

    bool hasDigits = false;
    int digitCount = 0;

    for (; str[i] != '\0'; i++)
    {
        if (str[i] == ' ' || str[i] == '\t') break;

        if (str[i] == '.' || str[i] == ',')
        {
            cout << red << "Error in '" << paramName << "': Do not enter a decimal! Must be a whole integer (Got: \"" << str << "\")." << reset << endl;
            return false;
        }
        if (str[i] < '0' || str[i] > '9')
        {
            cout << red << "Error in '" << paramName << "': Do not enter letters or symbols! Enter only digits (Got: \"" << str << "\")." << reset << endl;
            return false;
        }
        hasDigits = true;
        digitCount++;
    }

    while (str[i] == ' ' || str[i] == '\t') i++;
    if (str[i] != '\0')
    {
        cout << red << "Error in '" << paramName << "': Do not enter spaces, extra symbols, or multiple numbers (Got: \"" << str << "\")!" << reset << endl;
        return false;
    }

    if (!hasDigits)
    {
        cout << red << "Error in '" << paramName << "': Enter digits, not just a sign (Got: \"" << str << "\")!" << reset << endl;
        return false;
    }
    if (digitCount > 9)
    {
        cout << red << "Error in '" << paramName << "': Number is too large (Got: \"" << str << "\")!" << reset << endl;
        return false;
    }
    return true;
}

bool isValidDouble(const char* str, const char* paramName)
{
    int i = 0;
    while (str[i] == ' ' || str[i] == '\t') i++;

    if (str[i] == '\0')
    {
        cout << red << "Error in '" << paramName << "': Input is empty! Enter a number." << reset << endl;
        return false;
    }

    if (str[i] == '-' || str[i] == '+') i++;

    bool hasDigits = false;
    int dotsCount = 0;
    int len = 0;

    for (; str[i] != '\0'; i++)
    {
        if (str[i] == ' ' || str[i] == '\t') break;

        if (str[i] == ',')
        {
            cout << red << "Error in '" << paramName << "': Use a dot '.' instead of a comma ',' (Got: \"" << str << "\")!" << reset << endl;
            return false;
        }
        if (str[i] == '.')
        {
            dotsCount++;
            if (dotsCount > 1)
            {
                cout << red << "Error in '" << paramName << "': Too many dots in number (Got: \"" << str << "\")!" << reset << endl;
                return false;
            }
        }
        else if (str[i] < '0' || str[i] > '9')
        {
            cout << red << "Error in '" << paramName << "': Do not enter letters or symbols! Enter a valid number (Got: \"" << str << "\")." << reset << endl;
            return false;
        }
        else
        {
            hasDigits = true;
        }
        len++;
    }

    while (str[i] == ' ' || str[i] == '\t') i++;
    if (str[i] != '\0')
    {
        cout << red << "Error in '" << paramName << "': Do not enter extra symbols or multiple numbers (Got: \"" << str << "\")!" << reset << endl;
        return false;
    }

    if (!hasDigits)
    {
        cout << red << "Error in '" << paramName << "': Enter digits, not just a sign or dot (Got: \"" << str << "\")!" << reset << endl;
        return false;
    }
    if (len > 15)
    {
        cout << red << "Error in '" << paramName << "': Number is too long (Got: \"" << str << "\")!" << reset << endl;
        return false;
    }
    return true;
}

int inputInt(const char* prompt, const char* paramName)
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
        if (isValidInt(buf, paramName))
        {
            return atoi(buf);
        }
    }
}

double inputDouble(const char* prompt, const char* paramName)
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
        if (isValidDouble(buf, paramName))
        {
            return atof(buf);
        }
    }
}

bool checkLimits(int n, double h, double a, double b)
{
    if (n < 7)
    {
        cout << red << "Error in 'n': Parameter 'n' must be >= 7 (Got: " << n << ")" << reset << endl;
        return false;
    }
    if (n > 140)
    {
        cout << red << "Error in 'n': Parameter 'n' must be <= 140 to avoid overflow (Got: " << n << ")" << reset << endl;
        return false;
    }
    if (a < -1000000.0 || a > 1000000.0 || b < -1000000.0 || b > 1000000.0)
    {
        cout << red << "Error in 'a'/'b': Bounds must be in [-1000000, 1000000] (Got: a = " << a << ", b = " << b << ")!" << reset << endl;
        return false;
    }
    if (a > b)
    {
        cout << red << "Error in 'a'/'b': Lower bound 'a' (" << a << ") cannot be greater than upper bound 'b' (" << b << ")!" << reset << endl;
        return false;
    }
    if (h <= 0)
    {
        cout << red << "Error in 'h': Step 'h' must be > 0 (Got: " << h << ")!" << reset << endl;
        return false;
    }
    if (h < 0.0001)
    {
        cout << red << "Error in 'h': Step 'h' is too small! Minimum is 0.0001 (Got: " << h << ")." << reset << endl;
        return false;
    }
    if ((b - a) / h > 10000)
    {
        cout << red << "Error in 'h': Step 'h' (" << h << ") is much smaller than the interval (b - a = " << (b - a)
            << ")! Too many steps (" << (int)((b - a) / h) << ", max 10000). Increase 'h' or narrow [a, b]." << reset << endl;
        return false;
    }
    return true;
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

double calculateY(int n, double x)
{
    double product = 1.0;
    if (x < 0)
    {
        for (int i = 4; i <= n - 3; i++)
        {
            product *= (i + x);
            if (isinf(product)) return product;
        }
        return 13.0 - product;
    }
    else
    {
        for (int j = 1; j <= n; j++)
        {
            double sum = 0.0;
            for (int i = 1; i <= n + 3; i++)
            {
                sum += pow(i, 2) * (j + (2.0 - x) / (i + 4.0));
            }
            product *= sum;
            if (isinf(product)) return product;
        }
        return product;
    }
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

        if (!checkExtension(filename, ".txt") && !checkExtension(filename, ".csv"))
        {
            cout << endl << red << "Error: Unsupported file format! Only .txt and .csv files are allowed." << reset << endl;
            system("pause");
            continue;
        }

        ifstream file(filename);
        if (!file.is_open())
        {
            cout << endl << red << "Error: Could not open file \"" << filename << "\"! File might not exist." << reset << endl;
            system("pause");
            continue;
        }

        bool isCsv = checkExtension(filename, ".csv");
        char bufN[100], bufH[100], bufA[100], bufB[100], extra[100];

        if (!readNextWord(file, bufN, isCsv) ||
            !readNextWord(file, bufH, isCsv) ||
            !readNextWord(file, bufA, isCsv) ||
            !readNextWord(file, bufB, isCsv))
        {
            cout << endl << red << "Error in file: File is empty or missing values! Expected 4 values: n, h, a, b." << reset << endl;
            file.close();
            system("pause");
            continue;
        }

        if (!isValidInt(bufN, "n") ||
            !isValidDouble(bufH, "h") ||
            !isValidDouble(bufA, "a") ||
            !isValidDouble(bufB, "b"))
        {
            file.close();
            system("pause");
            continue;
        }

        if (readNextWord(file, extra, isCsv))
        {
            cout << endl << red << "Error in file: Extra unexpected data found after 'b' (Got: \"" << extra << "\")!" << reset << endl;
            file.close();
            system("pause");
            continue;
        }

        file.close();

        n = atoi(bufN);
        h = atof(bufH);
        a = atof(bufA);
        b = atof(bufB);

        if (!checkLimits(n, h, a, b))
        {
            system("pause");
            continue;
        }

        break;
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

    for (double x = a; x <= b + h / 1000.0; x += h)
    {
        double y = calculateY(n, x);
        if (isinf(y))
        {
            cout << endl << red << "Error: Arithmetic overflow! Result 'y' is too large at x = " << x
                << ". Try smaller 'n' or adjust interval/step!" << reset << endl;
            previous_results += "x = " + to_string(x) + "  |  y = OVERFLOW\n";
            break;
        }
        cout << "x = " << x << "  |  y = " << y << endl;
        previous_results += "x = " + to_string(x) + "  |  y = " + to_string(y) + "\n";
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

    if (choice == '3')
    {
        return '3';
    }
    else if (choice == 'q' || choice == 'Q')
    {
        return 'q';
    }

    cout << "=======================================================================" << endl;

    do
    {
        cout << endl;
        n = inputInt("Input n - parameter (7 <= n <= 140): ", "n");
        if (n < 7) cout << red << "Error in 'n': Must be >= 7!" << reset << endl;
        if (n > 140) cout << red << "Error in 'n': Must be <= 140 to avoid overflow!" << reset << endl;
    } while (n < 7 || n > 140);

    do
    {
        a = inputDouble("Input a - lower bound (-1000000 <= a <= 1000000): ", "a");
        b = inputDouble("Input b - upper bound (a <= b <= 1000000): ", "b");
        if (a < -1000000.0 || a > 1000000.0 || b < -1000000.0 || b > 1000000.0)
            cout << red << "Error in 'a'/'b': Bounds must be in [-1000000, 1000000]!" << reset << endl;
        else if (a > b)
            cout << red << "Error in 'a'/'b': Lower bound 'a' cannot be greater than 'b'!" << reset << endl;
    } while (a > b || a < -1000000.0 || b > 1000000.0);

    while (true)
    {
        h = inputDouble("Input h - step (h >= 0.0001): ", "h");
        if (checkLimits(n, h, a, b)) break;
    }

    previous_results = "";
    has_data = true;

    cout << "=======================================================================" << endl;
    if (a < b && h >(b - a))
    {
        cout << endl << yellow << "Note: Step 'h' (" << h << ") is larger than interval (b - a = " << (b - a)
            << "). Calculating only 1 step at x = " << a << "." << reset << endl;
    }

    for (double x = a; x <= b + h / 1000.0; x += h)
    {
        double y = calculateY(n, x);
        if (isinf(y))
        {
            cout << endl << red << "Error: Arithmetic overflow! Result 'y' is too large at x = " << x
                << ". Try smaller 'n' or adjust interval/step!" << reset << endl;
            previous_results += "x = " + to_string(x) + "  |  y = OVERFLOW\n";
            break;
        }
        cout << endl << "x= " << x << "\ny= " << y << endl;
        previous_results += "x = " + to_string(x) + "  |  y = " + to_string(y) + "\n";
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

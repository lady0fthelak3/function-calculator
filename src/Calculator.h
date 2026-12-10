#pragma once
#include <iostream>
#include <fstream>
#include <cmath>
#include <cstring>
#include <cctype>
#include <string>

class Validator
{
    private:
        static void skipSpaces(const char* str, int& i)
        {
            while (str[i] == ' ' || str[i] == '\t') i++;
        }
    public:
       static bool checkExtension(const char* filename, const char* ext)
       {
        int lenFile = (int)strlen(filename);
        int lenExt = (int)strlen(ext);
        if (lenFile < lenExt) return false;

        for (int i = 0; i < lenExt; i++)
        {
            if (tolower((unsigned char)filename[lenFile - lenExt + i]) != tolower((unsigned char)ext[i]))
            {
                return false;
            }
        }
        return true;
    }

    static void checkFileFormat(const char* filename)
    {
        if (!checkExtension(filename, ".txt") && !checkExtension(filename, ".csv"))
        {
            throw "Error: Only .txt and .csv files are supported!";
        }
    }

    static void checkInt(const char* str)
    {
        int i = 0;
        skipSpaces(str, i);

        if (str[i] == '\0')
        {
            throw "Error: Input is empty!";
        }

        if (str[i] == '-' || str[i] == '+') i++;

        bool hasDigits = false;
        int digitCount = 0;

        for (; str[i] != '\0'; i++)
        {
            if (str[i] == ' ' || str[i] == '\t') 
                break;

            if (str[i] == '.' || str[i] == ',')
            {
                throw "Error: Parameter 'n' must be a whole integer!";
            }
            if (str[i] < '0' || str[i] > '9')
            {
                throw "Error: Enter only digits, no letters or symbols!";
            }
            hasDigits = true;
            digitCount++;
        }

        skipSpaces(str, i);
        if (str[i] != '\0')
        {
            throw "Error: Enter only one integer without extra symbols!";
        }
        if (!hasDigits)
        {
            throw "Error: Enter digits, not just a sign!";
        }
        if (digitCount > 9)
        {
            throw "Error: Number is too large!";
        }
    }

    static void checkDouble(const char* str)
    {
        int i = 0;
        skipSpaces(str, i);

        if (str[i] == '\0')
        {
            throw "Error: Input is empty!";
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
                throw "Error: Use a dot '.' instead of a comma ','!";
            }
            if (str[i] == '.')
            {
                dotsCount++;
                if (dotsCount > 1)
                {
                    throw "Error: Too many dots in number!";
                }
            }
            else if (str[i] < '0' || str[i] > '9')
            {
                throw "Error: Enter a valid number without letters or symbols!";
            }
            else
            {
                hasDigits = true;
            }
            len++;
        }

        skipSpaces(str, i);
        if (str[i] != '\0')
        {
            throw "Error: Enter only one number without extra symbols!";
        }
        if (!hasDigits)
        {
            throw "Error: Enter digits, not just a sign or dot!";
        }
        if (len > 15)
        {
            throw "Error: Number is too long!";
        }
    }

    static void checkLimits(int n, double h, double a, double b)
    {
        if (n < 7 || n > 140)
        {
            throw "Error: 'n' must be between 7 and 140!";
        }
        if (a < -1000000.0 || a > 1000000.0 || b < -1000000.0 || b > 1000000.0)
        {
            throw "Error: Bounds 'a' and 'b' must be in [-1000000, 1000000]!";
        }
        if (a > b)
        {
            throw "Error: Lower bound 'a' cannot be greater than 'b'!";
        }
        if (h <= 0)
        {
            throw "Error: Step 'h' must be greater than 0!";
        }
        if (h < 0.0001)
        {
            throw "Error: Step 'h' is too small (minimum is 0.0001)!";
        }
        if ((b - a) / h > 10000)
        {
            throw "Error: Step 'h' is too small for this interval (max 10000 steps)!";
        }
    }
};

class Calculator
{
public:
    static bool readNextWord(std::istream& file, char* outWord, bool isCsv)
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
            else
            {
                throw "Error in file: Value is too long!";
            }
        }
        outWord[i] = '\0';
        return true;
    }

    static double calculateY(int n, double x)
    {
        double product = 1.0;
        if (x < 0)
        {
            for (int i = 4; i <= n - 3; i++)
            {
                product *= (i + x);
                if (isinf(product))
                {
                    throw "Error: Arithmetic overflow! Result 'y' is too large. Try smaller 'n'!";
                }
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
                    sum += (double)i * i * (j + (2.0 - x) / (i + 4.0));
                }
                product *= sum;
                if (isinf(product))
                {
                    throw "Error: Arithmetic overflow! Result 'y' is too large. Try smaller 'n'!";
                }
            }
            return product;
        }
    }

    static bool saveToFile(const char* filename, const std::string& results)
    {
        std::ofstream outFile(filename);
        if (!outFile.is_open())
        {
            return false;
        }
        outFile << results;
        outFile.close();
        return true;
    }
};

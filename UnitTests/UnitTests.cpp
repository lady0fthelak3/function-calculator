#include "pch.h"
#include "CppUnitTest.h"
#include "C:\Users\silen\Desktop\KhPI\Software engineering (Melnyk)\lab 2\src\Calculator.h"
#include <sstream>
#include <cstdio>

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

namespace UnitTests
{
    TEST_CLASS(Calculator_Tests)
    {
    public:

        TEST_METHOD(Test_Good_Negative_X)
        {
            int n = 7;
            double x = -3.0;
            double rightAnswer = 12.0;

            double myResult = Calculator::calculateY(n, x);

            Assert::AreEqual(rightAnswer, myResult, 0.0001);
        }

        TEST_METHOD(Test_Good_Zero_X)
        {
            int n = 7;
            double x = 0.0;
            double rightAnswer = 9.738988e+21;

            double myResult = Calculator::calculateY(n, x);

            Assert::AreEqual(rightAnswer, myResult, 1e+16);
        }

        TEST_METHOD(Test_Good_Positive_X)
        {
            int n = 7;
            double x = 2.0;
            double rightAnswer = 6.319106e+21;

            double myResult = Calculator::calculateY(n, x);

            Assert::AreEqual(rightAnswer, myResult, 1e+16);
        }

        TEST_METHOD(Test_Error_When_Number_Too_Big_Overflow)
        {
            int hugeN = 100;
            double x = 1.0;

            try
            {
                Calculator::calculateY(hugeN, x);
                Assert::Fail();
            }
            catch (const char*)
            {
                Assert::IsTrue(true);
            }
        }

        TEST_METHOD(Test_Good_Read_Words_From_Txt)
        {
            stringstream fakeTxtFile("7   0.5\n-3   5");
            char oneWord[100];
            bool isCsv = false;

            Assert::IsTrue(Calculator::readNextWord(fakeTxtFile, oneWord, isCsv));
            Assert::AreEqual("7", oneWord);

            Assert::IsTrue(Calculator::readNextWord(fakeTxtFile, oneWord, isCsv));
            Assert::AreEqual("0.5", oneWord);
        }

        TEST_METHOD(Test_Good_Read_Words_From_Csv)
        {
            stringstream fakeCsvFile("7; 0.5, -3; 5");
            char oneWord[100];
            bool isCsv = true;

            Assert::IsTrue(Calculator::readNextWord(fakeCsvFile, oneWord, isCsv));
            Assert::AreEqual("7", oneWord);

            Assert::IsTrue(Calculator::readNextWord(fakeCsvFile, oneWord, isCsv));
            Assert::AreEqual("0.5", oneWord);
        }

        TEST_METHOD(Test_Stop_When_File_Is_Empty)
        {
            stringstream emptyFile("    \n\t  ");
            char oneWord[100];

            bool foundWord = Calculator::readNextWord(emptyFile, oneWord, false);

            Assert::IsFalse(foundWord);
        }

        TEST_METHOD(Test_Good_Save_Results_To_File)
        {
            const char* testFileName = "unit_test_output.txt";
            string textToSave = "x = -3 | y = 12\n";

            bool savedOk = Calculator::saveToFile(testFileName, textToSave);
            Assert::IsTrue(savedOk);

            ifstream openedFile(testFileName);
            Assert::IsTrue(openedFile.is_open());
            string lineFromFile;
            getline(openedFile, lineFromFile);
            openedFile.close();
            remove(testFileName);

            Assert::AreEqual(string("x = -3 | y = 12"), lineFromFile);
        }
    };

    TEST_CLASS(Validator_Tests)
    {
    public:

        TEST_METHOD(Test_Good_Csv_Extension_Big_Letters)
        {
            const char* fileName = "DATA.CSV";
            Assert::IsTrue(Validator::checkExtension(fileName, ".csv"));
        }

        TEST_METHOD(Test_Wrong_Exe_Extension)
        {
            const char* fileName = "program.exe";
            Assert::IsFalse(Validator::checkExtension(fileName, ".txt"));
        }

        TEST_METHOD(Test_Good_Txt_Format)
        {
            const char* fileName = "task.txt";
            try
            {
                Validator::checkFileFormat(fileName);
                Assert::IsTrue(true);
            }
            catch (...)
            {
                Assert::Fail();
            }
        }

        TEST_METHOD(Test_Error_When_Xlsx_Format_Given)
        {
            const char* badFileName = "table.xlsx";
            try
            {
                Validator::checkFileFormat(badFileName);
                Assert::Fail();
            }
            catch (const char*)
            {
                Assert::IsTrue(true);
            }
        }

        TEST_METHOD(Test_Good_Positive_Integer)
        {
            const char* goodInput = "10";
            try
            {
                Validator::checkInt(goodInput);
                Assert::IsTrue(true);
            }
            catch (...)
            {
                Assert::Fail();
            }
        }

        TEST_METHOD(Test_Error_When_Letters_In_Integer)
        {
            const char* badInput = "abc";
            try
            {
                Validator::checkInt(badInput);
                Assert::Fail();
            }
            catch (const char*)
            {
                Assert::IsTrue(true);
            }
        }

        TEST_METHOD(Test_Error_When_Comma_Used_Instead_Of_Dot)
        {
            const char* badInput = "0,5";
            try
            {
                Validator::checkDouble(badInput);
                Assert::Fail();
            }
            catch (const char*)
            {
                Assert::IsTrue(true);
            }
        }

        TEST_METHOD(Test_Good_Normal_Limits)
        {
            try
            {
                Validator::checkLimits(7, 0.5, -3.0, 5.0);
                Assert::IsTrue(true);
            }
            catch (...)
            {
                Assert::Fail();
            }
        }

        TEST_METHOD(Test_Error_When_N_Smaller_Than_7)
        {
            int smallN = 5;
            try
            {
                Validator::checkLimits(smallN, 0.5, -3.0, 5.0);
                Assert::Fail();
            }
            catch (const char*)
            {
                Assert::IsTrue(true);
            }
        }

        TEST_METHOD(Test_Error_When_A_Bigger_Than_B)
        {
            double a = 10.0;
            double b = 2.0;
            try
            {
                Validator::checkLimits(7, 0.5, a, b);
                Assert::Fail();
            }
            catch (const char*)
            {
                Assert::IsTrue(true);
            }
        }
    };
}

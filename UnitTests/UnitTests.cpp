#include "pch.h"
#include "CppUnitTest.h"
#include "C:\Users\silen\Desktop\KhPI\Software engineering (Melnyk)\lab 2\src\Calculator.h"
#include <sstream>
#include <fstream>
#include <string>
#include <cstdio>

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

namespace UnitTests
{
    TEST_CLASS(Calculator_Tests)
    {
    public:

        TEST_METHOD(calculateY_n7andxMinus3_12returned) //x < 0 (returns 12) 
        {
            int n = 7;
            double x = -3.0;
            double expected = 12.0;

            double actual = Calculator::calculateY(n, x);

            Assert::AreEqual(expected, actual, 0.0001);
        }

        TEST_METHOD(calculateY_n7andx0_9e21returned) //x = 0
        {
            int n = 7;
            double x = 0.0;
            double expected = 9.738988e+21;

            double actual = Calculator::calculateY(n, x);

            Assert::AreEqual(expected, actual, 1e+16);
        }

        TEST_METHOD(calculateY_n7andx2_6e21returned) //x > 0
        {
            int n = 7;
            double x = 2.0;
            double expected = 6.319106e+21;

            double actual = Calculator::calculateY(n, x);

            Assert::AreEqual(expected, actual, 1e+16);
        }

		TEST_METHOD(calculateY_n100andx1_exceptionThrown) // tests overflow for  large n (OVERFLOW ) 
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

        TEST_METHOD(readNextWord_tooLongToken_exceptionThrown) // tests reading a token that is too long
        {
            std::string longStr(120, '5');             
            std::stringstream fakeFile(longStr);
            char oneWord[100];

            try
            {
                Calculator::readNextWord(fakeFile, oneWord, false);
                Assert::Fail();
            }
            catch (const char*)
            {
                Assert::IsTrue(true);
            }
        }

		TEST_METHOD(readNextWord_txtStream_wordsRead) // tests reading words from a text stream with spaces and empty lines
        {
            std::stringstream fakeTxtFile("7   0.5\n-3   5");
            char oneWord[100];

            Assert::IsTrue(Calculator::readNextWord(fakeTxtFile, oneWord, false));
            Assert::AreEqual("7", oneWord);

            Assert::IsTrue(Calculator::readNextWord(fakeTxtFile, oneWord, false));
            Assert::AreEqual("0.5", oneWord);
        }

		TEST_METHOD(readNextWord_csvStream_wordsRead) // test reading file with CSV format with commas and semicolons £
        {
            std::stringstream fakeCsvFile("7; 0.5, -3; 5");
            char oneWord[100];

            Assert::IsTrue(Calculator::readNextWord(fakeCsvFile, oneWord, true));
            Assert::AreEqual("7", oneWord);

            Assert::IsTrue(Calculator::readNextWord(fakeCsvFile, oneWord, true));
            Assert::AreEqual("0.5", oneWord);
        }

		TEST_METHOD(readNextWord_emptyStream_falseReturned) // tests reading from an empty file
        {
            std::stringstream emptyFile("    \n\t  ");
            char oneWord[100];

            bool foundWord = Calculator::readNextWord(emptyFile, oneWord, false);

            Assert::IsFalse(foundWord);
        }

        
		TEST_METHOD(saveToFile_validData_trueReturned) //file saving and deletion test
        {
            const char* testFileName = "unit_test_output.txt";
            std::string textToSave = "x = -3 | y = 12\n";

            bool savedOk = Calculator::saveToFile(testFileName, textToSave);
            Assert::IsTrue(savedOk);

            std::ifstream openedFile(testFileName);
            Assert::IsTrue(openedFile.is_open());
            std::string lineFromFile;
            std::getline(openedFile, lineFromFile);
            openedFile.close();
            remove(testFileName);

            Assert::AreEqual(std::string("x = -3 | y = 12"), lineFromFile);
        }
    };

    TEST_CLASS(Validator_Tests)
    {
    public:

		TEST_METHOD(checkExtension_uppercaseCsv_trueReturned) // test uppercase extension
        {
            Assert::IsTrue(Validator::checkExtension("DATA.CSV", ".csv"));
        }

        TEST_METHOD(checkFileFormat_validCsv_exceptionNotThrown) //format .csv is valid 
        {
            try
            {
                Validator::checkFileFormat("task.csv");
                Assert::IsTrue(true);
            }
            catch (...)
            {
                Assert::Fail();
            }
        }
        TEST_METHOD(checkExtension_wrongExe_falseReturned) // test wrong extension 

        {
            Assert::IsFalse(Validator::checkExtension("program.exe", ".txt"));
        }

        TEST_METHOD(checkFileFormat_validTxt_exceptionNotThrown) //format .txt is valid 
        {
            try
            {
                Validator::checkFileFormat("task.txt");
                Assert::IsTrue(true);
            }
            catch (...)
            {
                Assert::Fail();
            }
        }

		TEST_METHOD(checkFileFormat_invalidXlsx_exceptionThrown) //format .xlsx is invalid
        {
            try
            {
                Validator::checkFileFormat("table.xlsx");
                Assert::Fail();
            }
            catch (const char*)
            {
                Assert::IsTrue(true);
            }
        }

		TEST_METHOD(checkInt_valid10_exceptionNotThrown) // tests valid integer input
        {
            try
            {
                Validator::checkInt("10");
                Assert::IsTrue(true);
            }
            catch (...)
            {
                Assert::Fail();
            }
        }

		TEST_METHOD(checkInt_lettersAbc_exceptionThrown) // tests invalid integer input with letters
        {
            try
            {
                Validator::checkInt("abc");
                Assert::Fail();
            }
            catch (const char*)
            {
                Assert::IsTrue(true);
            }
        }

        TEST_METHOD(checkInt_signOnly_exceptionThrown) // only symbol sign without numbers throws error
        {
            try
            {
                Validator::checkInt("-");
                Assert::Fail();
            }
            catch (const char*)
            {
                Assert::IsTrue(true);
            }
        }
		TEST_METHOD(checkInt_emptyString_exceptionThrown) // only spaces or empty string instead of a number should throw an error
        {
            try
            {
                Validator::checkInt("   ");
                Assert::Fail();
            }
            catch (const char*)
            {
                Assert::IsTrue(true);
            }
        }

		TEST_METHOD(checkDouble_valid0dot5_exceptionNotThrown) // tests valid double input (with dot)
        {
            try
            {
                Validator::checkDouble("0.5");
                Assert::IsTrue(true);
            }
            catch (...)
            {
                Assert::Fail();
            }
        }

		TEST_METHOD(checkDouble_comma0comma5_exceptionThrown) // tests invalid double input (with comma instead of dot)
        {
            try
            {
                Validator::checkDouble("0,5");
                Assert::Fail();
            }
            catch (const char*)
            {
                Assert::IsTrue(true);
            }
        }

        TEST_METHOD(checkDouble_symbolsOnly_exceptionThrown) // only special symbols without numbers should throw an error
        {
            try
            {
                Validator::checkDouble("@#$!");
                Assert::Fail();
            }
            catch (const char*)
            {
                Assert::IsTrue(true);
            }
        }
		TEST_METHOD(checkLimits_validParams_exceptionNotThrown) // tests valid parameters for checkLimits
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

        TEST_METHOD(checkLimits_n5_exceptionThrown) // tests invalid parameter n<7 
        {
            try
            {
                Validator::checkLimits(5, 0.5, -3.0, 5.0);
                Assert::Fail();
            }
            catch (const char*)
            {
                Assert::IsTrue(true);
            }
        }

        TEST_METHOD(checkLimits_aGreaterThanB_exceptionThrown) // tests invalid parameter a > b
        {
            try
            {
                Validator::checkLimits(7, 0.5, 10.0, 2.0);
                Assert::Fail();
            }
            catch (const char*)
            {
                Assert::IsTrue(true);
            }
        }
        TEST_METHOD(checkLimits_tooManySteps_exceptionThrown) // tests invalid parameter h > (b - a), step too small for the interval
        {
            try
            {
                Validator::checkLimits(7, 0.001, 0.0, 100.0);
                Assert::Fail();
            }
            catch (const char*)
            {
                Assert::IsTrue(true);
            }
        }

        TEST_METHOD(checkLimits_outOfBoundsA_exceptionThrown) // tests invalid parameter a < -1000000, 
        {
            try
            {
                Validator::checkLimits(7, 1.0, -2000000.0, 5.0);
                Assert::Fail();
            }
            catch (const char*)
            {
                Assert::IsTrue(true);
            }
        }

        TEST_METHOD(checkLimits_stepTooSmall_exceptionThrown) // tests invalid parameter h < 0.0001
        {
            try
            {
                Validator::checkLimits(7, 0.00001, -3.0, 5.0);
                Assert::Fail();
            }
            catch (const char*)
            {
                Assert::IsTrue(true);
            }
        }
    };
}

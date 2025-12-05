#include "pch.h"
#include "CppUnitTest.h"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

namespace UnitTest113
{
	TEST_CLASS(UnitTest113)
	{
	public:
		
		TEST_METHOD(TestMethod1)
		{
#include <iostream>
#include <string>
#include <vector>
#include <limits>
#include "textfile.h"

            using namespace std;

            void PrintMenu() {
                cout << "\nMenu:\n";
                cout << "1.Create file\n";
                cout << "2.Append\n";
                cout << "3.Show file\n";
                cout << "4.Process file\n";
                cout << "5.Replace line\n";
                cout << "6.Delete line\n";
                cout << "0.Exit\nChoice: ";
            }

            int main() {
                string infile, outfile;

                cout << "Enter input filename: ";
                getline(cin, infile);

                cout << "Enter output filename: ";
                getline(cin, outfile);

                while (true) {
                    PrintMenu();

                    int choice;
                    if (!(cin >> choice)) {
                        cin.clear();
                        cin.ignore(numeric_limits<streamsize>::max(), '\n');
                        cout << "Invalid input!\n";
                        continue;
                    }
                    cin.ignore(numeric_limits<streamsize>::max(), '\n');  // ОЧИЩЕННЯ

                    if (choice == 0) break;

                    if (choice == 1) CreateTextFile(infile);
                    else if (choice == 2) AppendToTextFile(infile);
                    else if (choice == 3) {
                        auto lines = ReadAllLines(infile);
                        for (size_t i = 0; i < lines.size(); i++)
                            cout << i + 1 << ": " << lines[i] << "\n";
                    }
                    else if (choice == 4) {
                        auto stats = ProcessFileLines(infile);
                        WriteResults(outfile, infile, stats);
                    }
                    else if (choice == 5) {
                        int ln;
                        cout << "Line number: ";
                        cin >> ln;
                        cin.ignore(numeric_limits<streamsize>::max(), '\n');

                        string newLine;
                        cout << "New content: ";
                        getline(cin, newLine);

                        ReplaceLine(infile, ln, newLine);
                    }
                    else if (choice == 6) {
                        int ln;
                        cout << "Line number: ";
                        cin >> ln;
                        cin.ignore(numeric_limits<streamsize>::max(), '\n');

                        DeleteLine(infile, ln);
                    }
                }

                return 0;
            }
		}
	};
}

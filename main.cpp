#include "head.h"


int main() {
    cv::utils::logging::setLogLevel(cv::utils::logging::LogLevel::LOG_LEVEL_SILENT);

    string key;
    vector<int> numbers = vector<int>();

    vector<int> inputNumbers = getUserInput();

    if (!inputNumbers.empty()) {
        RBT (inputNumbers);
    }

   while (true){
        cout << "------------------------------------------" << endl
            << "n - build new tree" << endl
            << "+ - add new element" << endl 
            << "- - delete element" << endl 
            << "c - cancel" << endl 
            << "Choose your next step: ";

        getline(cin, key);

        if (key == "n"){
            inputNumbers = getUserInput();

            if (!inputNumbers.empty()) {
                RBT(inputNumbers);
            }
        }
        else if (key == "+") {
            string newElem;
            while (true) {
                cout << "Input new element: ";
                getline(cin, newElem);
                newElem = trimfnc(newElem);
                if (checkLetter(newElem)) {
                    inputNumbers.push_back(stoi(newElem));
                    RBT(inputNumbers);
                    break;
                }
                else {
                    cout << "Bad input\n";
                }
                
            }
        }
        else if (key == "-") {
            string delElem;
            while (true) {
                cout << "Input element to delete: ";
                getline(cin, delElem);
                delElem = trimfnc(delElem);

                if (checkLetter(delElem)) {
                    int num = stoi(delElem);
                    if (containNum(inputNumbers, num)) {
                        inputNumbers.erase(remove(inputNumbers.begin(), inputNumbers.end(), num), inputNumbers.end());
                        RBT(inputNumbers);
                        break;
                    }
                }
                cout << "Bad element. It's out of range!" << endl
                    << "- - delete element" << endl
                    << "e - exit" << endl
                    << "Choose variant: " << endl;
                getline(cin, key);
                if (key == "e") {
                    break;
                }
            }
        }
        else if (key == "c") {
            break;
        }
        else {
            cout << "Incorrect input" << endl;
        }
    }
}
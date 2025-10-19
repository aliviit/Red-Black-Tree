#include "head.h"

//Выбор ввода информации
vector<int> getUserInput() {
    string key, name, list;
    vector<int> numbers;

    while (true) {
        cout << "----------------------" << endl
            << "a - read from file\n"
            << "b - enter manually\n"
            << "c - cancel\n"
            << "Choose input method: ";

        getline(cin, key);

        if (key == "a") {
            cout << "Enter file name: ";
            getline(cin, name);
            numbers = readFile(name);
            if (!numbers.empty()) return numbers;
        }
        else if (key == "b") {
            cout << "Enter numbers separated by spaces: ";
            getline(cin, list);
            numbers = readInput(list);
            if (!numbers.empty()) return numbers;
            cout << "No valid numbers entered. Try again.\n";
        }
        else if (key == "c") {
            exit(0);
        }
        else {
            cout << "Invalid option! Please try again.\n";
        }
    }
}

//обрезаем пробелы
string trimfnc(string str) {
    const char* typeOfWhitespaces = " \t\n\r\f\v";
    str.erase(str.find_last_not_of(typeOfWhitespaces) + 1);
    str.erase(0, str.find_first_not_of(typeOfWhitespaces));
    return str;
}

//проверка на ввод букв
bool checkLetter(string val) {
    bool valid = true;

    for (char c : val) {
        if (!isdigit(c) && c != '-' && c != '+' && c != ' ' && val.find("  ") != string::npos) {
            valid = false;
            break;
        }
    }
    if (valid && !val.empty()) {
        return true;
    }
    return false;
}

//читаем файл
vector<int> readFile(string name) {
    ifstream file(name);
    string numbers;
    numbers = trimfnc(numbers);
    vector<int> result;

    if (!file.is_open()) {
        cout << "Bad file" << endl;
        return result;
    }

    getline(file, numbers);
    istringstream lineStream(numbers);
    string s;

    if (checkLetter(numbers)){
        while (getline(lineStream, s, ' ')) {
            result.push_back(stoi(s));
        }
        file.close();
        return result;
    }
    else {
        cout << "Error! Input numbers" << endl;
    }
    
    return {};
}

//читаем из пользовательского ввода
vector<int> readInput(string list) {
    vector<int> result;
    list = trimfnc(list);

    istringstream lineStream(list);
    string s;
    if (checkLetter(list)) {
        while (getline(lineStream, s, ' ')) {
            result.push_back(stoi(s));
        }
    }
    else {
        cout << "Error! Input numbers" << endl;
    }
    return result;
}

//проверка на содержание числа
bool containNum(vector<int> spisok, int num) {
    return find(spisok.begin(), spisok.end(), num) != spisok.end();
}

//сортировка вводимых значения
vector<int> alternateSort(vector<int>& nums) {
    if (nums.empty()) return {};

    sort(nums.begin(), nums.end());

    vector<int> result;
    int n = nums.size();
    int mid = n / 2;

    result.push_back(nums[mid]);

    int left = mid - 1;
    int right = mid + 1;

    while (left >= 0 || right < n) {
        if (right < n) {
            result.push_back(nums[right++]);
        }
        if (left >= 0) {
            result.push_back(nums[left--]);
        }
    }

    return result;
}

//рисуем ноду
void drawNode(Mat image, node* element, int x, int y, int radius, int deep = 1) {

    int HORIZONTALE_DISTANCE = 150;
    int VERTICAL_DISTANCE = 100;

    int fontFace = FONT_HERSHEY_DUPLEX;
    double fontScale = 1.0;
    int thickness = 0;
    int baseline = 0;
    int distanceBetweenNodes = 200;

    if (element == nullptr) {
        radius /= 3;
        circle(image, Point(x, y), radius, circleColor_B, -1, LINE_AA);
        return;
    }
    Size textSize = getTextSize(to_string(element->value), fontFace, fontScale, thickness, &baseline);

    Point textOrg(x - textSize.width / 2, y + textSize.height / 2);


    line(image, Point(x, y), Point(x - (distanceBetweenNodes / deep), y + VERTICAL_DISTANCE), circleColor_B, thickness = 3);
    line(image, Point(x, y), Point(x + (distanceBetweenNodes / deep), y + VERTICAL_DISTANCE), circleColor_B, thickness = 3);

    circle(image, Point(x, y), radius, element->color ? circleColor_R : circleColor_B, -1, LINE_AA);
    putText(image, to_string(element->value), textOrg, fontFace, fontScale, textColor_B, thickness, LINE_AA);

    drawNode(image, element->left, x - (distanceBetweenNodes / deep), y + VERTICAL_DISTANCE, radius, deep + 1);
    drawNode(image, element->right, x + (distanceBetweenNodes / deep), y + VERTICAL_DISTANCE, radius, deep + 1);

}

//рисуем дерево
bool drawTree(node* root, bool empty = false, int deep = 5) {
    int IMAGE_WIDTH = 1000;
    int IMAGE_HEIGHT = 800;

    Mat image(IMAGE_HEIGHT, IMAGE_WIDTH, CV_8UC3, Scalar(219, 219, 219));

    if (!empty) {
        node* parent = root;

        drawNode(image, root, IMAGE_WIDTH / 2, 60, 30);
    }

    imshow("Red_Black Tree", image);
    waitKey(0);
    return true;
}

//строим дерево
void RBT(vector<int> numbers) {
    if (numbers.empty()) {
        drawTree(nullptr, true);
        return;
    }

    Tree tree;
    node root(numbers[0]);
    tree.setRoot(&root);

    for (int num : alternateSort(numbers)) {
        node* _node = new node(num);
        tree.addNode(_node);
    }
    drawTree(tree.getRoot());
}
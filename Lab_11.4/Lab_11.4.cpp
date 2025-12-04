#include <iostream>
#include <fstream>
#include <string>
#include <iomanip>
#include <cmath>      
#include <Windows.h>  

using namespace std;

struct Vershuna {
    double x, y;
};

struct Triangle {
    Vershuna p1;
    Vershuna p2;
    Vershuna p3;
};

void Menu(const char* inputFile, const char* outputFile);
void CreateInputFile(const char* filename);
void ProcessFiles(const char* inputFile, const char* outputFile);

Triangle InputTriangle();
double CalculateDistance(Vershuna a, Vershuna b);
string GetTriangleType(const Triangle& t, double& p, double& s); // Повертає тип
bool ReadTriangle(ifstream& f, Triangle& t);
void WriteTriangleResult(ofstream& f, const Triangle& t, const string& type);

int main()
{
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);

    char inputFile[100];
    char outputFile[100] = "result.txt";

    cout << "Введіть ім'я вхідного файлу: "; cin.getline(inputFile, 99);

    Menu(inputFile, outputFile);

    return 0;
}

void Menu(const char* inputFile, const char* outputFile)
{
    int menuItem;
    do {
        cout << endl << "Виберіть дію: " << endl;
        cout << " [1] - Створити вхідний файл (ввести координати)" << endl;
        cout << " [2] - Обробити файл (визначити тип трикутників і записати у новий файл)" << endl;
        cout << " [0] - Вихід" << endl;
        cout << "=====================================" << endl;
        cout << "Введіть номер пункту: ";
        cin >> menuItem;
        cin.ignore();

        switch (menuItem)
        {
        case 1:
            CreateInputFile(inputFile);
            break;
        case 2:
            ProcessFiles(inputFile, outputFile);
            break;
        case 0:
            cout << "Робота завершена." << endl;
            break;
        default:
            cout << "Помилка: Невірний пункт меню" << endl;
        }
    } while (menuItem != 0);
}

// Запис даних у файл (лише координати для вхідного файлу)
void WriteTriangle(ofstream& f, const Triangle& t)
{
    f << t.p1.x << " " << t.p1.y << " "
        << t.p2.x << " " << t.p2.y << " "
        << t.p3.x << " " << t.p3.y << endl;
}

// Створення файлу з початковими даними
void CreateInputFile(const char* filename)
{
    ofstream fout(filename);
    if (!fout.is_open()) {
        cerr << "Помилка відкриття файлу" << endl;
        return;
    }

    char ch;
    do {
        cout << endl << "--- Додавання координат трикутника ---" << endl;
        Triangle t = InputTriangle();
        WriteTriangle(fout, t);

        cout << "Додати ще? (y/n): ";
        cin >> ch;
        cin.ignore();
    } while (ch == 'y' || ch == 'Y');

    fout.close();
    cout << "Вхідний файл успішно сформовано." << endl;
}


Triangle InputTriangle()
{
    Triangle t;
    cout << "Введіть координати вершини A (x y): ";
    cin >> t.p1.x >> t.p1.y;
    cout << "Введіть координати вершини B (x y): ";
    cin >> t.p2.x >> t.p2.y;
    cout << "Введіть координати вершини C (x y): ";
    cin >> t.p3.x >> t.p3.y;
    cin.ignore(); 
    return t;
}

double CalculateDistance(Vershuna a, Vershuna b)
{
    return sqrt(pow(b.x - a.x, 2) + pow(b.y - a.y, 2));
}

string GetTriangleType(const Triangle& t, double& perimeter, double& area)
{
    double a = CalculateDistance(t.p1, t.p2);
    double b = CalculateDistance(t.p2, t.p3);
    double c = CalculateDistance(t.p3, t.p1);

    if (a+b<c) {
        return "Не трикутник";
    }

    const double eps = 0.001;

    // Перевірка на рівносторонній
    if (abs(a - b) < eps && abs(b - c) < eps) {
        return "Рівносторонній";
    }

    // Перевірка на прямокутний (Теорема Піфагора: a^2 + b^2 = c^2)
    bool Priamokut = (abs(a * a + b * b - c * c) < eps) ||
        (abs(a * a + c * c - b * b) < eps) ||
        (abs(b * b + c * c - a * a) < eps);

    // Перевірка на рівнобедрений
    bool Rivnobedr = (abs(a - b) < eps) || (abs(a - c) < eps) || (abs(b - c) < eps);

    if (Priamokut && Rivnobedr) return "Прямокутний рівнобедрений";
    if (Priamokut) return "Прямокутний";
    if (Rivnobedr) return "Рівнобедрений";

    return "Різносторонній";
}

// Запис результату (координати + тип) у вихідний файл
void WriteTriangleResult(ofstream& f, const Triangle& t, const string& type)
{
    f << "A(" << t.p1.x << "," << t.p1.y << ") "
        << "B(" << t.p2.x << "," << t.p2.y << ") "
        << "C(" << t.p3.x << "," << t.p3.y << ") "
        << type << endl;
}

// Читання координат з файлу
bool ReadTriangle(ifstream& f, Triangle& t)
{
    if (f >> t.p1.x >> t.p1.y >> t.p2.x >> t.p2.y >> t.p3.x >> t.p3.y) {
        return true;
    }
    return false;
}

void ProcessFiles(const char* inputFile, const char* outputFile)
{
    ifstream fin(inputFile);
    if (!fin.is_open()) {
        cerr << "Помилка: Не вдалося відкрити вхідний файл (" << inputFile << ")" << endl;
        return;
    }

    ofstream fout(outputFile);
    if (!fout.is_open()) {
        cerr << "Помилка: Не вдалося створити вихідний файл (" << outputFile << ")" << endl;
        fin.close(); 
        return;
    }

    Triangle t;
    int count = 0;

    while (ReadTriangle(fin, t))
    {
        double p, s;
        string type = GetTriangleType(t, p, s);

        WriteTriangleResult(fout, t, type);
        count++;
    }

    fin.close();
    fout.close();
    cout << "Обробку завершено. Оброблено записів: " << count << endl;
    cout << "Результати збережено у файл: " << outputFile << endl;
}

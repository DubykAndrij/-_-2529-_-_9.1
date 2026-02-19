#include <iostream>
#include <iomanip>
#include <string>
#include <vector>
#include <windows.h>

using namespace std;

enum Speciality { COMPUTER_SCIENCE, INFORMATICS, MATH_ECON, PHYS_INF, HANDICRAFT };

string specialityStr[] = {
    "Комп'ютерні науки",
    "Інформатика",
    "Математика та економіка",
    "Фізика та інформатика",
    "Трудове навчання"
};

union ThirdGrade {
    int programming;      
    int numericalMethods; 
    int pedagogy;         
};

struct Student {
    string surname;
    int course;
    Speciality speciality;
    int physicsGrade;
    int mathGrade;
    ThirdGrade extraGrade;
};

void createArray(Student* p, int n);
void printArray(Student* p, int n);
void printHonorStudents(Student* p, int n);
double calculateHighAveragePercentage(Student* p, int n);

int main() {
    SetConsoleOutputCP(1251);
    SetConsoleCP(1251);
    int n;
    cout << "Введіть кількість студентів: ";
    cin >> n;

    Student* students = new Student[n];

    createArray(students, n);
    printArray(students, n);

    cout << "\nСтуденти, які вчаться на 'відмінно':" << endl;
    printHonorStudents(students, n);

    double percentage = calculateHighAveragePercentage(students, n);
    cout << "\nПроцент студентів із середнім балом > 4.5: " << fixed << setprecision(2) << percentage << "%" << endl;

    delete[] students;
    return 0;
}

void createArray(Student* p, int n) {
    int specIndex;
    for (int i = 0; i < n; i++) {
        cout << "\nСтудент №" << i + 1 << ":" << endl;
        cout << " Прізвище: "; cin >> p[i].surname;
        cout << " Курс: "; cin >> p[i].course;
        cout << " Спеціальність (0 - КН, 1 - ІНФ, 2 - МЕ, 3 - ФІ, 4 - ТН): ";
        cin >> specIndex;
        p[i].speciality = (Speciality)specIndex;

        cout << " Оцінка з фізики: "; cin >> p[i].physicsGrade;
        cout << " Оцінка з математики: "; cin >> p[i].mathGrade;

        if (p[i].speciality == COMPUTER_SCIENCE) {
            cout << " Оцінка з програмування: "; cin >> p[i].extraGrade.programming;
        }
        else if (p[i].speciality == INFORMATICS) {
            cout << " Оцінка з чисельних методів: "; cin >> p[i].extraGrade.numericalMethods;
        }
        else {
            cout << " Оцінка з педагогіки: "; cin >> p[i].extraGrade.pedagogy;
        }
    }
}

void printArray(Student* p, int n) {
    cout << "\n" << setfill('=') << setw(115) << "=" << endl;
    cout << setfill(' ') << "| " << setw(3) << "№"
        << " | " << setw(15) << "Прізвище"
        << " | " << setw(5) << "Курс"
        << " | " << setw(25) << "Спеціальність"
        << " | " << setw(4) << "Фіз"
        << " | " << setw(4) << "Мат"
        << " | " << setw(6) << "Прог"
        << " | " << setw(6) << "ЧисМ"
        << " | " << setw(6) << "Пед" << " |" << endl;
    cout << setfill('-') << setw(115) << "-" << endl;
    cout << setfill(' ');

    for (int i = 0; i < n; i++) {
        cout << "| " << setw(3) << i + 1
            << " | " << setw(15) << p[i].surname
            << " | " << setw(5) << p[i].course
            << " | " << setw(25) << specialityStr[p[i].speciality]
            << " | " << setw(4) << p[i].physicsGrade
            << " | " << setw(4) << p[i].mathGrade;

        if (p[i].speciality == COMPUTER_SCIENCE) {
            cout << " | " << setw(6) << p[i].extraGrade.programming << " | " << setw(6) << "-" << " | " << setw(6) << "-" << " |" << endl;
        }
        else if (p[i].speciality == INFORMATICS) {
            cout << " | " << setw(6) << "-" << " | " << setw(6) << p[i].extraGrade.numericalMethods << " | " << setw(6) << "-" << " |" << endl;
        }
        else {
            cout << " | " << setw(6) << "-" << " | " << setw(6) << "-" << " | " << setw(6) << p[i].extraGrade.pedagogy << " |" << endl;
        }
    }
    cout << setfill('=') << setw(115) << "=" << endl;
    cout << setfill(' ');
}

void printHonorStudents(Student* p, int n) {
    bool found = false;
    for (int i = 0; i < n; i++) {
        int g3 = (p[i].speciality == COMPUTER_SCIENCE) ? p[i].extraGrade.programming :
            (p[i].speciality == INFORMATICS) ? p[i].extraGrade.numericalMethods :
            p[i].extraGrade.pedagogy;

        if (p[i].physicsGrade == 5 && p[i].mathGrade == 5 && g3 == 5) {
            cout << p[i].surname << endl;
            found = true;
        }
    }
    if (!found) cout << "Відмінників не знайдено." << endl;
}

double calculateHighAveragePercentage(Student* p, int n) {
    if (n == 0) return 0.0;
    int count = 0;
    for (int i = 0; i < n; i++) {
        int g3 = (p[i].speciality == COMPUTER_SCIENCE) ? p[i].extraGrade.programming :
            (p[i].speciality == INFORMATICS) ? p[i].extraGrade.numericalMethods :
            p[i].extraGrade.pedagogy;

        double avg = (p[i].physicsGrade + p[i].mathGrade + g3) / 3.0;
        if (avg > 4.5) {
            count++;
        }
    }
    return (double)count / n * 100.0;
}
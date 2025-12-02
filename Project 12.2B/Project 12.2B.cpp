#include <iostream>
#include <fstream>
#include <iomanip>
#include <string>

using namespace std;

// Перелік спеціальностей
enum Speciality { CS, IT, MATH_ECON, PHYS_IT, LABOR_ED };

// Об'єднання для третьої оцінки
union ThirdGrade {
    int programming;
    int numericalMethods;
    int pedagogy;
};

// Структура для студента
struct Student {
    char surname[50];
    int course;
    Speciality speciality;
    int physics;
    int math;
    ThirdGrade third;
};

// Функція для введення студентів у файл
void inputStudents(const string& filename, int n) {
    ofstream fout(filename, ios::binary);
    if (!fout) {
        cout << "Error opening file for writing.\n";
        return;
    }

    for (int i = 0; i < n; ++i) {
        Student s;
        cout << "Student " << i + 1 << " surname: ";
        cin >> s.surname;
        cout << "Course: ";
        cin >> s.course;
        int spec;
        cout << "Speciality (0-CS,1-IT,2-MATH_ECON,3-PHYS_IT,4-LABOR_ED): ";
        cin >> spec;
        s.speciality = static_cast<Speciality>(spec);

        cout << "Physics grade: ";
        cin >> s.physics;
        cout << "Math grade: ";
        cin >> s.math;

        // Третя оцінка залежно від спеціальності
        switch (s.speciality) {
        case CS:
            cout << "Programming grade: ";
            cin >> s.third.programming;
            break;
        case IT:
            cout << "Numerical Methods grade: ";
            cin >> s.third.numericalMethods;
            break;
        default:
            cout << "Pedagogy grade: ";
            cin >> s.third.pedagogy;
            break;
        }

        fout.write(reinterpret_cast<char*>(&s), sizeof(Student));
    }

    fout.close();
}

// Функція для виведення файлу на екран
void displayFile(const string& filename) {
    ifstream fin(filename, ios::binary);
    if (!fin) {
        cout << "Error opening file for reading.\n";
        return;
    }

    cout << left << setw(5) << "No"
        << setw(15) << "Surname"
        << setw(7) << "Course"
        << setw(15) << "Speciality"
        << setw(8) << "Physics"
        << setw(8) << "Math"
        << setw(12) << "Programming"
        << setw(15) << "NumericalMethods"
        << setw(8) << "Pedagogy" << endl;

    Student s;
    int count = 1;
    while (fin.read(reinterpret_cast<char*>(&s), sizeof(Student))) {
        cout << setw(5) << count
            << setw(15) << s.surname
            << setw(7) << s.course;

        string specStr;
        switch (s.speciality) {
        case CS: specStr = "CS"; break;
        case IT: specStr = "IT"; break;
        case MATH_ECON: specStr = "MATH_ECON"; break;
        case PHYS_IT: specStr = "PHYS_IT"; break;
        case LABOR_ED: specStr = "LABOR_ED"; break;
        }

        cout << setw(15) << specStr
            << setw(8) << s.physics
            << setw(8) << s.math;

        // Третя оцінка
        cout << setw(12);
        if (s.speciality == CS) cout << s.third.programming; else cout << "-";
        cout << setw(15);
        if (s.speciality == IT) cout << s.third.numericalMethods; else cout << "-";
        cout << setw(8);
        if (s.speciality != CS && s.speciality != IT) cout << s.third.pedagogy; else cout << "-";

        cout << endl;
        count++;
    }

    fin.close();
}

// Функція для обчислення кількості оцінок з фізики
void countPhysicsGrades(const string& filename, int& cnt5, int& cnt4, int& cnt3) {
    ifstream fin(filename, ios::binary);
    cnt5 = cnt4 = cnt3 = 0;

    if (!fin) return;

    Student s;
    while (fin.read(reinterpret_cast<char*>(&s), sizeof(Student))) {
        if (s.physics == 5) cnt5++;
        else if (s.physics == 4) cnt4++;
        else if (s.physics == 3) cnt3++;
    }

    fin.close();
}

// Функція для обчислення кількості студентів з високими оцінками
int countHighGradesStudents(const string& filename) {
    ifstream fin(filename, ios::binary);
    if (!fin) return 0;

    int count = 0;
    Student s;
    while (fin.read(reinterpret_cast<char*>(&s), sizeof(Student))) {
        if ((s.physics == 4 || s.physics == 5) && (s.math == 4 || s.math == 5))
            count++;
    }

    fin.close();
    return count;
}

int main() {
    string filename;
    cout << "Enter filename: ";
    cin >> filename;

    int n;
    cout << "Number of students: ";
    cin >> n;

    inputStudents(filename, n);

    cout << "\nStudent Table:\n";
    displayFile(filename);

    int cnt5, cnt4, cnt3;
    countPhysicsGrades(filename, cnt5, cnt4, cnt3);
    cout << "\nPhysics grades count: 5 -> " << cnt5
        << ", 4 -> " << cnt4
        << ", 3 -> " << cnt3 << endl;

    int highGradeCount = countHighGradesStudents(filename);
    cout << "Students with high grades in Physics & Math: " << highGradeCount << endl;

    return 0;
}

#include <iostream>
#include <iomanip>
#include <string>
using namespace std;

enum Specialization {
    COMPUTER_SCIENCE,
    INFORMATICS,
    MATH_ECON,
    PHYS_INF,
    LABOR_TRAINING
};

string SpecToString(Specialization s) {
    switch (s) {
    case COMPUTER_SCIENCE: return "Computer Science";
    case INFORMATICS: return "Informatics";
    case MATH_ECON: return "Math & Economics";
    case PHYS_INF: return "Physics & Informatics";
    case LABOR_TRAINING: return "Labor Training";
    }
    return "";
}

union ThirdGrade {
    int programming;
    int numericalMethods;
    int pedagogy;
};

struct Student {
    string surname;
    int course;
    Specialization spec;
    int physics;
    int math;
    ThirdGrade third;
};

void InputStudents(Student* arr, int n) {
    for (int i = 0; i < n; i++) {
        cout << "\nStudent #" << i + 1 << ":\n";
        cout << "Surname: ";
        cin >> arr[i].surname;
        cout << "Course: ";
        cin >> arr[i].course;
        int sp;
        cout << "Specialization (0-CS, 1-Inf, 2-ME, 3-PI, 4-LT): ";
        cin >> sp;
        arr[i].spec = (Specialization)sp;
        cout << "Physics grade: ";
        cin >> arr[i].physics;
        cout << "Math grade: ";
        cin >> arr[i].math;

        if (arr[i].spec == COMPUTER_SCIENCE) {
            cout << "Programming grade: ";
            cin >> arr[i].third.programming;
        }
        else if (arr[i].spec == INFORMATICS) {
            cout << "Numerical Methods grade: ";
            cin >> arr[i].third.numericalMethods;
        }
        else {
            cout << "Pedagogy grade: ";
            cin >> arr[i].third.pedagogy;
        }
    }
}

void PrintTable(const Student* arr, int n) {
    cout << "\n==================== Students Table ====================\n";
    cout << left
        << setw(5) << "No"
        << setw(15) << "Surname"
        << setw(6) << "Course"
        << setw(22) << "Specialization"
        << setw(8) << "Phys"
        << setw(10) << "Math"
        << setw(12) << "Prog"
        << setw(12) << "Num.Meth"
        << setw(10) << "Ped" << endl;

    cout << string(100, '-') << endl;

    for (int i = 0; i < n; i++) {
        cout << setw(5) << i + 1
            << setw(15) << arr[i].surname
            << setw(6) << arr[i].course
            << setw(22) << SpecToString(arr[i].spec)
            << setw(8) << arr[i].physics
            << setw(10) << arr[i].math;

        if (arr[i].spec == COMPUTER_SCIENCE) {
            cout << setw(12) << arr[i].third.programming
                << setw(12) << "-"
                << setw(10) << "-";
        }
        else if (arr[i].spec == INFORMATICS) {
            cout << setw(12) << "-"
                << setw(12) << arr[i].third.numericalMethods
                << setw(10) << "-";
        }
        else {
            cout << setw(12) << "-"
                << setw(12) << "-"
                << setw(10) << arr[i].third.pedagogy;
        }

        cout << endl;
    }
}

int CountLowAverage(const Student* arr, int n) {
    int count = 0;
    for (int i = 0; i < n; i++) {
        double avg;
        if (arr[i].spec == COMPUTER_SCIENCE)
            avg = (arr[i].physics + arr[i].math + arr[i].third.programming) / 3.0;
        else if (arr[i].spec == INFORMATICS)
            avg = (arr[i].physics + arr[i].math + arr[i].third.numericalMethods) / 3.0;
        else
            avg = (arr[i].physics + arr[i].math + arr[i].third.pedagogy) / 3.0;

        if (avg < 4) count++;
    }
    return count;
}

string FindLowestAvgSubject(const Student* arr, int n) {
    double sumPhys = 0, sumMath = 0;
    double sumProg = 0, sumNum = 0, sumPed = 0;
    int cntProg = 0, cntNum = 0, cntPed = 0;

    for (int i = 0; i < n; i++) {
        sumPhys += arr[i].physics;
        sumMath += arr[i].math;

        if (arr[i].spec == COMPUTER_SCIENCE) {
            sumProg += arr[i].third.programming;
            cntProg++;
        }
        else if (arr[i].spec == INFORMATICS) {
            sumNum += arr[i].third.numericalMethods;
            cntNum++;
        }
        else {
            sumPed += arr[i].third.pedagogy;
            cntPed++;
        }
    }

    double avgPhys = sumPhys / n;
    double avgMath = sumMath / n;
    double avgProg = cntProg ? sumProg / cntProg : 9999;
    double avgNum = cntNum ? sumNum / cntNum : 9999;
    double avgPed = cntPed ? sumPed / cntPed : 9999;

    double minVal = avgPhys;
    string result = "Physics";

    if (avgMath < minVal) { minVal = avgMath; result = "Mathematics"; }
    if (avgProg < minVal) { minVal = avgProg; result = "Programming"; }
    if (avgNum < minVal) { minVal = avgNum; result = "Numerical Methods"; }
    if (avgPed < minVal) { minVal = avgPed; result = "Pedagogy"; }

    return result;
}

int main() {
    int n;
    cout << "Enter number of students: ";
    cin >> n;

    Student* arr = new Student[n];

    InputStudents(arr, n);
    PrintTable(arr, n);

    cout << "\nStudents with average < 4: "
        << CountLowAverage(arr, n) << endl;

    cout << "Subject with lowest average: "
        << FindLowestAvgSubject(arr, n) << endl;

    delete[] arr;
    return 0;
}

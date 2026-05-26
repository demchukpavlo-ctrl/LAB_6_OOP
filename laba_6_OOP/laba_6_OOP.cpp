#include <iostream>
#include <string>
#include <fstream>

using namespace std;


//                   «ј¬ƒјЌЌя 1
//      ¬≥ртуальне та звичайне успадкуванн€


class A {
protected:
    int a;

public:
    A(int x = 1) : a(x) {
        cout << "Constructor A\n";
    }

    ~A() {
        cout << "Destructor A\n";
    }
};

class B : public A {
protected:
    int b;

public:
    B(int x = 1, int y = 2) : A(x), b(y) {
        cout << "Constructor B\n";
    }

    ~B() {
        cout << "Destructor B\n";
    }
};

class C : public A {
protected:
    double c;

public:
    C(int x = 1, double y = 3.3) : A(x), c(y) {
        cout << "Constructor C\n";
    }

    ~C() {
        cout << "Destructor C\n";
    }
};

class D : public B, public C {
private:
    string name;

public:
    D(int bx, int by, int cx, double cy)
        : B(bx, by), C(cx, cy), name("Object D") {
        cout << "Constructor D\n";
    }

    ~D() {
        cout << "Destructor D\n";
    }

    void show() {
        cout << "\n=== WITHOUT virtual inheritance ===\n";
        cout << "B::A::a = " << B::a << endl;
        cout << "C::A::a = " << C::a << endl;
        cout << "B::b = " << B::b << endl;
        cout << "C::c = " << C::c << endl;
    }
};

// ---------------- VIRTUAL INHERITANCE ----------------

class AV {
protected:
    int a;

public:
    AV(int x = 10) : a(x) {
        cout << "Constructor AV\n";
    }

    virtual ~AV() {
        cout << "Destructor AV\n";
    }
};

class BV : virtual public AV {
protected:
    int b;

public:
    BV(int x = 1, int y = 2) : AV(x), b(y) {
        cout << "Constructor BV\n";
    }

    ~BV() {
        cout << "Destructor BV\n";
    }
};

class CV : virtual public AV {
protected:
    double c;

public:
    CV(int x = 1, double y = 5.5) : AV(x), c(y) {
        cout << "Constructor CV\n";
    }

    ~CV() {
        cout << "Destructor CV\n";
    }
};

class DV : public BV, public CV {
private:
    string name;

public:
    DV(int av, int bv, int bvb, int cv, double cvc)
        : AV(av), BV(bv, bvb), CV(cv, cvc), name("Virtual Object") {
        cout << "Constructor DV\n";
    }

    ~DV() {
        cout << "Destructor DV\n";
    }

    void show() {
        cout << "\n=== WITH virtual inheritance ===\n";
        cout << "a = " << a << endl;
        cout << "b = " << b << endl;
        cout << "c = " << c << endl;
    }
};


//                   «ј¬ƒјЌЌя 2.4
//         јбстрактний клас та в≥ртуальн≥ функц≥њ


class Data {
public:
    virtual void display() = 0;
    virtual void save() = 0;
    virtual void process() = 0;

    virtual ~Data() {}
};

class SignalData : public Data {
private:
    int signal;

public:
    SignalData(int s) : signal(s) {}

    void display() override {
        cout << "Signal value: " << signal << endl;
    }

    void save() override {
        ofstream fout("signal.txt");
        fout << signal;
        fout.close();
        cout << "Signal saved to file.\n";
    }

    void process() override {
        signal *= 2;
        cout << "Signal processed.\n";
    }
};

class ResultData : public Data {
private:
    double result;

public:
    ResultData(double r) : result(r) {}

    void display() override {
        cout << "Result value: " << result << endl;
    }

    void save() override {
        ofstream fout("result.txt");
        fout << result;
        fout.close();
        cout << "Result saved to file.\n";
    }

    void process() override {
        result += 10;
        cout << "Result processed.\n";
    }
};

class HelperData : public Data {
private:
    string info;

public:
    HelperData(string i) : info(i) {}

    void display() override {
        cout << "Helper info: " << info << endl;
    }

    void save() override {
        ofstream fout("helper.txt");
        fout << info;
        fout.close();
        cout << "Helper info saved.\n";
    }

    void process() override {
        info += " [processed]";
        cout << "Helper info processed.\n";
    }
};


//                   «ј¬ƒјЌЌя 3.4
//       Ћюдина, прац≥вник, батько с≥мейства


class Person {
protected:
    string name;
    int age;

public:
    Person(string n = "Unknown", int a = 0) {
        name = n;
        age = a;
    }

    virtual void show() {
        cout << "Name: " << name << endl;
        cout << "Age: " << age << endl;
    }

    virtual ~Person() {}
};

class Worker : virtual public Person {
protected:
    string profession;

public:
    Worker(string n, int a, string p)
        : Person(n, a) {
        profession = p;
    }

    void show() override {
        cout << "\n=== Worker ===\n";
        Person::show();
        cout << "Profession: " << profession << endl;
    }
};

class FamilyFather : virtual public Person {
protected:
    int children;

public:
    FamilyFather(string n, int a, int c)
        : Person(n, a) {
        children = c;
    }

    void show() override {
        cout << "\n=== Family Father ===\n";
        Person::show();
        cout << "Children: " << children << endl;
    }
};

class WorkerFather : public Worker, public FamilyFather {
private:
    double salary;

public:
    WorkerFather(string n, int a, string p, int c, double s)
        : Person(n, a),
        Worker(n, a, p),
        FamilyFather(n, a, c) {
        salary = s;
    }

    void show() override {
        cout << "\n=== Worker Father ===\n";
        Person::show();
        cout << "Profession: " << profession << endl;
        cout << "Children: " << children << endl;
        cout << "Salary: " << salary << endl;
    }
};


//                        MAIN


int main() {

    int choice;

    do {

        cout << "\n========== MENU ==========\n";
        cout << "1 - Task 1\n";
        cout << "2 - Task 2.4\n";
        cout << "3 - Task 3.4\n";
        cout << "0 - Exit\n";
        cout << "Choose: ";

        cin >> choice;

        switch (choice) {


            // TASK 1


        case 1: {

            cout << "\nTASK 1\n";

            // --- ќб'Їкт D (без в≥ртуального успадкуванн€) ---
            int bx, by, cx;
            double cy;

            cout << "\n-- Input for D (non-virtual) --\n";
            cout << "Enter B::A::a (int): ";
            cin >> bx;
            cout << "Enter B::b (int): ";
            cin >> by;
            cout << "Enter C::A::a (int): ";
            cin >> cx;
            cout << "Enter C::c (double): ";
            cin >> cy;

            D obj1(bx, by, cx, cy);
            obj1.show();

            // --- ќб'Їкт DV (з в≥ртуальним успадкуванн€м) ---
            int av, bv, bvb, cv;
            double cvc;

            cout << "\n-- Input for DV (virtual) --\n";
            cout << "Enter AV::a (int, shared): ";
            cin >> av;
            cout << "Enter BV constructor x (int): ";
            cin >> bv;
            cout << "Enter BV::b (int): ";
            cin >> bvb;
            cout << "Enter CV constructor x (int): ";
            cin >> cv;
            cout << "Enter CV::c (double): ";
            cin >> cvc;

            DV obj2(av, bv, bvb, cv, cvc);
            obj2.show();

            cout << "\nSizes:\n";
            cout << "Size of A = " << sizeof(A) << endl;
            cout << "Size of B = " << sizeof(B) << endl;
            cout << "Size of C = " << sizeof(C) << endl;
            cout << "Size of D = " << sizeof(D) << endl;
            cout << "Size of AV = " << sizeof(AV) << endl;
            cout << "Size of BV = " << sizeof(BV) << endl;
            cout << "Size of CV = " << sizeof(CV) << endl;
            cout << "Size of DV = " << sizeof(DV) << endl;

            break;
        }


              // TASK 2.4


        case 2: {

            cout << "\nTASK 2.4\n";

            Data* arr[3];

            int signal;
            double result;
            string info;

            cout << "Enter signal: ";
            cin >> signal;

            cout << "Enter result: ";
            cin >> result;

            cin.ignore();

            cout << "Enter helper info: ";
            getline(cin, info);

            arr[0] = new SignalData(signal);
            arr[1] = new ResultData(result);
            arr[2] = new HelperData(info);

            for (int i = 0; i < 3; i++) {
                arr[i]->display();
                arr[i]->process();
                arr[i]->display();
                arr[i]->save();
                cout << "------------------\n";
            }

            for (int i = 0; i < 3; i++) {
                delete arr[i];
            }

            break;
        }


              // TASK 3.4


        case 3: {

            cout << "\nTASK 3.4\n";

            string name, profession;
            int age, children;
            double salary;

            cin.ignore();

            cout << "Enter name: ";
            getline(cin, name);

            cout << "Enter age: ";
            cin >> age;

            cin.ignore();

            cout << "Enter profession: ";
            getline(cin, profession);

            cout << "Enter number of children: ";
            cin >> children;

            cout << "Enter salary: ";
            cin >> salary;

            WorkerFather person(name, age, profession, children, salary);
            person.show();

            break;
        }


              // EXIT


        case 0:
            cout << "Exit...\n";
            break;

        default:
            cout << "Wrong choice!\n"; 
        }

    } while (choice != 0);

    return 0;
}
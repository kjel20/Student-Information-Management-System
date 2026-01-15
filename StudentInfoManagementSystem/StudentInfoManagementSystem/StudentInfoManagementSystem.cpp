#include <iostream>
#include <string>
#include <vector>
using namespace std;

// ABSTRACTION: Abstract base class defining student interface
class Student {
private:
    // ENCAPSULATION: Private data members
    string name;
    int id;
    double gpa;

public:
    Student(string n, int i, double g) : name(n), id(i), gpa(g) {}
    virtual ~Student() {}

    // ENCAPSULATION: Public getters/setters
    string getName() const { return name; }
    int getID() const { return id; }
    double getGPA() const { return gpa; }
    void setGPA(double g) { if (g >= 0 && g <= 4) gpa = g; }

    // POLYMORPHISM: Pure virtual function
    virtual void display() const = 0;
    virtual double calculateTuition() const = 0;
};

// INHERITANCE: UndergraduateStudent derives from Student
class UndergraduateStudent : public Student {
private:
    string major;
    bool hasScholarship;

public:
    UndergraduateStudent(string n, int i, double g, string m, bool s)
        : Student(n, i, g), major(m), hasScholarship(s) {
    }

    // POLYMORPHISM: Override virtual functions
    void display() const override {
        cout << "\n[UNDERGRADUATE]" << endl;
        cout << "Name: " << getName() << " | ID: " << getID() << endl;
        cout << "Major: " << major << " | GPA: " << getGPA() << endl;
        cout << "Scholarship: " << (hasScholarship ? "Yes" : "No") << endl;
        cout << "Tuition: $" << calculateTuition() << endl;
    }

    double calculateTuition() const override {
        return hasScholarship ? 7500.0 : 15000.0;
    }
};

// INHERITANCE: GraduateStudent derives from Student
class GraduateStudent : public Student {
private:
    string researchArea;
    int publications;

public:
    GraduateStudent(string n, int i, double g, string r, int p)
        : Student(n, i, g), researchArea(r), publications(p) {
    }

    // POLYMORPHISM: Override virtual functions
    void display() const override {
        cout << "\n[GRADUATE]" << endl;
        cout << "Name: " << getName() << " | ID: " << getID() << endl;
        cout << "Research: " << researchArea << " | GPA: " << getGPA() << endl;
        cout << "Publications: " << publications << endl;
        cout << "Tuition: $" << calculateTuition() << endl;
    }

    double calculateTuition() const override {
        return publications >= 2 ? 5000.0 : 20000.0;
    }
};

// POLYMORPHISM: Function accepts base class pointer
void printSummary(const Student* s) {
    cout << s->getName() << " - GPA: " << s->getGPA()
        << " - Tuition: $" << s->calculateTuition() << endl;
}

int main() {
    cout << "=== STUDENT MANAGEMENT SYSTEM ===" << endl;

    // OBJECTS: Create instances of classes
    UndergraduateStudent undergrad("Alice Johnson", 1001, 3.8, "Computer Science", true);
    GraduateStudent grad("Bob Smith", 2001, 3.9, "AI Research", 5);

    // POLYMORPHISM: Store different types in base class pointer vector
    vector<Student*> students = { &undergrad, &grad };

    cout << "\n--- All Students ---" << endl;
    for (auto s : students) {
        s->display(); // Calls correct derived class method
    }

    cout << "\n--- Polymorphic Summary ---" << endl;
    for (auto s : students) {
        printSummary(s);
    }

    // ENCAPSULATION: Modify through public methods
    cout << "\n--- Update Alice's GPA ---" << endl;
    undergrad.setGPA(4.0);
    undergrad.display();

    cout << "\n✓ All 6 OOP principles demonstrated!" << endl;
    return 0;
}
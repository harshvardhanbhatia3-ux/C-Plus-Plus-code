#include <iostream>
#include <vector>
#include <fstream>
#include<string>


using namespace std;
class Student
{
public:
    int roll;
    string name;
    int age;
    float marks;

    void input()
    {
        cout << "Enter roll : ";
        cin >> roll;
        cin.ignore();
        cout << "Enter Name : ";
        getline(cin, name);
        cout << "Enter Age : ";
        cin >> age;
        cout << "Enter marks : ";
        cin >> marks;
    }

    void display()
    {
        cout << "Roll: " << roll << " | Name: " << name
             << " | Age: " << age << " | Marks: " << marks << endl;
    }
};

vector<Student>  students;

void saveData()
{
    ofstream file("students.txt");

    for (int i =0;i<students.size();i++)
    {
        Student s = students[i];
        file << students[i].roll << endl;
        file << students[i].name << endl;
        file << students[i].age << endl;
        file << students[i].marks << endl;
    }

    file.close();
}
void loaddata()
{
    ifstream file("students.txt");
    if (!file)return;
    Student s;
    while (file >> s.roll) {
        file.ignore();
        getline(file, s.name);
        file >> s.age;
        file >> s.marks;
        students.push_back(s);
        file.ignore();

    }
    file.close();
}
void addstudent()
{

    Student s;
    s.input();
    students.push_back(s);
    saveData();
    cout << "Student Added Successfully!\n";
}
void displayAll()
{
    Student s;

    if (students.empty())
    {
        cout << "No students found!\n";
        return;
    }

    cout << "\n---- All Students ----\n";
    for (int i=0;i<students.size();i++){
        students[i].display();
    }
}
void searchStudent()
{
    Student s;
    int roll;
    cout << "Enter Roll No to search: ";
    cin >> roll;
   

    for (int i=0;i<students.size();i++)
    {
        if (students[i].roll == roll)
        {
            students[i].display();
            return;
        }
    }
    cout << "Student Not Found!\n";
}
void deleteStudent()
{
    int roll;
    cout << "Enter Roll No to delete: ";
    cin >> roll;

    for (int i = 0; i < students.size(); i++)
    {
        if (students[i].roll == roll)
        {
            students.erase(students.begin() + i);
            saveData();
            cout << "Student Deleted Successfully!\n";
            return;
        }
    }
    cout << "Student Not Found!\n";
}

int main()
{
    loaddata();

    int choice;
    while (true)
    {
        cout << "\n------ Student Management System ------\n";
        cout << "1. Add Student\n";
        cout << "2. Display All Students\n";
        cout << "3. Search Student\n";
        cout << "4. Delete Student\n";
        cout << "5. Exit\n";
        cout << "Enter choice: ";
        cin >> choice;

        if (choice == 1)
        {
            addstudent();
            break;
        }
        else if (choice == 2)
        {
            
            displayAll();
            break;
        }
        else if (choice == 3)
        {
            
            searchStudent();
            break;
        }
        else if (choice == 4)
        {
            deleteStudent();
            break;
        }
        else if (choice == 5)
        {
            cout << "Exiting..";
            return 0;
        }
        else
        {
            cout << "Invalid Choice!\n";
        }
    }
}
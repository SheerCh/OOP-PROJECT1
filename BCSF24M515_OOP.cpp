#include <iostream>
#include <fstream>
using namespace std;

// ---------- GLOBAL DYNAMIC ARRAYS ----------
char** studentName = nullptr;
int* studentID = nullptr;
int* marks = nullptr;
int totalStudents = 0;

// ---------- HELPER FUNCTIONS ----------
int getInt(char msg[]) {
    int x;
    cout << msg;
    cin >> x;
    cin.ignore();
    return x;
}

void getString(char msg[], char arr[], int size) {
    cout << msg;
    cin.getline(arr, size);
}

void pause() {
    cout << "\nPress Enter...";
    cin.get();
}

// ---------- STRING UTILS ----------
bool compareStrings(char a[], char b[]) {
    int i = 0;
    while(a[i]!='\0' && b[i]!='\0'){
        if(a[i]!=b[i]) return false;
        i++;
    }
    return a[i]==b[i];
}

void copyString(char dest[], char src[]) {
    int i = 0;
    while(src[i]!='\0'){
        dest[i] = src[i];
        i++;
    }
    dest[i]='\0';
}

// ---------- 1. Allocate memory ----------
void allocateMemory(int n) {
    studentName = new char*[n];
    for(int i=0;i<n;i++)
        studentName[i] = new char[50];
    studentID = new int[n];
    marks = new int[n];
}

// ---------- 2. Add student ----------
void addStudent() {
    int n = totalStudents + 1;

    char** tempNames = new char*[n];
    int* tempID = new int[n];
    int* tempMarks = new int[n];

    for(int i=0;i<totalStudents;i++){
        tempNames[i] = studentName[i];
        tempID[i] = studentID[i];
        tempMarks[i] = marks[i];
    }

    tempNames[n-1] = new char[50];
    getString("Enter student name: ", tempNames[n-1],50);
    tempID[n-1] = getInt("Enter student ID: ");
    tempMarks[n-1] = getInt("Enter marks: ");

    delete[] studentName;
    delete[] studentID;
    delete[] marks;

    studentName = tempNames;
    studentID = tempID;
    marks = tempMarks;
    totalStudents = n;

    cout << "Student added successfully!\n";
    pause();
}

// ---------- 3. Display all students ----------
void displayStudents() {
    if(totalStudents==0){ cout<<"No students yet.\n"; pause(); return; }
    cout << "\nID\tName\t\tMarks\n";
    cout << "---------------------------\n";
    for(int i=0;i<totalStudents;i++)
        cout << studentID[i] << "\t" << studentName[i] << "\t" << marks[i] << "\n";
    pause();
}

// ---------- 4. Search student by name ----------
void searchStudent() {
    if(totalStudents==0){ cout<<"No students yet.\n"; pause(); return; }
    char name[50];
    getString("Enter name to search: ", name,50);
    for(int i=0;i<totalStudents;i++){
        if(compareStrings(studentName[i],name)){
            cout << "Found: ID=" << studentID[i] << ", Marks=" << marks[i] << "\n";
            pause();
            return;
        }
    }
    cout << "Student not found.\n";
    pause();
}

// ---------- 5. Delete student by ID ----------
void deleteStudent() {
    if(totalStudents==0){ cout<<"No students yet.\n"; pause(); return; }
    int id = getInt("Enter student ID to delete: ");
    for(int i=0;i<totalStudents;i++){
        if(studentID[i]==id){
            delete[] studentName[i];
            for(int j=i;j<totalStudents-1;j++){
                studentName[j]=studentName[j+1];
                studentID[j]=studentID[j+1];
                marks[j]=marks[j+1];
            }
            totalStudents--;
            cout << "Student deleted successfully.\n";
            pause();
            return;
        }
    }
    cout << "Student not found.\n";
    pause();
}

// ---------- 6. Save all data to binary ----------
void saveBinary() {
    ofstream out("students.dat", ios::binary);
    out.write((char*)&totalStudents,sizeof(totalStudents));
    for(int i=0;i<totalStudents;i++){
        out.write((char*)&studentID[i],sizeof(int));
        out.write((char*)&marks[i],sizeof(int));
        out.write(studentName[i],50);
    }
    out.close();
    cout << "Data saved to binary file.\n";
    pause();
}

// ---------- 7. Load data from binary ----------
void loadBinary() {
    ifstream in("students.dat", ios::binary);
    if(!in){ cout<<"Binary file not found!\n"; pause(); return; }
    in.read((char*)&totalStudents,sizeof(totalStudents));
    allocateMemory(totalStudents);
    for(int i=0;i<totalStudents;i++){
        in.read((char*)&studentID[i],sizeof(int));
        in.read((char*)&marks[i],sizeof(int));
        in.read(studentName[i],50);
    }
    in.close();
    cout << "Data loaded from binary file.\n";
    pause();
}

// ---------- 8. Save all data to text file ----------
void saveText() {
    ofstream out("students.txt");
    out << "ID\tName\tMarks\n";
    out << "----------------------\n";
    for(int i=0;i<totalStudents;i++)
        out << studentID[i] << "\t" << studentName[i] << "\t" << marks[i] << "\n";
    out.close();
    cout << "Data saved to text file.\n";
    pause();
}

// ---------- MAIN ----------
int main() {
    loadBinary(); // Load data on start
    while(true){
        cout << "\n===== STUDENT MENU =====\n";
        cout << "1. Add Student\n2. Display Students\n3. Search Student\n4. Delete Student\n";
        cout << "5. Save Binary\n6. Load Binary\n7. Save Text\n8. Exit\n";
        int ch = getInt("Enter choice: ");
        if(ch==1) addStudent();
        else if(ch==2) displayStudents();
        else if(ch==3) searchStudent();
        else if(ch==4) deleteStudent();
        else if(ch==5) saveBinary();
        else if(ch==6) loadBinary();
        else if(ch==7) saveText();
        else if(ch==8){ saveBinary(); cout<<"Exiting...\n"; break; }
        else { cout<<"Invalid choice!\n"; pause(); }
    }
    return 0;
}

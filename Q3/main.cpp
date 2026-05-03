
//AREEJ FAHIM 
// 23I-0504
//ASSIGNMENT 4

#include "Hospital.h"

void displayMenu() {
    cout << "--------Hospital Management System--------"<<endl;
    cout << "1. Add New Member"<<endl;
    cout << "2. Remove Member by ID"<<endl;
    cout << "3. Display All Members" << endl;
    cout << "4. Search Member by Name" << endl;;
    cout << "5. Search Member by Gender"<<endl;
    cout << "6. Sort Members by Name"<<endl;
    cout << "7. Sort Members by Age"<<endl;
    cout << "8. Recommend Doctors by Specialization"<<endl;
    cout << "9. Exit"<<endl;
}

void addMember(Hospital& hospital) {
    int choice;
     cout << "Select Member Type:"<<endl;
     cout << "1. Doctor"<<endl;
     cout << "2. Nurse"<<endl;
     cout << "3. Patient"<<endl;
     cout << "Enter choice: ";
     cin >> choice;

     string id, name, gender;
     int age;
     cout << "Enter Member ID: ";
     cin >> id;
     cout << "Enter Name: ";
     cin >> name;
     cout << "Enter Age: ";
     cin >> age;
     if (age > 0 && age < 100) {

     }
     else {
         cout << "Invalid age! Input again" << endl;
         cin >> age;
     }

     cout << "Enter Gender (male/female): ";
     cin >> gender;
     while (gender != "male" && gender != "female") {
         cout << "Invalid gender! Input again : ";
         cin >> gender;
     }

    switch (choice) {
    case 1: {
         string specialization, availability;
         cout << "Enter Specialization: ";
         cin >> specialization;
         cout << "Enter Availability: (available/notavailable)"<<endl;
         cin >> availability;
         while (availability != "available" && availability != "notavailable") {
             cout << "Invalid availability! Input again : ";
             cin >> availability;
         }

        hospital.addMember(new Doctor(id, name, age, gender, specialization, availability));
        break;
    }
    case 2: {
        int experienceYears;
         string shift;
         cout << "Enter Experience Years: ";
         cin >> experienceYears;
         if (experienceYears > 0 && experienceYears < 100) {

         }
         else{
             cout << "Invalid Input! Input again" << endl;
             cin >> experienceYears;
         }
         cout << "Enter Shift:(Day/Night):" << endl;
         cin >> shift;
         while (shift != "Day" && shift != "Night") {
             cout << "Invalid shift! Input again : ";
             cin >> shift;
         }
        hospital.addMember(new Nurse(id, name, age, gender, experienceYears, shift));
        break;
    }
    case 3: {
         string disease, admissionDate;
         cout << "Enter Disease: ";
         cin >> disease;
         cout << "Enter Admission Date: ";
         cin >> admissionDate;
        hospital.addMember(new Patient(id, name, age, gender, disease, admissionDate));
        break;
    }
    default:
         cout << "Invalid choice!\n";
    }
}

int main() {
    Hospital hospital;
    int choice;
    do {
        displayMenu();
         cout << "Enter your choice: ";
         cin >> choice;
         cout << endl;

        switch (choice) {
        case 1:
            addMember(hospital);
            break;
        case 2: {
             string id;
             cout << "Enter Member ID to remove: ";
             cin >> id;
            hospital.removeMember(id);
            break;
        }
        case 3:
            hospital.displayAllMembers();
            break;
        case 4: {
             string name;
             cout << "Enter Name to search: ";
             cin >> name;
            HospitalMember* member = hospital.searchMemberByName(name);
            if (member) {
                member->displayDetails();
            }
            else {
                 cout << "Member not found!"<< endl;
            }
            break;
        }
        case 5: {
             string gender;
             cout << "Enter Gender to search: ";
             cin >> gender;
            HospitalMember* member = hospital.searchMemberByGender(gender);
            if (member) {
                member->displayDetails();
            }
            else {
                 cout << "Member not found!"<<endl;
            }
            break;
        }
        case 6:
            hospital.sortMembersByName();
            cout << "Sorted!!! press 3 for display" << endl;
            break;
        case 7:
            hospital.sortMembersByAge();
            cout << "Sorted!!! press 3 for display" << endl;
            break;
        case 8: {
             string specialization;
             cout << "Enter Specialization to recommend doctors: ";
             cin >> specialization;
            hospital.recommendDoctors(specialization);
            break;
        }
        case 9:
             cout << "Exiting Hospital Management System..."<<endl;
            break;
        default:
             cout << "Invalid choice! Try again.\n";
        }
    } while (choice != 9);

    return 0;
}


//AREEJ FAHIM 
// 23I-0504
//ASSIGNMENT 4

#include "Patient.h"

Patient::Patient(const string& id, const string& nm, int ag, const string& gen, const string& dis, const string& adDate) : HospitalMember(id, nm, ag, gen), disease(dis), admissionDate(adDate) {}

void Patient::displayDetails() const {
    HospitalMember::displayDetails();
    cout << "Disease: " << disease << endl;
    cout<< "Admission Date: " << admissionDate << endl;
}

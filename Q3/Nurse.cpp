
//AREEJ FAHIM 
// 23I-0504
//ASSIGNMENT 4

#include "Nurse.h"

Nurse::Nurse(const string& id, const string& nm, int ag, const string& gen, int exp, const string& sh): HospitalMember(id, nm, ag, gen), experienceYears(exp), shift(sh) {}

void Nurse::displayDetails() const {
    HospitalMember::displayDetails();
    cout << "Experience Years: " << experienceYears << endl;
    cout<< "Shift: " << shift << endl;
}

int Nurse::getExperienceYears() const {
    return experienceYears; 
}

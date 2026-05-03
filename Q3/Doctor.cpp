
//AREEJ FAHIM 
// 23I-0504
//ASSIGNMENT 4

#include "Doctor.h"

Doctor::Doctor(const  string& id, const  string& nm, int ag, const  string& gen, const  string& spec, const  string& avail): HospitalMember(id, nm, ag, gen), specialization(spec), availability(avail) {}

void Doctor::displayDetails() const {
    HospitalMember::displayDetails();
    cout << "Specialization: " << specialization << endl;
    cout<< "Availability: " << availability << endl;
}

 string Doctor::getSpecialization() const {
     return specialization; 
 }

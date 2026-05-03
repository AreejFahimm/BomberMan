
//AREEJ FAHIM 
// 23I-0504
//ASSIGNMENT 4

#include "HospitalMember.h"

HospitalMember::HospitalMember(const string& id, const string& nm, int ag, const string& gen) : memberID(id), name(nm), age(ag), gender(gen) {}

void HospitalMember::displayDetails() const {
    cout << "ID: " << memberID << endl;
    cout << "Name: " << name << endl;
    cout << "Age: " << age << endl;
    cout<<"Gender: " << gender << endl;
}

string HospitalMember::getMemberID() const {
    return memberID;
}
string HospitalMember::getName() const {
    return name;
}
int HospitalMember::getAge() const { 
    return age; 
}
string HospitalMember::getGender() const { 
    return gender; 
}
HospitalMember::~HospitalMember() {}

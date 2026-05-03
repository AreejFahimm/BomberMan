
//AREEJ FAHIM 
// 23I-0504
//ASSIGNMENT 4

#pragma once
#include "HospitalMember.h"
#include "Doctor.h"
#include "Nurse.h"
#include "Patient.h"
#include <iostream>

using namespace std;

class Hospital {
    HospitalMember** members;
    int memberCount;
    int capacity;

public:
    Hospital();
    ~Hospital();

    void addMember(HospitalMember* member);
    void removeMember(const  string& memberID);
    void displayAllMembers() const;
    HospitalMember* findMemberById(const  string& memberID) const;
    void sortMembersByName();
    void sortMembersByAge();
    void recommendDoctors(const  string& specialization) const;
    HospitalMember* searchMemberByName(const  string& name) const;
    HospitalMember* searchMemberByGender(const  string& gender) const;
};
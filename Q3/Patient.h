
//AREEJ FAHIM 
// 23I-0504
//ASSIGNMENT 4

#pragma once
#include<iostream>
#include "HospitalMember.h"
using namespace std;

class Patient : public HospitalMember {
     string disease;
     string admissionDate;

public:
    Patient(const  string& id, const  string& nm, int ag, const  string& gen, const  string& dis, const  string& adDate);
    void displayDetails() const override;
};
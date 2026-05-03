
//AREEJ FAHIM 
// 23I-0504
//ASSIGNMENT 4
#pragma once
#include "HospitalMember.h"
#include<iostream>
using namespace std;

class Nurse : public HospitalMember {
    int experienceYears;
    string shift;

public:
    Nurse(const  string& id, const  string& nm, int ag, const  string& gen, int exp, const  string& sh);
    void displayDetails() const override;
    int getExperienceYears() const;
};

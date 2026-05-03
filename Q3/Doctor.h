
//AREEJ FAHIM 
// 23I-0504
//ASSIGNMENT 4

#pragma once
#include "HospitalMember.h"
#include<iostream>
using namespace std;

class Doctor : public HospitalMember {
    string specialization;
    string availability;

public:
    Doctor(const  string& id, const  string& nm, int ag, const  string& gen, const  string& spec, const  string& avail);
    void displayDetails() const override;
    string getSpecialization() const;
};
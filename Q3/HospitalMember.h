
//AREEJ FAHIM 
// 23I-0504
//ASSIGNMENT 4

#pragma once
#include <iostream>
#include <cstring>
using namespace std;

class HospitalMember {
protected:
     string memberID;
     string name;
     int age;
     string gender;

public:
     HospitalMember(const string& id, const string& nm, int ag, const string& gen);
     virtual void displayDetails() const;
     string getMemberID() const;
     string getName() const;
     int getAge() const;
     string getGender() const;
     virtual ~HospitalMember();
};

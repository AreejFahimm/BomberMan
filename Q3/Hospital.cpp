
//AREEJ FAHIM 
// 23I-0504
//ASSIGNMENT 4

#include "Hospital.h"

Hospital::Hospital() : members(new HospitalMember* [100]), memberCount(0), capacity(100) {}

Hospital::~Hospital() {
    for (int i = 0; i < memberCount; ++i) {
        delete members[i];
    }
    delete[] members;
}

void Hospital::addMember(HospitalMember* member) {
    members[memberCount] = member;
    memberCount++;
}

void Hospital::removeMember(const  string& memberID) {
    int index = -1;
    for (int i = 0; i < memberCount; i++) {
        if (members[i]->getMemberID() == memberID) {
            index = i;
            break;
        }
    }
    if (index != -1) {
        delete members[index];
        for (int i = index; i < memberCount - 1; i++) {
            members[i] = members[i + 1];
        }
        --memberCount;
        cout << "Member removed!" << endl;
    }
    else {
        cout << "No such member found!" << endl;
    }
}

void Hospital::displayAllMembers() const {
    for (int i = 0; i < memberCount; i++) {
        members[i]->displayDetails();
         cout <<  endl;
    }
}

HospitalMember* Hospital::findMemberById(const  string& memberID) const {
    for (int i = 0; i < memberCount; ++i) {
        if (members[i]->getMemberID() == memberID) {
            return members[i];
        }
    }
    return nullptr;
}

void Hospital::sortMembersByName() {
    for (int i = 0; i < memberCount - 1; ++i) {
        for (int j = 0; j < memberCount - i - 1; ++j) {
            if (members[j]->getName() > members[j + 1]->getName()) {
                HospitalMember* temp = members[j];
                members[j] = members[j + 1];
                members[j + 1] = temp;
            
            }
        }
    }
}

void Hospital::sortMembersByAge() {
    for (int i = 0; i < memberCount - 1; ++i) {
        for (int j = 0; j < memberCount - i - 1; ++j) {
            if (members[j]->getAge() > members[j + 1]->getAge()) {
                HospitalMember* temp = members[j];
                members[j] = members[j + 1];
                members[j + 1] = temp;
            }
        }
    }
}

void Hospital::recommendDoctors(const string& specialization) const {
    bool found = false;

    for (int i = 0; i < memberCount; ++i) {
        Doctor* doc = dynamic_cast<Doctor*>(members[i]);
        if (doc && doc->getSpecialization() == specialization) {
            doc->displayDetails();
            cout << endl;
            found = true; 
        }
    }
    if (!found) {
        cout << "No such doctors found! " << endl;
    }
}

HospitalMember* Hospital::searchMemberByName(const  string& name) const {
    for (int i = 0; i < memberCount; ++i) {
        if (members[i]->getName() == name) {
            return members[i];
        }
    }
    return nullptr;
}

HospitalMember* Hospital::searchMemberByGender(const  string& gender) const {
    for (int i = 0; i < memberCount; ++i) {
        if (members[i]->getGender() == gender) {
            return members[i];
        }
    }
    return nullptr;
}

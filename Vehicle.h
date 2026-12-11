#include <vector>
#ifndef VEHICLE_H
#define VEHICLE_H

using namespace std;

class Vehicle {

    private:
    vector<float> position[3]; // x, y, z coordinates
    vector <float> velocity[3]; // x, y, z velocity components
    vector <float> acceleration[3]; // x, y, z acceleration components

    public:
    Vehicle();
    void update();
    void applyForce(float force[3]);
    void display(); 

};


#endif VEHICLE_H
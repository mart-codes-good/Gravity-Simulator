#ifndef PHYSICS_H
#define PHYSICS_H

#include <math.h>

typedef struct physics
{
    /* Trying to create an object that has these attributes */
    double x, y, z;    // position x, y
    double vx, vy, vz; // Velocity x, y
    double ax, ay, az; // acceleration x, y
    double mass; //in kg

} 

Body; // Creating a variable type for the bodies of mass

// Constants for equations 
#define G 6.67430e-11
#define DT 0.01 // delta time to update positions 
#define EPS 1e-6 // small epsilon value to avoid devision by 0

void compute_forces(Body bodies[], int n);
void update_positions(Body bodies[], int n);
void print_positions(Body bodies[], int n);

#endif
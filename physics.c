#include "physics.h"
#include <stdio.h>

// Compute acceleration for each body due to all others
void compute_forces(Body bodies[], int n){

    for (int i = 0; i < n; i ++){
        bodies[i].ax = 0;
        bodies[i].ay = 0;
        bodies[i].az = 0;

        for(int j = 0; j < n; j++){
            if (i == j) continue;
            // diffrence in x and y positions
            double dx = bodies[j].x - bodies[i].x;
            double dy = bodies[j].y - bodies[i].y;
            double dz = bodies[j].z - bodies[i].z;

            double r2 = dx*dx + dy*dy + dz*dz + EPS; // add eps to avoid multiplication by 0
            double r = sqrt(r2);

            // magnitude of gravatational force
            double a = G * bodies[j].mass / r2;

            // acceleration on i 
            bodies[i].ax += a * (dx / r);
            bodies[i].ay += a * (dy / r);
            bodies[i].az += a * (dz / r);
        }
    }
}

// Move the bodies around the grid
void update_positions(Body bodies[], int n){
    for(int i = 0; i < n; i ++){
        bodies[i].vx += bodies[i].ax * DT; 
        bodies[i].vy += bodies[i].ay * DT;
        bodies[i].vz += bodies[i].az * DT;
         
        bodies[i].x += bodies[i].vx * DT;  
        bodies[i].y += bodies[i].vy * DT; 
        bodies[i].z += bodies[i].vz * DT; 
    }
}

// Print the positions in console
void print_positions(Body bodies[], int n){
  
}

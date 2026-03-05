#include <GL/glew.h> // handles window, input, OpenGL context
#include <GLFW/glfw3.h> // for modern OpenGL functions
#include <GL/glu.h>
#include <math.h> // for camera
#include <stdio.h> // for printing errors
#include "physics.h"

// Positioning for camera
float camAngleX = 0.0f; // left-right rotation
float camAngleY = 30.0f; // up-down tilt
float camDistance = 8.0f; // distance from center


// Creates a square grid on XZ planes
void drawGrid(float size, int divisions){
    float half = size / 2.0f;
    float step = size / divisions;

    glColor3f(0.3f, 0.3f, 0.3f); // gray lines
    glBegin(GL_LINES);

    for(int i = 0; i <= divisions; i ++){
        float pos = -half + i * step;

        // Lines parallel to z (x changes)5
        glVertex3f(pos, 0.0f, -half);
        glVertex3f(pos, 0.0f, half);

        // Lines parallel to X axis (z changes)
        glVertex3f(-half, 0.0f, pos);
        glVertex3f(half, 0.0f, pos);
    }
    glEnd();
}

void drawSphere(float x, float y, float z, float radius){
    glPushMatrix();
    glTranslatef(x, y, z); // move to sphere position

    GLUquadric* quad = gluNewQuadric(); // create a quadric object
    gluSphere(quad, radius, 16, 16); // draw sphere
    gluDeleteQuadric(quad); // clean memory

    glPopMatrix();
}

void processInput(GLFWwindow* window) {
    // rotate horizontally
    if (glfwGetKey(window, GLFW_KEY_LEFT) == GLFW_PRESS)
        camAngleX -= 1.5f;
    if (glfwGetKey(window, GLFW_KEY_RIGHT) == GLFW_PRESS)
        camAngleX += 1.5f;

    // tilt vertically (limit to avoid flipping)
    if (glfwGetKey(window, GLFW_KEY_UP) == GLFW_PRESS && camAngleY < 89.0f)
        camAngleY += 1.5f;
    if (glfwGetKey(window, GLFW_KEY_DOWN) == GLFW_PRESS && camAngleY > -10.0f)
        camAngleY -= 1.5f;
}

int main(void) {

    // Initializes GLFW, checks if it fails
    if (!glfwInit()) {
        printf("Failed to init GLFW\n");
        return -1;
    }

    // Creates a windown
    GLFWwindow* window = glfwCreateWindow(640, 480, "Gravity Simulator", NULL, NULL);
    
    // Checks if window creation failed
    if (!window) {
        glfwTerminate();
        return -1;
    }

    glfwMakeContextCurrent(window); // Sets window to curr OGL context so the commands affect it
    glewInit(); // initializes GLEW  for the modern functions


    // Enable depth, closer lines hide farther ones
    glEnable(GL_DEPTH_TEST);
    glClearColor(0.05f, 0.05f, 0.01f, 1.0f); // set background to dark blue

    // create bodies of mass, defualt value are scaled values of the earth and moon
    Body bodies[2];
    
    bodies[0].mass = 5.0e10; // need to implement based of grid, do later
    bodies[0].x = 0.0; bodies[0].y = 0.0; bodies[0].z = 0.0;
    bodies[0].vx = bodies[0].vy = bodies[0].vz = 0.0;

    bodies[1].mass = 1.0e5;
    bodies[1].x = 3.0; bodies[1].y = 1.0; bodies[1].z = 0.0;
    bodies[1].vx = 0.0; bodies[1].vy = 0.0; bodies[1].vz = 1.0;

    int num_bodies = sizeof(bodies) / sizeof(bodies[0]); // sizeof gets bytes so / by sizeof index 1 to get num of bodies

    // Main render loop
    while (!glfwWindowShouldClose(window)) {
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
        
        // Set up camera and perspective
        glMatrixMode(GL_PROJECTION);
        glLoadIdentity();
        gluPerspective(60.0, 800.0 / 600.0, 0.1, 100);
        
        glMatrixMode(GL_MODELVIEW);
        glLoadIdentity();
        
        // calculate camera position from spherical coordinates
        float radX = camAngleX * 3.14159f / 180.0f;
        float radY = camAngleY * 3.14159f / 180.0f;
        float camX = camDistance * cosf(radY) * sinf(radX);
        float camY = camDistance * sinf(radY);
        float camZ = camDistance * cosf(radY) * cosf(radX);

        gluLookAt(camX, camY, camZ, 0.0, 0.0, 0.0, 0.0, 1.0, 0.0);


        // create grid and draw
        drawGrid(10.0f, 20);

        // draw bodies of mass

        glColor3f(0.8, 0.2, 0.2); // set color 

        compute_forces(bodies, num_bodies);
        update_positions(bodies, num_bodies);

        // should consider updating phyics.c later so radius is included so a for loop can render all
        drawSphere(
            bodies[0].x,
            bodies[0].y,
            bodies[0].z,
            1
            );

        glColor3f(0.2, 0.4, 0.6); // set color 
        drawSphere(
            bodies[1].x,
            bodies[1].y,
            bodies[1].z,
            0.5
            );

        processInput(window);
        
        glfwSwapBuffers(window);
        glfwPollEvents(); // handles input
    }

    // cleans up memoery and closes everything properly
    glfwDestroyWindow(window);
    glfwTerminate();
    return 0;
}

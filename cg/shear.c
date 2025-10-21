#include <GL/glut.h>

// Original rectangle coordinates
float x_1 = 150, ya_1 = 150;  // Bottom-left
float x_2 = 350, ya_2 = 150;  // Bottom-right
float x_3 = 350, ya_3 = 350;  // Top-right
float x_4 = 150, ya_4 = 350;  // Top-left

// Hardcoded shear values
float shx = 0.5;  // Shear factor for x-direction
float shy = 0.3;  // Shear factor for y-direction

void display() {
    glClear(GL_COLOR_BUFFER_BIT);
    
    // RED rectangle (original)
    glColor3f(1.0, 0.0, 0.0);
    glBegin(GL_QUADS);
        glVertex2f(x_1, ya_1);
        glVertex2f(x_2, ya_2);
        glVertex2f(x_3, ya_3);
        glVertex2f(x_4, ya_4);
    glEnd();
    
    // BLUE rectangle (sheared)
    // Shear formula: x' = x + shx*y, y' = y + shy*x
    glColor3f(0.0, 0.0, 1.0);
    glBegin(GL_QUADS);
        glVertex2f(x_1 + shx*ya_1, ya_1 + shy*x_1);
        glVertex2f(x_2 + shx*ya_2, ya_2 + shy*x_2);
        glVertex2f(x_3 + shx*ya_3, ya_3 + shy*x_3);
        glVertex2f(x_4 + shx*ya_4, ya_4 + shy*x_4);
    glEnd();
    
    glFlush();
}

void init() {
    glClearColor(1.0, 1.0, 1.0, 1.0);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluOrtho2D(0, 600, 0, 600);
}

int main(int argc, char** argv) {
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_SINGLE | GLUT_RGB);
    glutInitWindowSize(600, 600);
    glutCreateWindow("2D Shear Transformation");
    init();
    glutDisplayFunc(display);
    glutMainLoop();
    return 0;
}

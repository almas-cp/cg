#include <GL/glut.h>
#include <math.h>

void display() {
    glClear(GL_COLOR_BUFFER_BIT);
    
    // RED triangle (original)
    glColor3f(1.0, 0.0, 0.0);
    glBegin(GL_TRIANGLES);
        glVertex2f(250, 350);
        glVertex2f(150, 200);
        glVertex2f(350, 200);
    glEnd();
    
    // BLUE triangle (rotated 45 degrees around center 250, 250)
    float angle = 45 * 3.14159 / 180;  // Convert to radians
    
    glColor3f(0.0, 0.0, 1.0);
    glBegin(GL_TRIANGLES);
        // Rotate each point: x' = x*cos - y*sin, y' = x*sin + y*cos
        // Point 1: (0, 100) relative to center
        glVertex2f(250 + 0*cos(angle) - 100*sin(angle), 
                   250 + 0*sin(angle) + 100*cos(angle));
        
        // Point 2: (-100, -50) relative to center
        glVertex2f(250 + (-100)*cos(angle) - (-50)*sin(angle), 
                   250 + (-100)*sin(angle) + (-50)*cos(angle));
        
        // Point 3: (100, -50) relative to center
        glVertex2f(250 + 100*cos(angle) - (-50)*sin(angle), 
                   250 + 100*sin(angle) + (-50)*cos(angle));
    glEnd();
    
    glFlush();
}

void init() {
    glClearColor(1.0, 1.0, 1.0, 1.0);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluOrtho2D(0, 500, 0, 500);
}

int main(int argc, char** argv) {
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_SINGLE | GLUT_RGB);
    glutInitWindowSize(500, 500);
    glutCreateWindow("Triangle Rotation");
    init();
    glutDisplayFunc(display);
    glutMainLoop();
    return 0;
}

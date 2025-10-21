#include <GL/glut.h>

// Original triangle coordinates
float x_1 = 280, y_1 = 330;
float x_2 = 130, y_2 = 220;
float x_3 = 340, y_3 = 210;

void display() {
    glClear(GL_COLOR_BUFFER_BIT);
    
    // RED triangle (original)
    glColor3f(1.0, 0.0, 0.0);
    glBegin(GL_TRIANGLES);
        glVertex2f(x_1, y_1);
        glVertex2f(x_2, y_2);
        glVertex2f(x_3, y_3);
    glEnd();
    
    // BLUE triangle (reflected about x-axis)
    // Reflection formula: x' = x, y' = -y
    glColor3f(0.0, 0.0, 1.0);
    glBegin(GL_TRIANGLES);
        glVertex2f(x_1, -y_1);
        glVertex2f(x_2, -y_2);
        glVertex2f(x_3, -y_3);
    glEnd();
    
    glFlush();
}

void init() {
    glClearColor(1.0, 1.0, 1.0, 1.0);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluOrtho2D(0, 500, -400, 400);
}

int main(int argc, char** argv) {
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_SINGLE | GLUT_RGB);
    glutInitWindowSize(500, 500);
    glutCreateWindow("2D Reflection - Triangle");
    init();
    glutDisplayFunc(display);
    glutMainLoop();
    return 0;
}


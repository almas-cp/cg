#include <GL/glut.h>

float car_x = 50;  // Car position

void display() {
    glClear(GL_COLOR_BUFFER_BIT);
    
    // Red car (rectangle)
    glColor3f(1.0, 0.0, 0.0);
    glBegin(GL_QUADS);
        glVertex2f(car_x, 200);
        glVertex2f(car_x + 100, 200);
        glVertex2f(car_x + 100, 250);
        glVertex2f(car_x, 250);
    glEnd();
    
    glFlush();
}

void update() {
    car_x += 1;
    if (car_x > 600) car_x = -100;  // Reset to left
    glutPostRedisplay();
}

void init() {
    glClearColor(0.8, 0.8, 0.8, 1.0);  // Gray road
    gluOrtho2D(0, 500, 0, 500);
}

int main(int argc, char** argv) {
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_SINGLE | GLUT_RGB);
    glutInitWindowSize(500, 500);
    glutCreateWindow("Moving Car");
    init();
    glutDisplayFunc(display);
    glutIdleFunc(update);
    glutMainLoop();
    return 0;
}

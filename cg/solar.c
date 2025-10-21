#include <GL/glut.h>
#include <math.h>

float angle_red = 0;   // Red circle angle
float angle_blue = 0;  // Blue circle angle

void display() {
    glClear(GL_COLOR_BUFFER_BIT);
    
    // Big yellow circle (sun) at center
    glColor3f(1.0, 1.0, 0.0);
    glBegin(GL_POLYGON);
    for (int i = 0; i < 50; i++) {
        float a = i * 3.14 * 2 / 50;
        glVertex2f(250 + 50*cos(a), 250 + 50*sin(a));
    }
    glEnd();
    
    // Red circle orbiting (fast)
    glColor3f(1.0, 0.0, 0.0);
    float red_x = 250 + 120 * cos(angle_red);
    float red_y = 250 + 120 * sin(angle_red);
    glBegin(GL_POLYGON);
    for (int i = 0; i < 50; i++) {
        float a = i * 3.14 * 2 / 50;
        glVertex2f(red_x + 20*cos(a), red_y + 20*sin(a));
    }
    glEnd();
    
    // Blue circle orbiting (slow)
    glColor3f(0.0, 0.0, 1.0);
    float blue_x = 250 + 180 * cos(angle_blue);
    float blue_y = 250 + 180 * sin(angle_blue);
    glBegin(GL_POLYGON);
    for (int i = 0; i < 50; i++) {
        float a = i * 3.14 * 2 / 50;
        glVertex2f(blue_x + 20*cos(a), blue_y + 20*sin(a));
    }
    glEnd();
    
    glFlush();
}

void update() {
    angle_red += 0.03;   // Fast orbit
    angle_blue += 0.01;  // Slow orbit
    glutPostRedisplay();
}

void init() {
    glClearColor(0.0, 0.0, 0.0, 1.0);
    gluOrtho2D(0, 500, 0, 500);
}

int main(int argc, char** argv) {
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_SINGLE | GLUT_RGB);
    glutInitWindowSize(500, 500);
    glutCreateWindow("Orbiting Circles");
    init();
    glutDisplayFunc(display);
    glutIdleFunc(update);
    glutMainLoop();
    return 0;
}

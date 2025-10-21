#include <GL/glut.h>
#include <math.h>

float sun_y = 50;  // Sun position

// Helper function to draw a circle
void circle(float x, float y, float r) {
    glBegin(GL_POLYGON);
    for (int i = 0; i < 50; i++) {
        float a = i * 6.28 / 50;
        glVertex2f(x + r*cos(a), y + r*sin(a));
    }
    glEnd();
}

void display() {
    glClear(GL_COLOR_BUFFER_BIT);
    
    // Left mountain (green)
    glColor3f(0.0, 0.5, 0.0);
    glBegin(GL_TRIANGLES);
        glVertex2f(50, 50);
        glVertex2f(200, 300);
        glVertex2f(350, 50);
    glEnd();
    
    // Right mountain (green)
    glBegin(GL_TRIANGLES);
        glVertex2f(300, 50);
        glVertex2f(450, 300);
        glVertex2f(600, 50);
    glEnd();
    
    // Sun (yellow circle)
    glColor3f(1.0, 1.0, 0.0);
    circle(350, sun_y, 30);
    
    glFlush();
}

void update() {
    sun_y += 0.5;
    if (sun_y > 450) sun_y = 50;
    glutPostRedisplay();
}

void init() {
    glClearColor(0.5, 0.8, 1.0, 1.0);
    gluOrtho2D(0, 700, 0, 500);
}

int main(int argc, char** argv) {
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_SINGLE | GLUT_RGB);
    glutInitWindowSize(700, 500);
    glutCreateWindow("Sunrise");
    init();
    glutDisplayFunc(display);
    glutIdleFunc(update);
    glutMainLoop();
    return 0;
}


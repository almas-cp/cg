#include <GL/glut.h>
#include <math.h>

void display() {
    glClear(GL_COLOR_BUFFER_BIT);
    glBegin(GL_POINTS);

    float x1 = 50, y1 = 50, x2 = 300, y2 = 200;
    float dx = x2 - x1, dy = y2 - y1;
    int steps = fabs(dx) > fabs(dy) ? fabs(dx) : fabs(dy);
    float xInc = dx / steps, yInc = dy / steps;

    float x = x1, y = y1;
    for (int i = 0; i <= steps; i++) {
        glVertex2i((int)(x + 0.5), (int)(y + 0.5));
        x += xInc;
        y += yInc;
    }

    glEnd();
    glFlush();
}

void init() {
    glClearColor(0, 0, 0, 1);
    gluOrtho2D(0, 500, 0, 500);
}

int main(int argc, char** argv) {
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_SINGLE | GLUT_RGB);
    glutInitWindowSize(500, 500);
    glutCreateWindow("DDA Line - OpenGL");
    init();
    glutDisplayFunc(display);
    glutMainLoop();
    return 0;
}


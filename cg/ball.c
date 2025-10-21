#include <GL/glut.h>
#include <math.h>

float ball_x = 50;
float ball_y = 380;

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
    
    // Draw 3 stairs (brown rectangles)
    glColor3f(0.6, 0.4, 0.2);
    
    // Stair 1 (top)
    glBegin(GL_QUADS);
        glVertex2f(50, 300);
        glVertex2f(200, 300);
        glVertex2f(200, 350);
        glVertex2f(50, 350);
    glEnd();
    
    // Stair 2 (middle)
    glBegin(GL_QUADS);
        glVertex2f(200, 200);
        glVertex2f(350, 200);
        glVertex2f(350, 250);
        glVertex2f(200, 250);
    glEnd();
    
    // Stair 3 (bottom)
    glBegin(GL_QUADS);
        glVertex2f(350, 100);
        glVertex2f(500, 100);
        glVertex2f(500, 150);
        glVertex2f(350, 150);
    glEnd();
    
    // Red ball
    glColor3f(1.0, 0.0, 0.0);
    circle(ball_x, ball_y, 15);
    
    glFlush();
}

void update() {
    ball_x += 1;  // Move right
    
    // Fall down when reaching edge of stairs
    if (ball_x > 200 && ball_y > 280) {
        ball_y -= 2;  // Fall to stair 2
    }
    if (ball_x > 350 && ball_y > 180) {
        ball_y -= 2;  // Fall to stair 3
    }
    if (ball_x > 500 && ball_y > 80) {
        ball_y -= 2;  // Fall to ground
    }
    
    // Reset when off screen
    if (ball_x > 550 || ball_y < 50) {
        ball_x = 50;
        ball_y = 380;
    }
    
    glutPostRedisplay();
}

void init() {
    glClearColor(0.9, 0.9, 0.9, 1.0);
    gluOrtho2D(0, 500, 0, 400);
}

int main(int argc, char** argv) {
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_SINGLE | GLUT_RGB);
    glutInitWindowSize(500, 400);
    glutCreateWindow("Ball Rolling Down Stairs");
    init();
    glutDisplayFunc(display);
    glutIdleFunc(update);
    glutMainLoop();
    return 0;
}

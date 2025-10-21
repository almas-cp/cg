#include <GL/glut.h>

// Initialize OpenGL settings
void myInit() {
    // Set background color to black (R, G, B, Alpha)
    glClearColor(0.0, 0.0, 0.0, 1.0);
    
    // Set up 2D coordinate system (from 0 to 500 on both axes)
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluOrtho2D(0.0, 500.0, 0.0, 500.0);
}

// Draw the house
void display() {
    // Clear the screen
    glClear(GL_COLOR_BUFFER_BIT);
    
    // Draw the house body (rectangle) in RED
    glColor3f(1.0, 0.0, 0.0);  // Red color
    glBegin(GL_QUADS);  // Using GL_QUADS is clearer than GL_POLYGON for rectangles
        glVertex2i(130, 130);  // Bottom-left corner
        glVertex2i(340, 130);  // Bottom-right corner
        glVertex2i(340, 340);  // Top-right corner
        glVertex2i(130, 340);  // Top-left corner
    glEnd();
    
    // Draw the roof (triangle) in GREEN
    glColor3f(0.0, 1.0, 0.0);  // Green color
    glBegin(GL_TRIANGLES);
        glVertex2i(90, 340);   // Left point
        glVertex2i(235, 400);  // Top point (peak of roof)
        glVertex2i(380, 340);  // Right point
    glEnd();
    
    // Force drawing to complete
    glFlush();
}

int main(int argc, char **argv) {
    // Initialize GLUT
    glutInit(&argc, argv);
    
    // Set display mode: single buffer + RGB colors
    glutInitDisplayMode(GLUT_SINGLE | GLUT_RGB);
    
    // Create a 600x600 pixel window
    glutInitWindowSize(600, 600);
    
    // Position window at top-left of screen
    glutInitWindowPosition(0, 0);
    
    // Create window with title
    glutCreateWindow("House");
    
    // Setup OpenGL
    myInit();
    
    // Register display function (what to draw)
    glutDisplayFunc(display);
    
    // Start the main loop (keeps window open)
    glutMainLoop();
    
    return 0;
}

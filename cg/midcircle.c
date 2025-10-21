#include <GL/glut.h>

// Hardcoded circle parameters
int center_x = 250;  // Center x-coordinate
int center_y = 250;  // Center y-coordinate
int radius = 100;    // Circle radius

// Function to plot 8 symmetric points of the circle
// Uses 8-way symmetry property of circles
void plotPoints(int x, int y) {
    glBegin(GL_POINTS);
        // Plot all 8 symmetric points
        glVertex2i(center_x + x, center_y + y);  // Octant 1
        glVertex2i(center_x - x, center_y + y);  // Octant 2
        glVertex2i(center_x + x, center_y - y);  // Octant 3
        glVertex2i(center_x - x, center_y - y);  // Octant 4
        glVertex2i(center_x + y, center_y + x);  // Octant 5
        glVertex2i(center_x - y, center_y + x);  // Octant 6
        glVertex2i(center_x + y, center_y - x);  // Octant 7
        glVertex2i(center_x - y, center_y - x);  // Octant 8
    glEnd();
}

// Draw the circle using Mid-Point Circle Algorithm
void display() {
    // Clear the screen
    glClear(GL_COLOR_BUFFER_BIT);
    
    // Set circle color to green
    glColor3f(0.0, 1.0, 0.0);
    
    // Starting point: begin at (0, radius)
    int x = 0;
    int y = radius;
    
    // Initial decision parameter
    // Determines which pixel is closer to the circle
    int p = 1 - radius;
    
    // Plot the first set of points
    plotPoints(x, y);
    
    // Loop until we've drawn 45 degrees (1/8 of circle)
    // The rest is drawn using symmetry
    while (x < y) {
        x++;  // Always move right
        
        // Update decision parameter and y-coordinate
        if (p < 0) {
            // Midpoint is inside circle, choose pixel to the right
            p = p + 2 * x + 1;
        } else {
            // Midpoint is outside circle, choose diagonal pixel
            y--;
            p = p + 2 * (x - y) + 1;
        }
        
        // Plot the next set of 8 symmetric points
        plotPoints(x, y);
    }
    
    glFlush();
}

// Initialize OpenGL settings
void init() {
    // Black background
    glClearColor(0.0, 0.0, 0.0, 1.0);
    
    // Set up 2D coordinate system
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluOrtho2D(0, 500, 0, 500);
}

int main(int argc, char **argv) {
    // Initialize GLUT
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_SINGLE | GLUT_RGB);
    
    // Create window
    glutInitWindowSize(500, 500);
    glutCreateWindow("Mid-Point Circle Algorithm");
    
    // Setup OpenGL
    init();
    
    // Register display function
    glutDisplayFunc(display);
    
    // Start main loop
    glutMainLoop();
    
    return 0;
}

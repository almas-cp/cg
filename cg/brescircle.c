#include <GL/glut.h>

// Hardcoded circle parameters
int center_x = 250;  // Center x-coordinate
int center_y = 250;  // Center y-coordinate
int radius = 100;    // Circle radius

// Function to plot 8 symmetric points of the circle
// Uses 8-way symmetry property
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

// Draw the circle using Bresenham's Circle Algorithm
void display() {
    // Clear the screen
    glClear(GL_COLOR_BUFFER_BIT);
    
    // Set circle color to cyan (blue + green)
    glColor3f(0.0, 1.0, 1.0);
    
    // Starting point: begin at (0, radius)
    int x = 0;
    int y = radius;
    
    // Initial decision parameter (Bresenham formula)
    // This determines which pixel is closer to the circle
    int d = 3 - 2 * radius;
    
    // Plot the first set of points
    plotPoints(x, y);
    
    // Loop until we've drawn 45 degrees (1/8 of circle)
    while (x <= y) {
        x++;  // Always move right
        
        // Update decision parameter based on position
        if (d < 0) {
            // Circle passes above the midpoint
            // Choose the pixel directly to the right
            d = d + 4 * x + 6;
        } else {
            // Circle passes below the midpoint
            // Choose the diagonal pixel (down and right)
            y--;
            d = d + 4 * (x - y) + 10;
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
    glutCreateWindow("Bresenham's Circle Algorithm");
    
    // Setup OpenGL
    init();
    
    // Register display function
    glutDisplayFunc(display);
    
    // Start main loop
    glutMainLoop();
    
    return 0;
}

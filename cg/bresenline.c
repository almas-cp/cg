#include <GL/glut.h>
#include <math.h>

// Hardcoded line endpoints
int x_start = 50;
int y_start = 100;
int x_end = 400;
int y_end = 300;

// Draw the line using Bresenham's algorithm
void display() {
    // Clear the screen
    glClear(GL_COLOR_BUFFER_BIT);
    
    // Calculate horizontal and vertical distances
    int dx = abs(x_end - x_start);
    int dy = abs(y_end - y_start);
    
    // Starting point
    int x = x_start;
    int y = y_start;
    
    // Initial decision parameter
    // Determines whether to move diagonally or horizontally
    int p = 2 * dy - dx;
    
    // Make points bigger (10 pixels wide) so they're easier to see
    glPointSize(10.0f);  // Fixed: added missing semicolon
    
    // Start drawing pixels
    glBegin(GL_POINTS);
    
    // Loop from start to end
    while (x <= x_end) {
        // Draw current pixel
        glVertex2i(x, y);
        
        // Update decision parameter and position
        if (p < 0) {
            // Move only horizontally (y stays same)
            p = p + 2 * dy;
        } else {
            // Move diagonally (both x and y increase)
            y = y + 1;
            p = p + 2 * dy - 2 * dx;
        }
        
        // Always move to next x position
        x++;
    }
    
    glEnd();
    glFlush();
}

// Initialize OpenGL settings
void myInit() {
    // Set background to black
    glClearColor(0.0, 0.0, 0.0, 1.0);
    
    // Set drawing color to yellow
    glColor3f(1.0, 1.0, 0.0);
    
    // Set up 2D coordinate system
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluOrtho2D(0, 500, 0, 500);
}

int main(int argc, char **argv) {
    // Initialize GLUT
    glutInit(&argc, argv);
    
    // Create window
    glutInitWindowSize(500, 500);
    glutInitWindowPosition(0, 0);
    glutInitDisplayMode(GLUT_RGB | GLUT_SINGLE);
    glutCreateWindow("Bresenham's Line");
    
    // Setup OpenGL
    myInit();
    
    // Register display function
    glutDisplayFunc(display);
    
    // Start main loop
    glutMainLoop();
    
    return 0;
}

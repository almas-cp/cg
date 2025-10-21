#include <GL/glut.h>
#include <stdio.h>
#include <math.h>

// Original line
float x_start = 100.0, y_start = 100.0;
float x_end = 300.0, y_end = 300.0;

// Transformed line
float tx_start, ty_start, tx_end, ty_end;

// Current transformation state
int current_transform = 0;

// Display the line
void display() {
    glClear(GL_COLOR_BUFFER_BIT);
    
    // Draw transformed line in RED
    glColor3f(1.0, 0.0, 0.0);
    glLineWidth(3.0);
    glBegin(GL_LINES);
        glVertex2f(tx_start, ty_start);
        glVertex2f(tx_end, ty_end);
    glEnd();
    
    glFlush();
}

// Check for terminal input
void checkInput() {
    int choice;
    
    // Check if there's input available (non-blocking check)
    printf("\nMenu:\n");
    printf("1. Translation\n");
    printf("2. Rotation\n");
    printf("3. Scaling\n");
    printf("4. Reset\n");
    printf("0. Exit\n");
    printf("Enter choice: ");
    
    if (scanf("%d", &choice) == 1) {
        switch(choice) {
            case 1:  // Translation
                printf("Applying Translation...\n");
                tx_start = x_start + 50;
                ty_start = y_start + 50;
                tx_end = x_end + 50;
                ty_end = y_end + 50;
                break;
            
            case 2:  // Rotation
                printf("Applying Rotation...\n");
                float angle = 45.0 * 3.14159 / 180.0;
                float c = cos(angle);
                float s = sin(angle);
                tx_start = x_start * c - y_start * s;
                ty_start = x_start * s + y_start * c;
                tx_end = x_end * c - y_end * s;
                ty_end = x_end * s + y_end * c;
                break;
            
            case 3:  // Scaling
                printf("Applying Scaling...\n");
                tx_start = x_start * 1.5;
                ty_start = y_start * 1.5;
                tx_end = x_end * 1.5;
                ty_end = y_end * 1.5;
                break;
            
            case 4:  // Reset
                printf("Resetting...\n");
                tx_start = x_start;
                ty_start = y_start;
                tx_end = x_end;
                ty_end = y_end;
                break;
            
            case 0:  // Exit
                printf("Exiting...\n");
                exit(0);
                break;
            
            default:
                printf("Invalid choice!\n");
        }
        
        glutPostRedisplay();  // Redraw
    }
}

void init() {
    glClearColor(1.0, 1.0, 1.0, 1.0);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluOrtho2D(0, 500, 0, 500);
    
    // Start with original line
    tx_start = x_start;
    ty_start = y_start;
    tx_end = x_end;
    ty_end = y_end;
}

int main(int argc, char** argv) {
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_SINGLE | GLUT_RGB);
    glutInitWindowSize(500, 500);
    glutInitWindowPosition(100, 100);
    glutCreateWindow("2D Transformations");
    
    init();
    glutDisplayFunc(display);
    glutIdleFunc(checkInput);  // Check for input continuously
    
    glutMainLoop();
    return 0;
}

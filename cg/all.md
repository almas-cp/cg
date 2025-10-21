# OpenGL Graphics Programs - Algorithm Reference

## 1. Drawing a House Using OpenGL

### Algorithm
1. Set background color to black
2. Configure 2D orthographic projection (0-500 on both axes)
3. Draw house body (red rectangle) using `GL_QUADS`
4. Draw roof (green triangle) using `GL_TRIANGLES`

### Core Implementation
```c
void display() {
    glClear(GL_COLOR_BUFFER_BIT);
    
    // Red house body
    glColor3f(1.0, 0.0, 0.0);
    glBegin(GL_QUADS);
        glVertex2i(130, 130);
        glVertex2i(340, 130);
        glVertex2i(340, 340);
        glVertex2i(130, 340);
    glEnd();
    
    // Green roof
    glColor3f(0.0, 1.0, 0.0);
    glBegin(GL_TRIANGLES);
        glVertex2i(90, 340);
        glVertex2i(235, 400);
        glVertex2i(380, 340);
    glEnd();
    
    glFlush();
}
```

---

## 2. DDA Line Drawing Algorithm

### Algorithm
1. Calculate `dx = x2 - x1` and `dy = y2 - y1`
2. Determine steps: `steps = max(|dx|, |dy|)`
3. Calculate increments: `xInc = dx/steps`, `yInc = dy/steps`
4. Starting from (x1, y1), plot points and increment x, y
5. Repeat for all steps

### Core Implementation
```c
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
```

---

## 3. Bresenham Line Drawing Algorithm

### Algorithm
1. Calculate `dx = |x2 - x1|` and `dy = |y2 - y1|`
2. Initialize decision parameter: `p = 2*dy - dx`
3. Start at (x1, y1)
4. For each x from x1 to x2:
   - Plot point (x, y)
   - If p < 0: `p = p + 2*dy` (move horizontally)
   - Else: `p = p + 2*dy - 2*dx` and `y++` (move diagonally)

### Core Implementation
```c
void display() {
    glClear(GL_COLOR_BUFFER_BIT);
    
    int dx = abs(x_end - x_start);
    int dy = abs(y_end - y_start);
    int x = x_start, y = y_start;
    int p = 2 * dy - dx;
    
    glBegin(GL_POINTS);
    while (x <= x_end) {
        glVertex2i(x, y);
        if (p < 0) {
            p = p + 2 * dy;
        } else {
            y = y + 1;
            p = p + 2 * dy - 2 * dx;
        }
        x++;
    }
    glEnd();
    glFlush();
}
```

---

## 4. Midpoint Circle Drawing Algorithm

### Algorithm
1. Start at point (0, r) where r is radius
2. Initialize decision parameter: `p = 1 - r`
3. While x < y:
   - Plot 8 symmetric points
   - Increment x
   - If p < 0: `p = p + 2*x + 1`
   - Else: `p = p + 2*(x - y) + 1` and `y--`

### 8-Way Symmetry Points
```
(cx+x, cy+y), (cx-x, cy+y), (cx+x, cy-y), (cx-x, cy-y)
(cx+y, cy+x), (cx-y, cy+x), (cx+y, cy-x), (cx-y, cy-x)
```

### Core Implementation
```c
void plotPoints(int x, int y) {
    glBegin(GL_POINTS);
        glVertex2i(center_x + x, center_y + y);
        glVertex2i(center_x - x, center_y + y);
        glVertex2i(center_x + x, center_y - y);
        glVertex2i(center_x - x, center_y - y);
        glVertex2i(center_x + y, center_y + x);
        glVertex2i(center_x - y, center_y + x);
        glVertex2i(center_x + y, center_y - x);
        glVertex2i(center_x - y, center_y - x);
    glEnd();
}

void display() {
    glClear(GL_COLOR_BUFFER_BIT);
    int x = 0, y = radius;
    int p = 1 - radius;
    
    plotPoints(x, y);
    while (x < y) {
        x++;
        if (p < 0) {
            p = p + 2 * x + 1;
        } else {
            y--;
            p = p + 2 * (x - y) + 1;
        }
        plotPoints(x, y);
    }
    glFlush();
}
```

---

## 5. Bresenham Circle Drawing Algorithm

### Algorithm
1. Start at point (0, r)
2. Initialize decision parameter: `d = 3 - 2*r`
3. While x ≤ y:
   - Plot 8 symmetric points
   - Increment x
   - If d < 0: `d = d + 4*x + 6`
   - Else: `d = d + 4*(x - y) + 10` and `y--`

### Core Implementation
```c
void display() {
    glClear(GL_COLOR_BUFFER_BIT);
    int x = 0, y = radius;
    int d = 3 - 2 * radius;
    
    plotPoints(x, y);
    while (x <= y) {
        x++;
        if (d < 0) {
            d = d + 4 * x + 6;
        } else {
            y--;
            d = d + 4 * (x - y) + 10;
        }
        plotPoints(x, y);
    }
    glFlush();
}
```

---

## 6. Menu-Driven Line Transformations

### Transformation Formulas

**Translation:**
```
x' = x + tx
y' = y + ty
```

**Rotation (around origin):**
```
x' = x*cos(θ) - y*sin(θ)
y' = x*sin(θ) + y*cos(θ)
```

**Scaling:**
```
x' = x * sx
y' = y * sy
```

### Core Implementation
```c
void checkInput() {
    int choice;
    scanf("%d", &choice);
    
    switch(choice) {
        case 1:  // Translation
            tx_start = x_start + 50;
            ty_start = y_start + 50;
            tx_end = x_end + 50;
            ty_end = y_end + 50;
            break;
        
        case 2:  // Rotation
            float angle = 45.0 * 3.14159 / 180.0;
            float c = cos(angle), s = sin(angle);
            tx_start = x_start * c - y_start * s;
            ty_start = x_start * s + y_start * c;
            tx_end = x_end * c - y_end * s;
            ty_end = x_end * s + y_end * c;
            break;
        
        case 3:  // Scaling
            tx_start = x_start * 1.5;
            ty_start = y_start * 1.5;
            tx_end = x_end * 1.5;
            ty_end = y_end * 1.5;
            break;
    }
    glutPostRedisplay();
}
```

---

## 7. Triangle Rotation

### Algorithm
Rotate triangle 45° around center point (250, 250):
1. Translate point to origin: `(x - cx, y - cy)`
2. Apply rotation: `x' = x*cos(θ) - y*sin(θ)`, `y' = x*sin(θ) + y*cos(θ)`
3. Translate back: `(x' + cx, y' + cy)`

### Core Implementation
```c
void display() {
    glClear(GL_COLOR_BUFFER_BIT);
    
    // Original red triangle
    glColor3f(1.0, 0.0, 0.0);
    glBegin(GL_TRIANGLES);
        glVertex2f(250, 350);
        glVertex2f(150, 200);
        glVertex2f(350, 200);
    glEnd();
    
    // Rotated blue triangle (45 degrees)
    float angle = 45 * 3.14159 / 180;
    glColor3f(0.0, 0.0, 1.0);
    glBegin(GL_TRIANGLES);
        glVertex2f(250 + 0*cos(angle) - 100*sin(angle), 
                   250 + 0*sin(angle) + 100*cos(angle));
        glVertex2f(250 + (-100)*cos(angle) - (-50)*sin(angle), 
                   250 + (-100)*sin(angle) + (-50)*cos(angle));
        glVertex2f(250 + 100*cos(angle) - (-50)*sin(angle), 
                   250 + 100*sin(angle) + (-50)*cos(angle));
    glEnd();
    glFlush();
}
```

---

## 8. Rectangle Shearing

### Algorithm
Apply combined shearing transformation:
```
x' = x + shx * y
y' = y + shy * x
```
Where shx = 0.5, shy = 0.3

### Core Implementation
```c
void display() {
    glClear(GL_COLOR_BUFFER_BIT);
    
    // Original red rectangle
    glColor3f(1.0, 0.0, 0.0);
    glBegin(GL_QUADS);
        glVertex2f(x_1, ya_1);
        glVertex2f(x_2, ya_2);
        glVertex2f(x_3, ya_3);
        glVertex2f(x_4, ya_4);
    glEnd();
    
    // Sheared blue rectangle
    glColor3f(0.0, 0.0, 1.0);
    glBegin(GL_QUADS);
        glVertex2f(x_1 + shx*ya_1, ya_1 + shy*x_1);
        glVertex2f(x_2 + shx*ya_2, ya_2 + shy*x_2);
        glVertex2f(x_3 + shx*ya_3, ya_3 + shy*x_3);
        glVertex2f(x_4 + shx*ya_4, ya_4 + shy*x_4);
    glEnd();
    glFlush();
}
```

---

## 9. Triangle Reflection

### Algorithm
Reflect triangle about x-axis:
```
x' = x
y' = -y
```

### Core Implementation
```c
void display() {
    glClear(GL_COLOR_BUFFER_BIT);
    
    // Original red triangle
    glColor3f(1.0, 0.0, 0.0);
    glBegin(GL_TRIANGLES);
        glVertex2f(x_1, y_1);
        glVertex2f(x_2, y_2);
        glVertex2f(x_3, y_3);
    glEnd();
    
    // Reflected blue triangle
    glColor3f(0.0, 0.0, 1.0);
    glBegin(GL_TRIANGLES);
        glVertex2f(x_1, -y_1);
        glVertex2f(x_2, -y_2);
        glVertex2f(x_3, -y_3);
    glEnd();
    glFlush();
}
```

---

## 10. Solar System Simulation

### Algorithm
1. Draw sun (yellow circle) at center
2. Calculate planet positions using parametric equations:
   ```
   planet_x = center_x + orbit_radius * cos(angle)
   planet_y = center_y + orbit_radius * sin(angle)
   ```
3. Update angles each frame for animation
4. Red planet orbits fast (angle += 0.03)
5. Blue planet orbits slow (angle += 0.01)

### Core Implementation
```c
void display() {
    glClear(GL_COLOR_BUFFER_BIT);
    
    // Yellow sun
    glColor3f(1.0, 1.0, 0.0);
    glBegin(GL_POLYGON);
    for (int i = 0; i < 50; i++) {
        float a = i * 3.14 * 2 / 50;
        glVertex2f(250 + 50*cos(a), 250 + 50*sin(a));
    }
    glEnd();
    
    // Red planet (fast orbit)
    glColor3f(1.0, 0.0, 0.0);
    float red_x = 250 + 120 * cos(angle_red);
    float red_y = 250 + 120 * sin(angle_red);
    // Draw circle at (red_x, red_y)
    
    // Blue planet (slow orbit)
    glColor3f(0.0, 0.0, 1.0);
    float blue_x = 250 + 180 * cos(angle_blue);
    float blue_y = 250 + 180 * sin(angle_blue);
    // Draw circle at (blue_x, blue_y)
    
    glFlush();
}

void update() {
    angle_red += 0.03;
    angle_blue += 0.01;
    glutPostRedisplay();
}
```

---

## 11. Moving Car Animation

### Algorithm
1. Draw car (red rectangle) at current position
2. Move car right: `car_x += 1`
3. Check if car exits screen: `if (car_x > 600)`
4. Reset position to left: `car_x = -100`
5. Repeat continuously

### Core Implementation
```c
void display() {
    glClear(GL_COLOR_BUFFER_BIT);
    
    // Red car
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
    if (car_x > 600) car_x = -100;
    glutPostRedisplay();
}
```

---

## 12. Falling Ball Animation

### Algorithm
1. Draw stairs (3 brown rectangles)
2. Draw ball (red circle) at current position
3. Move ball right: `ball_x += 1`
4. Check position against stair edges:
   - If past edge and above next stair: `ball_y -= 2` (fall)
5. Reset when off-screen

### Core Implementation
```c
void display() {
    glClear(GL_COLOR_BUFFER_BIT);
    
    // Draw 3 stairs (brown rectangles)
    glColor3f(0.6, 0.4, 0.2);
    // Stair 1: (50,300) to (200,350)
    // Stair 2: (200,200) to (350,250)
    // Stair 3: (350,100) to (500,150)
    
    // Red ball
    glColor3f(1.0, 0.0, 0.0);
    circle(ball_x, ball_y, 15);
    glFlush();
}

void update() {
    ball_x += 1;
    
    // Fall logic
    if (ball_x > 200 && ball_y > 280) ball_y -= 2;
    if (ball_x > 350 && ball_y > 180) ball_y -= 2;
    if (ball_x > 500 && ball_y > 80) ball_y -= 2;
    
    // Reset
    if (ball_x > 550 || ball_y < 50) {
        ball_x = 50;
        ball_y = 380;
    }
    glutPostRedisplay();
}
```

---

## Common OpenGL Setup Pattern

```c
void init() {
    glClearColor(0.0, 0.0, 0.0, 1.0);  // Background color
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluOrtho2D(0, 500, 0, 500);  // 2D coordinate system
}

int main(int argc, char** argv) {
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_SINGLE | GLUT_RGB);
    glutInitWindowSize(500, 500);
    glutCreateWindow("Window Title");
    init();
    glutDisplayFunc(display);
    glutIdleFunc(update);  // For animations
    glutMainLoop();
    return 0;
}
```

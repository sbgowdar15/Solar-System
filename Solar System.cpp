#include <GL/glut.h>
#include <cmath>
#include <cstdlib>

float angleSun = 0.0f;
float angleEarth = 0.0f;
float angleMoon = 0.0f;

float speedFactor = 1.0f;  // Speed control

void initLighting() {
    glEnable(GL_LIGHTING);
    glEnable(GL_LIGHT0);
    glEnable(GL_LIGHT1);

    GLfloat lightPos0[] = { 0.0f, 0.0f, 0.0f, 1.0f };  // Sun (center)
    GLfloat lightColor0[] = { 1.0f, 1.0f, 0.8f, 1.0f };

    GLfloat lightPos1[] = { 5.0f, 5.0f, 10.0f, 0.0f };  // Fill light
    GLfloat lightColor1[] = { 0.2f, 0.2f, 0.4f, 1.0f };

    glLightfv(GL_LIGHT0, GL_POSITION, lightPos0);
    glLightfv(GL_LIGHT0, GL_DIFFUSE, lightColor0);
    glLightfv(GL_LIGHT0, GL_SPECULAR, lightColor0);

    glLightfv(GL_LIGHT1, GL_POSITION, lightPos1);
    glLightfv(GL_LIGHT1, GL_DIFFUSE, lightColor1);
    glLightfv(GL_LIGHT1, GL_SPECULAR, lightColor1);
}

void setMaterial(float r, float g, float b, float shininess = 50.0f) {
    GLfloat ambient[] = { r * 0.2f, g * 0.2f, b * 0.2f, 1.0f };
    GLfloat diffuse[] = { r, g, b, 1.0f };
    GLfloat specular[] = { 1.0f, 1.0f, 1.0f, 1.0f };

    glMaterialfv(GL_FRONT, GL_AMBIENT, ambient);
    glMaterialfv(GL_FRONT, GL_DIFFUSE, diffuse);
    glMaterialfv(GL_FRONT, GL_SPECULAR, specular);
    glMaterialf(GL_FRONT, GL_SHININESS, shininess);
}

void drawSphere(float radius) {
    GLUquadric* quad = gluNewQuadric();
    gluSphere(quad, radius, 30, 30);
    gluDeleteQuadric(quad);
}

void display() {
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    glLoadIdentity();

    gluLookAt(0.0, 10.0, 25.0,
        0.0, 0.0, 0.0,
        0.0, 1.0, 0.0);

    initLighting();

    // Sun
    glPushMatrix();
    setMaterial(1.0f, 1.0f, 0.0f); // Yellow
    glRotatef(angleSun, 0, 1, 0);
    drawSphere(2.0);
    glPopMatrix();

    // Earth orbiting Sun
    glPushMatrix();
    glRotatef(angleEarth, 0, 1, 0);
    glTranslatef(7.0, 0.0, 0.0);
    setMaterial(0.2f, 0.5f, 1.0f); // Blue
    drawSphere(1.0);

    // Moon orbiting Earth
    glPushMatrix();
    glRotatef(angleMoon, 0, 1, 0);
    glTranslatef(2.0, 0.0, 0.0);
    setMaterial(0.6f, 0.6f, 0.6f); // Gray
    drawSphere(0.3);
    glPopMatrix();

    glPopMatrix();

    glutSwapBuffers();
}

void update() {
    angleSun += 0.05f * speedFactor;
    angleEarth += 0.2f * speedFactor;
    angleMoon += 1.0f * speedFactor;

    if (angleSun > 360) angleSun -= 360;
    if (angleEarth > 360) angleEarth -= 360;
    if (angleMoon > 360) angleMoon -= 360;

    glutPostRedisplay();
}

void reshape(int w, int h) {
    if (h == 0) h = 1;
    float aspect = (float)w / (float)h;

    glViewport(0, 0, w, h);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluPerspective(45.0, aspect, 1.0, 100.0);
    glMatrixMode(GL_MODELVIEW);
}

void keyboard(unsigned char key, int x, int y) {
    switch (key) {
    case 27:  // ESC
        exit(0);
    case '+':
        speedFactor += 0.1f;
        if (speedFactor > 5.0f) speedFactor = 5.0f;
        break;
    case '-':
        speedFactor -= 0.1f;
        if (speedFactor < 0.1f) speedFactor = 0.1f;
        break;
    }
}

void initGL() {
    glEnable(GL_DEPTH_TEST);
    glEnable(GL_COLOR_MATERIAL);
    glClearColor(0.05f, 0.05f, 0.1f, 1.0f); // Space blue background
}

int main(int argc, char** argv) {
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB | GLUT_DEPTH);
    glutInitWindowSize(1000, 700);
    glutCreateWindow("3D Solar System Simulation");

    initGL();
    glutDisplayFunc(display);
    glutReshapeFunc(reshape);
    glutKeyboardFunc(keyboard);
    glutIdleFunc(update);

    glutMainLoop();
    return 0;
}

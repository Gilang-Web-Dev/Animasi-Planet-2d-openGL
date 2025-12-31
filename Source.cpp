#include <glut.h>
#include <cmath>
#include <cstdlib>
#include <ctime>

#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

float SCALE = 1.2f;

struct Planet {
    float radius;
    float orbit_radius;
    float orbit_speed;
    float r, g, b;
    bool saturn;
};

Planet planets[] = {
    {0.013f, 0.10f, 0, 0.6f, 0.6f, 0.6f, false},
    {0.014f, 0.16f, 0, 0.8f, 0.7f, 0.4f, false},
    {0.018f, 0.22f, 0, 0.2f, 0.4f, 1.0f, false},
    {0.016f, 0.28f, 0, 0.9f, 0.3f, 0.1f, false},
    {0.040f, 0.40f, 0, 0.9f, 0.6f, 0.3f, false},
    {0.035f, 0.50f, 0, 0.9f, 0.8f, 0.5f, true },
    {0.025f, 0.60f, 0, 0.4f, 1.0f, 1.0f, false},
    {0.022f, 0.70f, 0, 0.2f, 0.4f, 1.0f, false},
};

int N = sizeof(planets) / sizeof(Planet);

// random angle
float offsets[20];

void drawCircle(float r) {
    glBegin(GL_LINE_LOOP);
    for (int i = 0;i < 150;i++) {
        float a = 2 * M_PI * i / 150;
        glVertex2f(cos(a) * r, sin(a) * r);
    }
    glEnd();
}

void drawFilledCircle(float r) {
    glBegin(GL_TRIANGLE_FAN);
    glVertex2f(0, 0);
    for (int i = 0;i <= 80;i++) {
        float a = 2 * M_PI * i / 80;
        glVertex2f(cos(a) * r, sin(a) * r);
    }
    glEnd();
}

void drawCincinSaturnus(float r) {
    glBegin(GL_LINE_LOOP);
    for (int i = 0;i < 150;i++) {
        float a = 2 * M_PI * i / 150;
        glVertex2f(cos(a) * r * 2.0f, sin(a) * r * 1.1f);
    }
    glEnd();
}


void display() {
    glClear(GL_COLOR_BUFFER_BIT);
    glLoadIdentity();

    float t = glutGet(GLUT_ELAPSED_TIME) / 1000.0f;

    // 1 rotasi = 10 detik
    float global_speed = 2 * M_PI / 10.0f;

    // garis orbit
    glLineWidth(0.3f);
    glColor3f(1, 1, 1);
    for (int i = 0;i < N;i++) {
        drawCircle(planets[i].orbit_radius * SCALE);
    }

    // matahari
    glColor3f(1.0f, 0.9f, 0.3f);
    drawFilledCircle(0.05f * SCALE);

    // planet
    for (int i = 0;i < N;i++) {
        Planet& p = planets[i];

        float angle = t * global_speed + offsets[i];
        float x = cos(angle) * (p.orbit_radius * SCALE);
        float y = sin(angle) * (p.orbit_radius * SCALE);

        glPushMatrix();
        glTranslatef(x, y, 0);

        glColor3f(p.r, p.g, p.b);
        drawFilledCircle(p.radius * SCALE);

        if (p.saturn) {
            glColor3f(p.r, p.g, p.b);
            glLineWidth(0.4f);
            drawCincinSaturnus(p.radius * SCALE);
        }

        glPopMatrix();
    }

    glutSwapBuffers();
}

void reshape(int w, int h) {
    glViewport(0, 0, w, h);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    float a = (float)w / h;
    gluOrtho2D(-a, a, -1, 1);
    glMatrixMode(GL_MODELVIEW);
}

void timer(int v) {
    glutPostRedisplay();
    glutTimerFunc(16, timer, 0);
}

int main(int argc, char** argv) {

    srand(time(NULL));

    for (int i = 0;i < N;i++) {
        offsets[i] = (float)rand() / RAND_MAX * 2 * M_PI;
    }

    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB);
    glutInitWindowSize(900, 900);
    glutCreateWindow("Tata Surya 2D");

    glClearColor(0, 0, 0, 1);

    glutDisplayFunc(display);
    glutReshapeFunc(reshape);
    glutTimerFunc(0, timer, 0);

    glutMainLoop();
    return 0;
}
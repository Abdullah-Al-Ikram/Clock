#include <GL/glut.h>
#include <cmath>
#include <ctime>
#include <iostream>

const int WINDOW_WIDTH = 800;
const int WINDOW_HEIGHT = 800;
const float CLOCK_RADIUS = 250.0f;
const float PI = 3.14159265359f;

class GraphicsAlgorithms {
public:
    static void bresenhamLine(float x0, float y0, float x1, float y1, float thickness = 1.0f) {
        float dx = std::abs(x1 - x0);
        float dy = std::abs(y1 - y0);

        float sx = (x0 < x1) ? 1 : -1;
        float sy = (y0 < y1) ? 1 : -1;

        float err = dx - dy;

        float x = x0, y = y0;

        if (thickness <= 1.0f) {
            glBegin(GL_POINTS);
            while (true) {
                glVertex2f(x, y);

                if (std::abs(x - x1) < 0.5f && std::abs(y - y1) < 0.5f) break;

                float e2 = 2 * err;
                if (e2 > -dy) {
                    err -= dy;
                    x += sx;
                }
                if (e2 < dx) {
                    err += dx;
                    y += sy;
                }
            }
            glEnd();
        }
        else {
            drawThickLineSimple(x0, y0, x1, y1, thickness);
        }
    }

    static void drawThickLineSimple(float x0, float y0, float x1, float y1, float thickness) {
        float dx = x1 - x0;
        float dy = y1 - y0;
        float len = sqrt(dx * dx + dy * dy);

        if (len < 0.01f) return;

        float offsetX = -dy / len * thickness / 2.0f;
        float offsetY = dx / len * thickness / 2.0f;

        glBegin(GL_QUADS);
        glVertex2f(x0 + offsetX, y0 + offsetY);
        glVertex2f(x1 + offsetX, y1 + offsetY);
        glVertex2f(x1 - offsetX, y1 - offsetY);
        glVertex2f(x0 - offsetX, y0 - offsetY);
        glEnd();
    }
};

class Clock {
private:
    float centerX, centerY;
    float radius;

public:
    Clock(float x, float y, float r) : centerX(x), centerY(y), radius(r) {}

    void drawCircleOutline(float cx, float cy, float r, int segments = 120) {
        glBegin(GL_LINE_LOOP);
        for (int i = 0; i < segments; i++) {
            float angle = 2.0f * PI * i / segments;
            glVertex2f(cx + r * cos(angle), cy + r * sin(angle));
        }
        glEnd();
    }

    void drawFilledCircle(float cx, float cy, float r, int segments = 120) {
        glBegin(GL_TRIANGLE_FAN);
        glVertex2f(cx, cy);
        for (int i = 0; i <= segments; i++) {
            float angle = 2.0f * PI * i / segments;
            float x = cx + r * cos(angle);
            float y = cy + r * sin(angle);
            glVertex2f(x, y);
        }
        glEnd();
    }

    void drawGradientCircle(float cx, float cy, float outerR, float innerR) {
        int layers = 20;
        for (int i = 0; i < layers; i++) {
            float ratio = (float)i / layers;
            float r = outerR + (innerR - outerR) * ratio;

            float brightness = 0.15f + (1.0f - ratio) * 0.35f;
            glColor3f(0.0f, 0.15f + brightness * 0.7f, 0.3f + brightness * 0.5f);

            drawFilledCircle(cx, cy, r, 100);
        }
    }

    void drawClockFace() {
        glColor3f(0.85f, 0.4f, 0.0f);
        drawCircleOutline(centerX, centerY, radius * 0.90f, 120);

        drawGradientCircle(centerX, centerY, radius * 0.88f, radius * 0.5f);

        glColor3f(0.0f, 0.25f, 0.55f);
        drawFilledCircle(centerX, centerY, radius * 0.50f, 100);
    }

    void drawHourMarkings() {
        glColor3f(0.7f, 0.7f, 0.7f);

        for (int i = 0; i < 60; i++) {
            if (i % 5 == 0) continue;

            float angle = (90.0f - i * 6.0f) * PI / 180.0f;
            float x1 = centerX + (radius * 0.85f) * cos(angle);
            float y1 = centerY + (radius * 0.85f) * sin(angle);
            float x2 = centerX + (radius * 0.80f) * cos(angle);
            float y2 = centerY + (radius * 0.80f) * sin(angle);
            GraphicsAlgorithms::drawThickLineSimple(x1, y1, x2, y2, 2.0f);
        }

        glColor3f(1.0f, 1.0f, 1.0f);

        for (int i = 0; i < 12; i++) {
            float angle = (90.0f - i * 30.0f) * PI / 180.0f;
            float x1 = centerX + (radius * 0.85f) * cos(angle);
            float y1 = centerY + (radius * 0.85f) * sin(angle);
            float x2 = centerX + (radius * 0.75f) * cos(angle);
            float y2 = centerY + (radius * 0.75f) * sin(angle);
            GraphicsAlgorithms::drawThickLineSimple(x1, y1, x2, y2, 5.0f);
        }
        drawNumbers();
    }

    void drawNumbers() {
        glColor3f(1.0f, 1.0f, 1.0f);

        float numRadius = radius * 0.63f;
        const char* numbers[] = { "12", "1", "2", "3", "4", "5", "6", "7", "8", "9", "10", "11" };

        for (int i = 0; i < 12; i++) {
            float angle = (90.0f - i * 30.0f) * PI / 180.0f;
            float x = centerX + numRadius * cos(angle);
            float y = centerY + numRadius * sin(angle);
            glRasterPos2f(x - 6, y - 5);
            for (const char* c = numbers[i]; *c != '\0'; c++) {
                glutBitmapCharacter(GLUT_BITMAP_HELVETICA_12, *c);
            }
        }
    }

    void drawClockHands() {
        time_t currentTime = time(0);
        struct tm* timeInfo = localtime(&currentTime);

        int hours = timeInfo->tm_hour;
        int minutes = timeInfo->tm_min;
        int seconds = timeInfo->tm_sec;
        float secondAngle = seconds * 6.0f;
        float minuteAngle = (minutes + seconds / 60.0f) * 6.0f;
        float hourAngle = ((hours % 12) + minutes / 60.0f) * 30.0f;
        float secRad = (90.0f - secondAngle) * PI / 180.0f;
        float minRad = (90.0f - minuteAngle) * PI / 180.0f;
        float hrRad = (90.0f - hourAngle) * PI / 180.0f;

        glColor3f(0.2f, 0.8f, 1.0f);
        float hourX = centerX + (radius * 0.45f) * cos(hrRad);
        float hourY = centerY + (radius * 0.45f) * sin(hrRad);
        glColor3f(0.1f, 0.1f, 0.15f);
        GraphicsAlgorithms::drawThickLineSimple(centerX + 1.5f, centerY + 1.5f, hourX + 1.5f, hourY + 1.5f, 7.0f);

        glColor3f(0.2f, 0.8f, 1.0f);
        GraphicsAlgorithms::drawThickLineSimple(centerX, centerY, hourX, hourY, 7.0f);

        glColor3f(0.3f, 0.9f, 1.0f);
        float minX = centerX + (radius * 0.65f) * cos(minRad);
        float minY = centerY + (radius * 0.65f) * sin(minRad);

        glColor3f(0.1f, 0.1f, 0.15f);
        GraphicsAlgorithms::drawThickLineSimple(centerX + 1.5f, centerY + 1.5f, minX + 1.5f, minY + 1.5f, 5.0f);

        glColor3f(0.3f, 0.9f, 1.0f);
        GraphicsAlgorithms::drawThickLineSimple(centerX, centerY, minX, minY, 5.0f);

        glColor3f(1.0f, 0.2f, 0.2f);
        float secX = centerX + (radius * 0.75f) * cos(secRad);
        float secY = centerY + (radius * 0.75f) * sin(secRad);

        glColor3f(0.1f, 0.1f, 0.15f);
        GraphicsAlgorithms::drawThickLineSimple(centerX + 1.0f, centerY + 1.0f, secX + 1.0f, secY + 1.0f, 3.0f);

        glColor3f(1.0f, 0.2f, 0.2f);
        GraphicsAlgorithms::drawThickLineSimple(centerX, centerY, secX, secY, 3.0f);

        glColor3f(1.0f, 0.3f, 0.3f);
        drawFilledCircle(centerX, centerY, 7.0f, 30);

        glColor3f(1.0f, 0.6f, 0.6f);
        drawFilledCircle(centerX, centerY, 4.0f, 20);
    }
};

Clock* clock_obj = nullptr;

void reshape(int w, int h) {
    glViewport(0, 0, w, h);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluOrtho2D(0, WINDOW_WIDTH, 0, WINDOW_HEIGHT);
    glMatrixMode(GL_MODELVIEW);
}

void display() {
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    glLoadIdentity();

    if (clock_obj) {
        clock_obj->drawClockFace();
        clock_obj->drawHourMarkings();
        clock_obj->drawClockHands();
    }

    glFlush();
    glutSwapBuffers();
}

void timer(int value) {
    glutPostRedisplay();
    glutTimerFunc(50, timer, 0);
}

void keyboard(unsigned char key, int x, int y) {
    if (key == 27) {
        exit(0);
    }
}

int main(int argc, char** argv) {
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB | GLUT_DEPTH);
    glutInitWindowSize(WINDOW_WIDTH, WINDOW_HEIGHT);
    glutInitWindowPosition(100, 100);

    glutCreateWindow("Clock");

    glClearColor(0.08f, 0.08f, 0.1f, 1.0f);
    glMatrixMode(GL_PROJECTION);
    gluOrtho2D(0, WINDOW_WIDTH, 0, WINDOW_HEIGHT);
    glMatrixMode(GL_MODELVIEW);

    glEnable(GL_POINT_SMOOTH);
    glEnable(GL_LINE_SMOOTH);
    glHint(GL_POINT_SMOOTH_HINT, GL_NICEST);
    glHint(GL_LINE_SMOOTH_HINT, GL_NICEST);
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

    clock_obj = new Clock(WINDOW_WIDTH / 2.0f, WINDOW_HEIGHT / 2.0f, CLOCK_RADIUS);

    glutDisplayFunc(display);
    glutReshapeFunc(reshape);
    glutKeyboardFunc(keyboard);
    glutTimerFunc(50, timer, 0);

    std::cout << "Clock" << std::endl;
    std::cout << "Press ESC to exit" << std::endl;
    std::cout << std::endl;

    glutMainLoop();
    delete clock_obj;
    return 0;
}

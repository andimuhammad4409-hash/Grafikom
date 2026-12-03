#include <GL/freeglut.h>
#include <cstdlib>
#include <cmath>

// =====================================
// VARIABEL TRANSFORMASI MANUAL
// =====================================

// Translasi
float tx = 0.0f;
float ty = 0.0f;
float tz = -5.0f;

// Rotasi
float angleX = 0.0f;
float angleY = 0.0f;
float angleZ = 0.0f;

// Scaling
float scale = 1.0f;

// =====================================
// VARIABEL ANIMASI OTOMATIS
// =====================================

float autoAngle = 0.0f;
float autoTime = 0.0f;

float floatY = 0.0f;
float moveX = 0.0f;
float autoScale = 1.0f;

bool animationEnabled = true;

bool autoRotate = true;
bool autoFloat = true;
bool autoMove = true;
bool autoScaling = true;

// Ukuran jendela
int windowWidth = 800;
int windowHeight = 700;

// =====================================
// INISIALISASI OPENGL
// =====================================

void init() {

    glClearColor(0.04f, 0.04f, 0.12f, 1.0f);

    glEnable(GL_DEPTH_TEST);
}

// =====================================
// MENGGAMBAR PIRAMIDA 3D
// =====================================

void drawPyramid() {

    glBegin(GL_TRIANGLES);

    // Sisi depan - Merah
    glColor3f(1.0f, 0.2f, 0.2f);

    glVertex3f(-0.8f, -0.7f, 0.8f);
    glVertex3f(0.8f, -0.7f, 0.8f);
    glVertex3f(0.0f, 0.9f, 0.0f);

    // Sisi kanan - Kuning
    glColor3f(1.0f, 0.8f, 0.0f);

    glVertex3f(0.8f, -0.7f, 0.8f);
    glVertex3f(0.8f, -0.7f, -0.8f);
    glVertex3f(0.0f, 0.9f, 0.0f);

    // Sisi belakang - Biru
    glColor3f(0.1f, 0.5f, 1.0f);

    glVertex3f(0.8f, -0.7f, -0.8f);
    glVertex3f(-0.8f, -0.7f, -0.8f);
    glVertex3f(0.0f, 0.9f, 0.0f);

    // Sisi kiri - Ungu
    glColor3f(0.7f, 0.2f, 1.0f);

    glVertex3f(-0.8f, -0.7f, -0.8f);
    glVertex3f(-0.8f, -0.7f, 0.8f);
    glVertex3f(0.0f, 0.9f, 0.0f);

    glEnd();

    // Alas piramida
    glBegin(GL_QUADS);

    glColor3f(0.0f, 0.9f, 0.7f);

    glVertex3f(-0.8f, -0.7f, 0.8f);
    glVertex3f(0.8f, -0.7f, 0.8f);
    glVertex3f(0.8f, -0.7f, -0.8f);
    glVertex3f(-0.8f, -0.7f, -0.8f);

    glEnd();

    // Garis tepi piramida
    glLineWidth(2.0f);

    glColor3f(1.0f, 1.0f, 1.0f);

    glBegin(GL_LINES);

    // Garis menuju puncak
    glVertex3f(-0.8f, -0.7f, 0.8f);
    glVertex3f(0.0f, 0.9f, 0.0f);

    glVertex3f(0.8f, -0.7f, 0.8f);
    glVertex3f(0.0f, 0.9f, 0.0f);

    glVertex3f(0.8f, -0.7f, -0.8f);
    glVertex3f(0.0f, 0.9f, 0.0f);

    glVertex3f(-0.8f, -0.7f, -0.8f);
    glVertex3f(0.0f, 0.9f, 0.0f);

    // Garis alas
    glVertex3f(-0.8f, -0.7f, 0.8f);
    glVertex3f(0.8f, -0.7f, 0.8f);

    glVertex3f(0.8f, -0.7f, 0.8f);
    glVertex3f(0.8f, -0.7f, -0.8f);

    glVertex3f(0.8f, -0.7f, -0.8f);
    glVertex3f(-0.8f, -0.7f, -0.8f);

    glVertex3f(-0.8f, -0.7f, -0.8f);
    glVertex3f(-0.8f, -0.7f, 0.8f);

    glEnd();
}

// =====================================
// MENGGAMBAR GRID
// =====================================

void drawGrid() {

    glLineWidth(1.0f);

    glColor3f(0.25f, 0.25f, 0.35f);

    glBegin(GL_LINES);

    for (int i = -10; i <= 10; i++) {

        glVertex3f((float)i, -0.8f, -10.0f);
        glVertex3f((float)i, -0.8f, 10.0f);

        glVertex3f(-10.0f, -0.8f, (float)i);
        glVertex3f(10.0f, -0.8f, (float)i);
    }

    glEnd();
}

// =====================================
// MENGGAMBAR SUMBU KOORDINAT
// =====================================

void drawAxis() {

    glLineWidth(3.0f);

    glBegin(GL_LINES);

    // Sumbu X - Merah
    glColor3f(1.0f, 0.0f, 0.0f);

    glVertex3f(-4.0f, 0.0f, -5.0f);
    glVertex3f(4.0f, 0.0f, -5.0f);

    // Sumbu Y - Hijau
    glColor3f(0.0f, 1.0f, 0.0f);

    glVertex3f(0.0f, -4.0f, -5.0f);
    glVertex3f(0.0f, 4.0f, -5.0f);

    // Sumbu Z - Biru
    glColor3f(0.0f, 0.4f, 1.0f);

    glVertex3f(0.0f, 0.0f, -9.0f);
    glVertex3f(0.0f, 0.0f, -1.0f);

    glEnd();
}

// =====================================
// MENAMPILKAN TEKS
// =====================================

void drawText(float x, float y, const char* text) {

    glRasterPos2f(x, y);

    while (*text) {

        glutBitmapCharacter(
            GLUT_BITMAP_8_BY_13, *text
        );

        text++;
    }
}

void displayText() {

    glMatrixMode(GL_PROJECTION);

    glPushMatrix();
    glLoadIdentity();

    gluOrtho2D(
        0, windowWidth,
        0, windowHeight
    );

    glMatrixMode(GL_MODELVIEW);

    glPushMatrix();
    glLoadIdentity();

    glDisable(GL_DEPTH_TEST);

    glColor3f(1.0f, 1.0f, 1.0f);

    drawText(15, windowHeight - 25,
        "PROJECT UAS: TRANSFORMASI GEOMETRI 3D");

    drawText(15, windowHeight - 50,
        "TRANSLASI: W/S = Atas/Bawah");

    drawText(15, windowHeight - 70,
        "A/D = Kiri/Kanan | Q/E = Maju/Mundur");

    drawText(15, windowHeight - 100,
        "ROTASI: I/K = Sumbu X");

    drawText(15, windowHeight - 120,
        "J/L = Sumbu Y | U/O = Sumbu Z");

    drawText(15, windowHeight - 150,
        "SCALING: + = Perbesar | - = Perkecil");

    drawText(15, windowHeight - 180,
        "ANIMASI: SPACE = ON/OFF");

    drawText(15, windowHeight - 200,
        "1 = Rotasi | 2 = Melayang");

    drawText(15, windowHeight - 220,
        "3 = Scaling Otomatis | 4 = Gerak Kanan/Kiri");

    drawText(15, windowHeight - 250,
        "R = RESET | ESC = KELUAR");

    // Status animasi
    if (animationEnabled) {
        drawText(15, 70, "ANIMASI UTAMA: AKTIF");
    }
    else {
        drawText(15, 70, "ANIMASI UTAMA: BERHENTI");
    }

    if (autoRotate)
        drawText(15, 50, "ROTASI OTOMATIS: AKTIF");
    else
        drawText(15, 50, "ROTASI OTOMATIS: MATI");

    drawText(15, 30, "SUMBU X: MERAH | Y: HIJAU | Z: BIRU");

    glEnable(GL_DEPTH_TEST);

    glPopMatrix();

    glMatrixMode(GL_PROJECTION);

    glPopMatrix();

    glMatrixMode(GL_MODELVIEW);
}

// =====================================
// FUNGSI DISPLAY
// =====================================

void display() {

    glClear(
        GL_COLOR_BUFFER_BIT |
        GL_DEPTH_BUFFER_BIT
    );

    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();

    // Kamera
    gluLookAt(
        0.0, 0.0, 0.0,
        0.0, 0.0, -1.0,
        0.0, 1.0, 0.0
    );

    // Grid dan sumbu koordinat
    drawGrid();
    drawAxis();

    // Mulai transformasi objek
    glPushMatrix();

    // Translasi manual dan otomatis
    glTranslatef(
        tx + moveX,
        ty + floatY,
        tz
    );

    // Rotasi manual
    glRotatef(angleX, 1.0f, 0.0f, 0.0f);
    glRotatef(angleY, 0.0f, 1.0f, 0.0f);
    glRotatef(angleZ, 0.0f, 0.0f, 1.0f);

    // Rotasi otomatis
    glRotatef(
        autoAngle,
        0.0f, 1.0f, 0.0f
    );

    // Scaling manual dan otomatis
    glScalef(
        scale * autoScale,
        scale * autoScale,
        scale * autoScale
    );

    // Menggambar piramida
    drawPyramid();

    glPopMatrix();

    // Menampilkan petunjuk
    displayText();

    glutSwapBuffers();
}

// =====================================
// MENGATUR UKURAN JENDELA
// =====================================

void reshape(int w, int h) {

    if (h == 0)
        h = 1;

    windowWidth = w;
    windowHeight = h;

    glViewport(0, 0, w, h);

    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();

    gluPerspective(
        60.0,
        (float)w / (float)h,
        0.1,
        100.0
    );

    glMatrixMode(GL_MODELVIEW);
}

// =====================================
// FUNGSI KEYBOARD
// =====================================

void keyboard(unsigned char key, int x, int y) {

    switch (key) {

        // TRANSLASI MANUAL
        case 'w': ty += 0.2f; break;
        case 's': ty -= 0.2f; break;
        case 'a': tx -= 0.2f; break;
        case 'd': tx += 0.2f; break;
        case 'q': tz += 0.2f; break;
        case 'e': tz -= 0.2f; break;

        // ROTASI MANUAL X
        case 'i': angleX += 5.0f; break;
        case 'k': angleX -= 5.0f; break;

        // ROTASI MANUAL Y
        case 'j': angleY -= 5.0f; break;
        case 'l': angleY += 5.0f; break;

        // ROTASI MANUAL Z
        case 'u': angleZ -= 5.0f; break;
        case 'o': angleZ += 5.0f; break;

        // SCALING MANUAL
        case '+':
        case '=':
            if (scale < 3.0f)
                scale += 0.1f;
            break;

        case '-':
            if (scale > 0.2f)
                scale -= 0.1f;
            break;

        // ANIMASI UTAMA ON/OFF
        case ' ':
            animationEnabled = !animationEnabled;
            break;

        // PILIH ANIMASI ROTASI
        case '1':
            autoRotate = !autoRotate;
            break;

        // PILIH ANIMASI MELAYANG
        case '2':
            autoFloat = !autoFloat;
            break;

        // PILIH ANIMASI SCALING
        case '3':
            autoScaling = !autoScaling;
            break;

        // PILIH ANIMASI TRANSLASI
        case '4':
            autoMove = !autoMove;
            break;

        // RESET
        case 'r':

            tx = 0.0f;
            ty = 0.0f;
            tz = -5.0f;

            angleX = 0.0f;
            angleY = 0.0f;
            angleZ = 0.0f;

            scale = 1.0f;

            autoAngle = 0.0f;
            autoTime = 0.0f;

            floatY = 0.0f;
            moveX = 0.0f;
            autoScale = 1.0f;

            animationEnabled = true;

            autoRotate = true;
            autoFloat = true;
            autoMove = true;
            autoScaling = true;

            break;

        // KELUAR
        case 27:
            exit(0);
            break;
    }

    glutPostRedisplay();
}

// =====================================
// ANIMASI OTOMATIS MENGGUNAKAN TIMER
// =====================================

void timer(int value) {

    if (animationEnabled) {

        autoTime += 0.025f;

        // Rotasi otomatis
        if (autoRotate) {

            autoAngle += 1.0f;

            if (autoAngle >= 360.0f)
                autoAngle -= 360.0f;
        }

        // Gerakan melayang naik turun
        if (autoFloat) {

            floatY = 0.35f * sin(autoTime);
        }

        // Translasi otomatis kanan kiri
        if (autoMove) {

            moveX = 1.0f * sin(autoTime);
        }

        // Scaling otomatis membesar mengecil
        if (autoScaling) {

            autoScale = 1.0f + 0.2f * sin(autoTime);
        }
    }

    glutPostRedisplay();

    // Memanggil timer setiap 16 milidetik
    glutTimerFunc(16, timer, 0);
}

// =====================================
// PROGRAM UTAMA
// =====================================

int main(int argc, char** argv) {

    glutInit(&argc, argv);

    glutInitDisplayMode(
        GLUT_DOUBLE |
        GLUT_RGB |
        GLUT_DEPTH
    );

    glutInitWindowSize(800, 700);

    glutCreateWindow(
        "Project UAS - Transformasi Geometri 3D"
    );

    init();

    glutDisplayFunc(display);
    glutReshapeFunc(reshape);
    glutKeyboardFunc(keyboard);

    // Memulai animasi otomatis
    glutTimerFunc(16, timer, 0);

    glutMainLoop();

    return 0;
}

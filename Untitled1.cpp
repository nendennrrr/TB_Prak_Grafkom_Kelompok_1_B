#include <GL/glut.h>
#include <cmath>
#include <stdio.h>

// ================= KAMERA =================
float camX = 8, camY = 5, camZ = 8;
float yaw = -45, pitch = -15;
float speed = 0.3f;
int lastX, lastY;
bool mouseDown = false;

// ================= TEXTURE =================
GLuint texWall, texRoof, texGrass, texWood, texWindow;

// ================= LOAD BMP =================
GLuint loadBMP(const char* filename) {
    FILE* f = fopen(filename, "rb");
    if (!f) return 0;

    unsigned char header[54];
    fread(header, 1, 54, f);
    int w = *(int*)&header[18];
    int h = *(int*)&header[22];

    int size = 3 * w * h;
    unsigned char* data = new unsigned char[size];
    fread(data, 1, size, f);
    fclose(f);

    for (int i = 0; i < size; i += 3)
        std::swap(data[i], data[i + 2]);

    GLuint tex;
    glGenTextures(1, &tex);
    glBindTexture(GL_TEXTURE_2D, tex);
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, w, h, 0, GL_RGB, GL_UNSIGNED_BYTE, data);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);

    delete[] data;
    return tex;
}

// ================= KUBUS TEKSTUR =================
void cube(float x, float y, float z) {
    glPushMatrix();
    glScalef(x, y, z);
    glutSolidCube(1);
    glPopMatrix();
}

// ================= RUMAH =================
void house() {
    glBindTexture(GL_TEXTURE_2D, texWall);
    glPushMatrix();
        glTranslatef(0, 0.5, 0);
        cube(2, 1, 2);
    glPopMatrix();

    glBindTexture(GL_TEXTURE_2D, texRoof);
    glPushMatrix();
        glTranslatef(0, 1.3, 0);
        cube(2.4, 0.6, 2.4);
    glPopMatrix();

    // Pintu
    glBindTexture(GL_TEXTURE_2D, texWood);
    glPushMatrix();
        glTranslatef(0, 0.3, 1.01);
        cube(0.4, 0.6, 0.05);
    glPopMatrix();

    // Jendela
    glBindTexture(GL_TEXTURE_2D, texWindow);
    glPushMatrix();
        glTranslatef(-0.7, 0.6, 1.01);
        cube(0.5, 0.4, 0.05);
    glPopMatrix();
}

// ================= POHON =================
void tree(float x, float z) {
    glPushMatrix();
    glTranslatef(x, 0, z);

    glBindTexture(GL_TEXTURE_2D, texWood);
    glPushMatrix();
        glTranslatef(0, 0.5, 0);
        cube(0.3, 1, 0.3);
    glPopMatrix();

    glColor3f(0.2, 0.7, 0.2);
    glPushMatrix();
        glTranslatef(0, 1.5, 0);
        glutSolidCone(0.8, 1.5, 20, 20);
    glPopMatrix();

    glColor3f(1,1,1);
    glPopMatrix();
}

// ================= PAGAR =================
void fence() {
    glBindTexture(GL_TEXTURE_2D, texWood);
    for (float i = -4; i <= 4; i += 0.5) {
        glPushMatrix();
            glTranslatef(i, 0.3, -4);
            cube(0.1, 0.6, 0.1);
        glPopMatrix();
    }
}

// ================= AYUNAN =================
void swing() {
    glBindTexture(GL_TEXTURE_2D, texWood);

    glPushMatrix(); glTranslatef(3, 1, 0); cube(0.1, 2, 0.1); glPopMatrix();
    glPushMatrix(); glTranslatef(4, 1, 0); cube(0.1, 2, 0.1); glPopMatrix();
    glPushMatrix(); glTranslatef(3.5, 2, 0); cube(1.2, 0.1, 0.1); glPopMatrix();
    glPushMatrix(); glTranslatef(3.5, 0.7, 0); cube(0.6, 0.1, 0.3); glPopMatrix();
}

// ================= TANAH =================
void ground() {
    glBindTexture(GL_TEXTURE_2D, texGrass);
    glPushMatrix();
        glTranslatef(0, -0.01, 0);
        cube(12, 0.02, 12);
    glPopMatrix();
}

// ================= LIGHTING =================
void lighting() {
    GLfloat lightPos[] = {5, 10, 5, 1};
    GLfloat ambient[] = {0.3, 0.3, 0.3, 1};
    GLfloat diffuse[] = {0.8, 0.8, 0.8, 1};
    GLfloat specular[] = {1, 1, 1, 1};

    glLightfv(GL_LIGHT0, GL_POSITION, lightPos);
    glLightfv(GL_LIGHT0, GL_AMBIENT, ambient);
    glLightfv(GL_LIGHT0, GL_DIFFUSE, diffuse);
    glLightfv(GL_LIGHT0, GL_SPECULAR, specular);
}

// ================= DISPLAY =================
void display() {
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    glLoadIdentity();

    float lx = cos(yaw * M_PI / 180);
    float lz = sin(yaw * M_PI / 180);
    float ly = sin(pitch * M_PI / 180);

    gluLookAt(camX, camY, camZ,
              camX + lx, camY + ly, camZ + lz,
              0, 1, 0);

    lighting();
    ground();
    house();
    fence();
    tree(-3, 2);
    tree(2, -3);
    swing();

    glutSwapBuffers();
}

// ================= INPUT =================
void keyboard(unsigned char key, int, int) {
    float rad = yaw * M_PI / 180;
    if (key == 'w') { camX += cos(rad)*speed; camZ += sin(rad)*speed; }
    if (key == 's') { camX -= cos(rad)*speed; camZ -= sin(rad)*speed; }
    if (key == 'a') { camX += sin(rad)*speed; camZ -= cos(rad)*speed; }
    if (key == 'd') { camX -= sin(rad)*speed; camZ += cos(rad)*speed; }
    if (key == 'q') camY += speed;
    if (key == 'e') camY -= speed;
    glutPostRedisplay();
}

void mouse(int button, int state, int x, int y) {
    mouseDown = (state == GLUT_DOWN);
    lastX = x; lastY = y;
}

void motion(int x, int y) {
    if (!mouseDown) return;
    yaw += (x - lastX) * 0.3;
    pitch += (y - lastY) * 0.3;
    lastX = x; lastY = y;
    glutPostRedisplay();
}

// ================= INIT =================
void init() {
    glEnable(GL_DEPTH_TEST);
    glEnable(GL_LIGHTING);
    glEnable(GL_LIGHT0);
    glEnable(GL_TEXTURE_2D);
    glEnable(GL_COLOR_MATERIAL);

    texWall   = loadBMP("wall.bmp");
    texRoof   = loadBMP("roof.bmp");
    texGrass  = loadBMP("grass.bmp");
    texWood   = loadBMP("wood.bmp");
    texWindow = loadBMP("window.bmp");

    glClearColor(0.6, 0.85, 1, 1);
}

// ================= MAIN =================
int main(int argc, char** argv) {
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB | GLUT_DEPTH);
    glutInitWindowSize(900, 700);
    glutCreateWindow("Rumah 3D Realistis");

    init();
    glutDisplayFunc(display);
    glutKeyboardFunc(keyboard);
    glutMouseFunc(mouse);
    glutMotionFunc(motion);

    glutMainLoop();
    return 0;
}


#include <GL/glut.h>
#include <cmath>
#include <cstdlib>
#include <algorithm>
#include <FreeImage.h> 

// AREA PAGAR PEKARANGAN
#define YARD_MIN_X -4.0f
#define YARD_MAX_X  4.0f
#define YARD_MIN_Z -4.0f
#define YARD_MAX_Z  4.0f
#define TREE_BACK_OFFSET  3.0f 
#define GROUND_Y -0.45f

#define YARD_MIN_X -4.0f
#define YARD_MAX_X  4.0f

#define JUMLAH_AWAN 2

// LAMPU TAMAN 
#define MAX_GARDEN_LIGHTS 4
GLenum gardenLights[MAX_GARDEN_LIGHTS] = {
    GL_LIGHT2, GL_LIGHT3, GL_LIGHT4, GL_LIGHT5
};

void drawFrontGate();
void updateGate(int value);
void drawGateHandle(float x, float y, float z);

void drawGrassBlade(float h);
void drawGrassPatch(float x, float z, int count);
void drawOuterYardGrass();

const float BASE_Y     = -0.75f;
const float FLOOR1_H   = 1.6f;
const float FLOOR2_H   = 1.4f;
const float HOUSE_W    = 1.5f;
const float HOUSE_D    = 1.2f;


float cloudX[JUMLAH_AWAN];
float cloudY[JUMLAH_AWAN];
float cloudZ[JUMLAH_AWAN];
float cloudScale[JUMLAH_AWAN];
float cloudSpeed[JUMLAH_AWAN];

float swingAngle = 0.0f;
float swingTime  = 0.0f;
float starTwinkle = 0.0f;
float cloudOffset = 0.0f;
float windmillAngle = 0.0f;
float fountainTime = 0.0f;

float rabbitX[2]   = { -2.0f,  2.0f };
float rabbitZ[2]   = { YARD_MAX_Z + 3.5f, YARD_MAX_Z + 4.0f };

float rabbitDir[2] = {  1.0f, -1.0f };
float rabbitJump[2]= {  0.0f,  0.1f };
bool  rabbitUp[2]  = { true, false };

bool isDay = false;

// PROTOTYPE 
void drawLampGlow(float x, float y, float z);
void drawGardenLamp(float x, float z, int lightID);

// VARIABEL SCALE POHON 
float treeScale = 1.0f;   // scale awal pohon
float scaleStep = 0.1f;   // langkah perubahan scale


// PAGAR DEPAN 
float frontGateOffset = 0.0f;
bool gateOpening = false;
bool gateClosing = false;


// KAMERA
float camX = 4, camY = 3, camZ = 8;
float camSpeed = 0.3f;


void drawMoon(float x, float y, float z) {
    glPushMatrix();

    // Bulan tidak perlu kena lighting langsung
    glDisable(GL_LIGHTING);

    glColor3f(0.95f, 0.95f, 0.9f); // warna bulan

    // posisi bulan
    glTranslatef(x, y, z);

    // gambar bulan
    GLUquadric* quad = gluNewQuadric();
    gluSphere(quad, 0.4f, 32, 32);
    gluDeleteQuadric(quad);

    glEnable(GL_LIGHTING);
    glPopMatrix();
}

void drawSun(float x, float y, float z) {
    glPushMatrix();
    glDisable(GL_LIGHTING);

    glColor3f(1.0f, 0.9f, 0.3f); // kuning matahari
    glTranslatef(x, y, z);

    GLUquadric* quad = gluNewQuadric();
    gluSphere(quad, 0.5f, 32, 32);
    gluDeleteQuadric(quad);

    glEnable(GL_LIGHTING);
    glPopMatrix();
}



void setupMoonLight() {
    glEnable(GL_LIGHT1);

    GLfloat pos[]     = { 2.5f, 4.5f, -6.0f, 1.0f };
    GLfloat diffuse[] = { 0.4f, 0.4f, 0.45f, 1.0f };
    GLfloat ambient[] = { 0.15f, 0.15f, 0.2f, 1.0f };

    glLightfv(GL_LIGHT1, GL_POSITION, pos);
    glLightfv(GL_LIGHT1, GL_DIFFUSE, diffuse);
    glLightfv(GL_LIGHT1, GL_AMBIENT, ambient);
}


void updateLighting() {
    if (isDay) {
        GLfloat ambient[] = { 0.7f, 0.7f, 0.7f, 1.0f };
        GLfloat diffuse[] = { 1.0f, 1.0f, 1.0f, 1.0f };
        GLfloat pos[]     = { 5.0f, 8.0f, 5.0f, 1.0f };

        glLightfv(GL_LIGHT0, GL_AMBIENT, ambient);
        glLightfv(GL_LIGHT0, GL_DIFFUSE, diffuse);
        glLightfv(GL_LIGHT0, GL_POSITION, pos);

        glDisable(GL_LIGHT1); // moon light mati
    } else {
        setupMoonLight();
        glEnable(GL_LIGHT1);
    }
}


// WARNA DAUN ACAK 
void randomLeafColor() {
    float r = 0.1f + (rand() % 30) / 100.0f;
    float g = 0.5f + (rand() % 40) / 100.0f;
    float b = 0.1f + (rand() % 20) / 100.0f;
    glColor3f(r, g, b);
}

// TANAH
void drawGround() {
    glDisable(GL_LIGHTING);
    glColor3f(0.3f, 0.7f, 0.3f);
    glBegin(GL_QUADS);
        glVertex3f(-20, -0.75f, -20);
        glVertex3f( 20, -0.75f, -20);
        glVertex3f( 20, -0.75f,  20);
        glVertex3f(-20, -0.75f,  20);
    glEnd();
    glEnable(GL_LIGHTING);
}


// PAGAR Oleh : Wilyandi Fajri
void drawFencePost3D(float x, float z, float h) {
    float w = 0.08f;

    glBegin(GL_QUADS);
    // depan
    glVertex3f(x - w, BASE_Y, z + w);
    glVertex3f(x + w, BASE_Y, z + w);
    glVertex3f(x + w, BASE_Y + h, z + w);
    glVertex3f(x - w, BASE_Y + h, z + w);

    // belakang
    glVertex3f(x - w, BASE_Y, z - w);
    glVertex3f(x + w, BASE_Y, z - w);
    glVertex3f(x + w, BASE_Y + h, z - w);
    glVertex3f(x - w, BASE_Y + h, z - w);

    // kiri
    glVertex3f(x - w, BASE_Y, z - w);
    glVertex3f(x - w, BASE_Y, z + w);
    glVertex3f(x - w, BASE_Y + h, z + w);
    glVertex3f(x - w, BASE_Y + h, z - w);

    // kanan
    glVertex3f(x + w, BASE_Y, z - w);
    glVertex3f(x + w, BASE_Y, z + w);
    glVertex3f(x + w, BASE_Y + h, z + w);
    glVertex3f(x + w, BASE_Y + h, z - w);
    glEnd();
}


void drawFenceRail3D(float x1, float z1, float x2, float z2, float y) {
    float t = 0.06f;

    glBegin(GL_QUADS);
        glVertex3f(x1, y, z1);
        glVertex3f(x2, y, z2);
        glVertex3f(x2, y + t, z2);
        glVertex3f(x1, y + t, z1);
    glEnd();
}

void drawBigRealisticFence() {
    float fenceH = 1.1f;
    int posts = 28;
 glDisable(GL_LIGHTING);
    glColor3f(0.55f, 0.35f, 0.2f); // kayu realistis

    // BELAKANG
    for (int i = 0; i <= posts; i++) {
        float x = YARD_MIN_X + i * (YARD_MAX_X - YARD_MIN_X) / posts;
        drawFencePost3D(x, YARD_MIN_Z, fenceH);
    }
    drawFenceRail3D(YARD_MIN_X, YARD_MIN_Z, YARD_MAX_X, YARD_MIN_Z, BASE_Y + 0.25f);
    drawFenceRail3D(YARD_MIN_X, YARD_MIN_Z, YARD_MAX_X, YARD_MIN_Z, BASE_Y + fenceH - 0.25f);

    // KIRI 
    for (int i = 0; i <= posts; i++) {
        float z = YARD_MIN_Z + i * (YARD_MAX_Z - YARD_MIN_Z) / posts;
        drawFencePost3D(YARD_MIN_X, z, fenceH);
    }
    drawFenceRail3D(YARD_MIN_X, YARD_MIN_Z, YARD_MIN_X, YARD_MAX_Z, BASE_Y + 0.25f);
    drawFenceRail3D(YARD_MIN_X, YARD_MIN_Z, YARD_MIN_X, YARD_MAX_Z, BASE_Y + fenceH - 0.25f);

    // KANAN 
    for (int i = 0; i <= posts; i++) {
        float z = YARD_MIN_Z + i * (YARD_MAX_Z - YARD_MIN_Z) / posts;
        drawFencePost3D(YARD_MAX_X, z, fenceH);
    }
    drawFenceRail3D(YARD_MAX_X, YARD_MIN_Z, YARD_MAX_X, YARD_MAX_Z, BASE_Y + 0.25f);
    drawFenceRail3D(YARD_MAX_X, YARD_MIN_Z, YARD_MAX_X, YARD_MAX_Z, BASE_Y + fenceH - 0.25f);

    // TIANG POJOK BESAR 
    glColor3f(0.45f, 0.25f, 0.15f);
    drawFencePost3D(YARD_MIN_X, YARD_MIN_Z, fenceH + 0.3f);
    drawFencePost3D(YARD_MIN_X, YARD_MAX_Z, fenceH + 0.3f);
    drawFencePost3D(YARD_MAX_X, YARD_MIN_Z, fenceH + 0.3f);
    drawFencePost3D(YARD_MAX_X, YARD_MAX_Z, fenceH + 0.3f);
}

void drawFrontGate() {
    float fenceH = 1.1f;
    float gateWidth = (YARD_MAX_X - YARD_MIN_X) / 2.0f;

    glColor3f(0.45f, 0.25f, 0.15f);

    // DAUN KIRI 
    glPushMatrix();
    
     glDisable(GL_LIGHTING);
    glTranslatef(-frontGateOffset, 0, 0);

    // GAGANG KIRI
    drawGateHandle(
        -0.15f,
        BASE_Y + 0.6f,
        YARD_MAX_Z + 0.08f
    );

    for (int i = 0; i <= 6; i++) {
        float x = -gateWidth + i * (gateWidth / 6);
        drawFencePost3D(x, YARD_MAX_Z, fenceH);
    }

    drawFenceRail3D(-gateWidth, YARD_MAX_Z, 0.0f, YARD_MAX_Z, BASE_Y + 0.25f);
    drawFenceRail3D(-gateWidth, YARD_MAX_Z, 0.0f, YARD_MAX_Z, BASE_Y + fenceH - 0.25f);

    glPopMatrix();

    //DAUN KANAN 
    glPushMatrix();
    glTranslatef(frontGateOffset, 0, 0);

    // GAGANG KANAN
    drawGateHandle(
        0.15f,
        BASE_Y + 0.6f,
        YARD_MAX_Z + 0.08f
    );

    for (int i = 0; i <= 6; i++) {
        float x = i * (gateWidth / 6);
        drawFencePost3D(x, YARD_MAX_Z, fenceH);
    }

    drawFenceRail3D(0.0f, YARD_MAX_Z, gateWidth, YARD_MAX_Z, BASE_Y + 0.25f);
    drawFenceRail3D(0.0f, YARD_MAX_Z, gateWidth, YARD_MAX_Z, BASE_Y + fenceH - 0.25f);

    glPopMatrix();
}

void updateGate(int value) {
    if (gateOpening && frontGateOffset < 1.2f)
        frontGateOffset += 0.03f;

    if (gateClosing && frontGateOffset > 0.0f)
        frontGateOffset -= 0.03f;

    if (frontGateOffset >= 1.2f) gateOpening = false;
    if (frontGateOffset <= 0.0f) gateClosing = false;

    glutPostRedisplay();
    glutTimerFunc(16, updateGate, 0);
}

void drawGateHandle(float x, float y, float z) {
    glPushMatrix();

    glDisable(GL_LIGHTING); 

    glTranslatef(x, y, z);
    glColor3f(0.55f, 0.35f, 0.2f); // kayu realistis

    // batang gagang
    glPushMatrix();
        glScalef(0.05f, 0.25f, 0.05f);
        glutSolidCube(1);
    glPopMatrix();

    // pegangan
    glPushMatrix();
        glTranslatef(0.0f, 0.15f, 0.05f);
        glScalef(0.12f, 0.05f, 0.05f);
        glutSolidCube(1);
    glPopMatrix();

    glPopMatrix();
}


//  RUMAH Oleh : Nenden Nurdianti
void drawHouseBody() {
    glEnable(GL_LIGHTING);
    glColor3f(1.0f, 0.95f, 0.85f); // putih gading

    // LANTAI 1
    glBegin(GL_QUADS);

    // DEPAN 
    glNormal3f(0, 0, 1);
    glVertex3f(-HOUSE_W, BASE_Y, HOUSE_D);
    glVertex3f( HOUSE_W, BASE_Y, HOUSE_D);
    glVertex3f( HOUSE_W, BASE_Y + FLOOR1_H, HOUSE_D);
    glVertex3f(-HOUSE_W, BASE_Y + FLOOR1_H, HOUSE_D);

    // BELAKANG 
    glNormal3f(0, 0, -1);
    glVertex3f( HOUSE_W, BASE_Y, -HOUSE_D);
    glVertex3f(-HOUSE_W, BASE_Y, -HOUSE_D);
    glVertex3f(-HOUSE_W, BASE_Y + FLOOR1_H, -HOUSE_D);
    glVertex3f( HOUSE_W, BASE_Y + FLOOR1_H, -HOUSE_D);

    // KIRI 
    glNormal3f(-1, 0, 0);
    glVertex3f(-HOUSE_W, BASE_Y, -HOUSE_D);
    glVertex3f(-HOUSE_W, BASE_Y,  HOUSE_D);
    glVertex3f(-HOUSE_W, BASE_Y + FLOOR1_H, HOUSE_D);
    glVertex3f(-HOUSE_W, BASE_Y + FLOOR1_H, -HOUSE_D);

    // KANAN 
    glNormal3f(1, 0, 0);
    glVertex3f( HOUSE_W, BASE_Y,  HOUSE_D);
    glVertex3f( HOUSE_W, BASE_Y, -HOUSE_D);
    glVertex3f( HOUSE_W, BASE_Y + FLOOR1_H, -HOUSE_D);
    glVertex3f( HOUSE_W, BASE_Y + FLOOR1_H, HOUSE_D);

    // LANTAI
    glNormal3f(0, 1, 0);
    glVertex3f(-HOUSE_W, BASE_Y, -HOUSE_D);
    glVertex3f( HOUSE_W, BASE_Y, -HOUSE_D);
    glVertex3f( HOUSE_W, BASE_Y,  HOUSE_D);
    glVertex3f(-HOUSE_W, BASE_Y,  HOUSE_D);

    // PLAFON LANTAI 1 
    glNormal3f(0, -1, 0);
    glVertex3f(-HOUSE_W, BASE_Y + FLOOR1_H,  HOUSE_D);
    glVertex3f( HOUSE_W, BASE_Y + FLOOR1_H,  HOUSE_D);
    glVertex3f( HOUSE_W, BASE_Y + FLOOR1_H, -HOUSE_D);
    glVertex3f(-HOUSE_W, BASE_Y + FLOOR1_H, -HOUSE_D);

    glEnd();

    // LANTAI 2
    float w2 = 1.2f;
    float d2 = 0.9f;
    float y2 = BASE_Y + FLOOR1_H;

    glBegin(GL_QUADS);

    // DEPAN 
    glNormal3f(0, 0, 1);
    glVertex3f(-w2, y2, d2);
    glVertex3f( w2, y2, d2);
    glVertex3f( w2, y2 + FLOOR2_H, d2);
    glVertex3f(-w2, y2 + FLOOR2_H, d2);

    // BELAKANG 
    glNormal3f(0, 0, -1);
    glVertex3f( w2, y2, -d2);
    glVertex3f(-w2, y2, -d2);
    glVertex3f(-w2, y2 + FLOOR2_H, -d2);
    glVertex3f( w2, y2 + FLOOR2_H, -d2);

    // KIRI
    glNormal3f(-1, 0, 0);
    glVertex3f(-w2, y2, -d2);
    glVertex3f(-w2, y2,  d2);
    glVertex3f(-w2, y2 + FLOOR2_H, d2);
    glVertex3f(-w2, y2 + FLOOR2_H, -d2);

    // KANAN 
    glNormal3f(1, 0, 0);
    glVertex3f( w2, y2,  d2);
    glVertex3f( w2, y2, -d2);
    glVertex3f( w2, y2 + FLOOR2_H, -d2);
    glVertex3f( w2, y2 + FLOOR2_H,  d2);

    // PLAFON ATAS 
    glNormal3f(0, 1, 0);
    glVertex3f(-w2, y2 + FLOOR2_H, -d2);
    glVertex3f( w2, y2 + FLOOR2_H, -d2);
    glVertex3f( w2, y2 + FLOOR2_H,  d2);
    glVertex3f(-w2, y2 + FLOOR2_H,  d2);

    glEnd();
}

// TERAS RUMAH 
void drawHousePorch() {
    float porchY = BASE_Y + 0.02f;
    float porchZ = HOUSE_D + 0.55f;

    // LANTAI TERAS 
glDisable(GL_LIGHTING);

float tileSize = 0.25f;
float startX = -1.0f;
float endX   =  1.0f;
float startZ = HOUSE_D;
float endZ   = porchZ;

for (float x = startX; x < endX; x += tileSize) {
    for (float z = startZ; z < endZ; z += tileSize) {

        // variasi warna keramik
        float shade = ((int)((x + z) / tileSize) % 2 == 0)
                      ? 0.78f : 0.72f;

        glColor3f(shade, shade, shade);

        glBegin(GL_QUADS);
            glVertex3f(x,           porchY, z);
            glVertex3f(x+tileSize,  porchY, z);
            glVertex3f(x+tileSize,  porchY, z+tileSize);
            glVertex3f(x,           porchY, z+tileSize);
        glEnd();

        // garis nat (tipis)
        glColor3f(0.55f, 0.35f, 0.2f);
        glBegin(GL_LINE_LOOP);
            glVertex3f(x,           porchY+0.001f, z);
            glVertex3f(x+tileSize,  porchY+0.001f, z);
            glVertex3f(x+tileSize,  porchY+0.001f, z+tileSize);
            glVertex3f(x,           porchY+0.001f, z+tileSize);
        glEnd();
    }
}


    //  ANAK TANGGA 
    glColor3f(0.65f, 0.65f, 0.65f);
    glBegin(GL_QUADS);
        glVertex3f(-0.8f, BASE_Y - 0.15f, porchZ);
        glVertex3f( 0.8f, BASE_Y - 0.15f, porchZ);
        glVertex3f( 0.8f, porchY, porchZ);
        glVertex3f(-0.8f, porchY, porchZ);
    glEnd();

    // TIANG TERAS
    glColor3f(0.55f, 0.35f, 0.2f); // p
    for (int i = -1; i <= 1; i += 2) {
        glPushMatrix();
            glTranslatef(i * 0.75f, BASE_Y + 0.8f, porchZ - 0.1f);
            glScalef(0.1f, 1.6f, 0.1f);
            glutSolidCube(1);
        glPopMatrix();
    }

    // ATAP TERAS
    glColor3f(0.5f, 0.3f, 0.15f); // coklat kayu
    glBegin(GL_QUADS);
        glVertex3f(-1.1f, BASE_Y + 1.6f, HOUSE_D);
        glVertex3f( 1.1f, BASE_Y + 1.6f, HOUSE_D);
        glVertex3f( 1.1f, BASE_Y + 1.6f, porchZ);
        glVertex3f(-1.1f, BASE_Y + 1.6f, porchZ);
    glEnd();

    glDisable(GL_LIGHTING);
}



void drawRealisticDoor(float x1, float x2,
    float y1, float y2) {
    float zFrame  = HOUSE_D + 0.018f;
    float zDoor   = HOUSE_D + 0.015f;
    float zHandle = HOUSE_D + 0.022f;

    float frame = 0.05f;

    // KUSEN
    glColor3f(0.35f, 0.2f, 0.1f);
    glBegin(GL_QUADS);
        // kiri
        glVertex3f(x1, y1, zFrame);
        glVertex3f(x1 + frame, y1, zFrame);
        glVertex3f(x1 + frame, y2, zFrame);
        glVertex3f(x1, y2, zFrame);

        // kanan
        glVertex3f(x2 - frame, y1, zFrame);
        glVertex3f(x2, y1, zFrame);
        glVertex3f(x2, y2, zFrame);
        glVertex3f(x2 - frame, y2, zFrame);

        // atas
        glVertex3f(x1, y2 - frame, zFrame);
        glVertex3f(x2, y2 - frame, zFrame);
        glVertex3f(x2, y2, zFrame);
        glVertex3f(x1, y2, zFrame);
    glEnd();

    //  DAUN PINTU 
    glColor3f(0.45f, 0.25f, 0.1f);
    glBegin(GL_QUADS);
        glVertex3f(x1 + frame, y1, zDoor);
        glVertex3f(x2 - frame, y1, zDoor);
        glVertex3f(x2 - frame, y2 - frame, zDoor);
        glVertex3f(x1 + frame, y2 - frame, zDoor);
    glEnd();

    // PANEL KAYU (GARIS)
    glColor3f(0.35f, 0.2f, 0.1f);
    glLineWidth(2.0f);
    glBegin(GL_LINES);
        for (int i = 1; i <= 3; i++) {
            float x = x1 + frame +
                     i * ((x2 - x1 - 2 * frame) / 4);
            glVertex3f(x, y1, zHandle);
            glVertex3f(x, y2 - frame, zHandle);
        }
    glEnd();

    // GAGANG PINTU
    glColor3f(0.8f, 0.8f, 0.2f); // emas
    float r = 0.025f;
    float cx = x2 - frame - 0.05f;
    float cy = (y1 + y2) / 2;

    glBegin(GL_POLYGON);
        for (int i = 0; i < 360; i++) {
            float a = i * 3.14159f / 180.0f;
            glVertex3f(cx + r * cos(a), cy + r * sin(a), zHandle);
        }
    glEnd();
}


// PINTU
void drawDoor() {
    drawRealisticDoor(-0.3f, 0.3f,
                      BASE_Y,
                      BASE_Y + 1.15f);
}

// PINTU LANTAI 2 
void drawUpperDoor() {
    float y1 = BASE_Y + FLOOR1_H + 0.15f;
    float y2 = y1 + 0.9f;

    drawRealisticDoor(-0.25f, 0.25f, y1, y2);
}

void drawRealisticWindow(float x1, float x2,
                         float y1, float y2) {
    float zFrame = HOUSE_D + 0.018f;
    float zGlass = HOUSE_D + 0.015f;
    float zLine  = HOUSE_D + 0.02f;

    float frame = 0.04f; // tebal kusen

    // KUSEN 
    glColor3f(0.35f, 0.2f, 0.1f); // coklat tua
    glBegin(GL_QUADS);
        // bawah
        glVertex3f(x1, y1, zFrame);
        glVertex3f(x2, y1, zFrame);
        glVertex3f(x2, y1 + frame, zFrame);
        glVertex3f(x1, y1 + frame, zFrame);

        // atas
        glVertex3f(x1, y2 - frame, zFrame);
        glVertex3f(x2, y2 - frame, zFrame);
        glVertex3f(x2, y2, zFrame);
        glVertex3f(x1, y2, zFrame);

        // kiri
        glVertex3f(x1, y1, zFrame);
        glVertex3f(x1 + frame, y1, zFrame);
        glVertex3f(x1 + frame, y2, zFrame);
        glVertex3f(x1, y2, zFrame);

        // kanan
        glVertex3f(x2 - frame, y1, zFrame);
        glVertex3f(x2, y1, zFrame);
        glVertex3f(x2, y2, zFrame);
        glVertex3f(x2 - frame, y2, zFrame);
    glEnd();

    // KACA 
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    glColor4f(0.6f, 0.8f, 1.0f, 0.45f);

    glBegin(GL_QUADS);
        glVertex3f(x1 + frame, y1 + frame, zGlass);
        glVertex3f(x2 - frame, y1 + frame, zGlass);
        glVertex3f(x2 - frame, y2 - frame, zGlass);
        glVertex3f(x1 + frame, y2 - frame, zGlass);
    glEnd();

    glDisable(GL_BLEND);

    //  GARIS PEMBAGI KACA
    glColor3f(0.3f, 0.3f, 0.3f);
    glLineWidth(2.0f);
    glBegin(GL_LINES);
        // vertikal
        glVertex3f((x1 + x2) / 2, y1 + frame, zLine);
        glVertex3f((x1 + x2) / 2, y2 - frame, zLine);

        // horizontal
        glVertex3f(x1 + frame, (y1 + y2) / 2, zLine);
        glVertex3f(x2 - frame, (y1 + y2) / 2, zLine);
    glEnd();
}

//  JENDELA LANTAI 2 
void drawUpperWindows() {
	 glEnable(GL_LIGHTING);
     float y1 = BASE_Y + FLOOR1_H + 0.35f;
    float y2 = y1 + 0.35f;

    drawRealisticWindow(-0.75f, -0.45f, y1, y2);
    drawRealisticWindow( 0.45f,  0.75f, y1, y2);
}

// JENDELA DI BAWAH BALKON 
void drawLowerBalconyWindows() {
	 glEnable(GL_LIGHTING);
     float y1 = BASE_Y + 0.45f;
    float y2 = y1 + 0.4f;

    // kiri
    drawRealisticWindow(-0.95f, -0.55f, y1, y2);

    // kanan
    drawRealisticWindow( 0.55f,  0.95f, y1, y2);
}

//ATAP
void drawRoof() {
	

    float wallTop = BASE_Y + FLOOR1_H + FLOOR2_H;
    float roofHeight = 1.0f;

    float w = 1.55f;   // lebar atap
    float d = 1.25f;   // panjang atap
    float over = 0.15f; // overhang (lis keluar)
    float thickness = 0.06f;

    //  WARNA ATAP
    glColor3f(0.45f, 0.25f, 0.12f);

    // DEPAN 
    glBegin(GL_TRIANGLES);
        glVertex3f(-w - over, wallTop,  d + over);
        glVertex3f( w + over, wallTop,  d + over);
        glVertex3f( 0,        wallTop + roofHeight, 0);
    glEnd();

    // BELAKANG 
    glBegin(GL_TRIANGLES);
        glVertex3f(-w - over, wallTop, -d - over);
        glVertex3f( w + over, wallTop, -d - over);
        glVertex3f( 0,        wallTop + roofHeight, 0);
    glEnd();

    // SISI KIRI 
    glBegin(GL_QUADS);
        glVertex3f(-w - over, wallTop,  d + over);
        glVertex3f(-w - over, wallTop, -d - over);
        glVertex3f( 0,        wallTop + roofHeight, 0);
        glVertex3f( 0,        wallTop + roofHeight, 0);
    glEnd();

    // SISI KANAN 
    glBegin(GL_QUADS);
        glVertex3f( w + over, wallTop,  d + over);
        glVertex3f( w + over, wallTop, -d - over);
        glVertex3f( 0,        wallTop + roofHeight, 0);
        glVertex3f( 0,        wallTop + roofHeight, 0);
    glEnd();

    // BAWAH ATAP (KETEBALAN) 
    glColor3f(0.35f, 0.2f, 0.1f);

    glBegin(GL_QUADS);
        // depan
        glVertex3f(-w - over, wallTop - thickness,  d + over);
        glVertex3f( w + over, wallTop - thickness,  d + over);
        glVertex3f( w + over, wallTop,              d + over);
        glVertex3f(-w - over, wallTop,              d + over);

        // belakang
        glVertex3f(-w - over, wallTop - thickness, -d - over);
        glVertex3f( w + over, wallTop - thickness, -d - over);
        glVertex3f( w + over, wallTop,             -d - over);
        glVertex3f(-w - over, wallTop,             -d - over);
    glEnd();

    // NOK ATAP 
    glColor3f(0.25f, 0.15f, 0.08f);
    glLineWidth(3.0f);

    glBegin(GL_LINES);
        glVertex3f(0, wallTop + roofHeight, -d);
        glVertex3f(0, wallTop + roofHeight,  d);
    glEnd();
}


// POHON (Oleh Muhammad Azriel)


void drawTree(float x, float z, float height) {
    float groundY = -0.75f;

    glPushMatrix();
    glDisable(GL_LIGHTING);
        glTranslatef(x, groundY, z);
        glScalef(treeScale, treeScale, treeScale);

        // Batang
        glColor3f(0.55f, 0.27f, 0.07f);
        glPushMatrix();
            glTranslatef(0, height / 2, 0);
            glScalef(0.3f, height, 0.3f);
            glutSolidCube(1);
        glPopMatrix();

        // Daun
        randomLeafColor();
        glPushMatrix();
            glTranslatef(0, height + 0.3f, 0);
            glutSolidSphere(0.6, 25, 25);
        glPopMatrix();

        randomLeafColor();
        glPushMatrix();
            glTranslatef(0, height + 0.8f, 0);
            glutSolidSphere(0.45, 25, 25);
        glPopMatrix();

        randomLeafColor();
        glPushMatrix();
            glTranslatef(0, height + 1.2f, 0);
            glutSolidSphere(0.3, 25, 25);
        glPopMatrix();

    glPopMatrix();
}


void drawPineTree(float x, float z, float height) {
    float groundY = -0.75f;

    glPushMatrix();
    glDisable(GL_LIGHTING);
        glTranslatef(x, groundY, z);
        glScalef(treeScale, treeScale, treeScale);

        // Batang
        glColor3f(0.45f, 0.25f, 0.1f);
        glPushMatrix();
            glTranslatef(0, height / 2.0f, 0);
            glScalef(0.25f, height, 0.25f);
            glutSolidCube(1);
        glPopMatrix();

        // Kerucut daun
        randomLeafColor();
        glPushMatrix();
            glTranslatef(0, height + 0.0f, 0);
            glRotatef(-90, 1, 0, 0);
            glutSolidCone(1.0f, 1.2f, 30, 30);
        glPopMatrix();

        randomLeafColor();
        glPushMatrix();
            glTranslatef(0, height + 0.8f, 0);
            glRotatef(-90, 1, 0, 0);
            glutSolidCone(0.75f, 1.0f, 30, 30);
        glPopMatrix();

        randomLeafColor();
        glPushMatrix();
            glTranslatef(0, height + 1.4f, 0);
            glRotatef(-90, 1, 0, 0);
            glutSolidCone(0.5f, 0.8f, 30, 30);
        glPopMatrix();

    glPopMatrix();
}

void drawSimpleTree() {
    glPushMatrix();
        glScalef(treeScale, treeScale, treeScale);

        // Batang
        glColor3f(0.4f, 0.25f, 0.1f);
        glBegin(GL_QUADS);
            glVertex3f(-0.1f, 0, 0);
            glVertex3f( 0.1f, 0, 0);
            glVertex3f( 0.1f, 0.8f, 0);
            glVertex3f(-0.1f, 0.8f, 0);
        glEnd();

        // Daun
        glColor3f(0.1f, 0.6f, 0.2f);
        glTranslatef(0, 0.9f, 0);
        glutSolidSphere(0.5f, 20, 20);
    glPopMatrix();
}
void drawRandomTreesOutsideFence() {
    srand(42);

    float baseZ   = YARD_MAX_Z - TREE_BACK_OFFSET - 0.5f; //DIMUNDURKAN
    float spacing = 2.8f;

    // KIRI 
    for (int i = 0; i < 3; i++) {
        float z = baseZ + i * spacing;
        float h = 1.6f + (rand() % 60) / 100.0f;

        drawTree(-6.8f, z, h);
    }

    // KANAN 
    for (int i = 0; i < 3; i++) {
        float z = baseZ + i * spacing;
        float h = 1.6f + (rand() % 60) / 100.0f;

        drawTree(6.8f, z, h);
    }
}


// AYUNAN oleh : Sri Sukma Fitriani

void drawSwing() {
    glPushMatrix();

    // POSISI AYUNAN (HALAMAN DEPAN, JAUH DARI RUMAH)
    glTranslatef(-2.4f, BASE_Y, 2.6f);

    // TIANG
    glColor3f(0.4f, 0.4f, 0.4f);

    glBegin(GL_QUADS);
        // tiang kiri
        glVertex3f(-0.35f, 0, 0);
        glVertex3f(-0.25f, 0, 0);
        glVertex3f(-0.25f, 1.4f, 0);
        glVertex3f(-0.35f, 1.4f, 0);

        // tiang kanan
        glVertex3f(0.25f, 0, 0);
        glVertex3f(0.35f, 0, 0);
        glVertex3f(0.35f, 1.4f, 0);
        glVertex3f(0.25f, 1.4f, 0);
    glEnd();

    // palang atas
    glBegin(GL_QUADS);
        glVertex3f(-0.35f, 1.4f, 0);
        glVertex3f( 0.35f, 1.4f, 0);
        glVertex3f( 0.35f, 1.48f, 0);
        glVertex3f(-0.35f, 1.48f, 0);
    glEnd();

    // AYUNAN BERGERAK
   
    glTranslatef(0.0f, 1.4f, 0.0f);
	glRotatef(swingAngle, 1, 0, 0);
    glTranslatef(0.0f, -1.05f, 0.0f);

    // tali (PANJANG KE BAWAH)
    glColor3f(0.15f, 0.15f, 0.15f);
    glBegin(GL_LINES);
        glVertex3f(-0.10f, 1.05f, 0);
        glVertex3f(-0.10f, 0.25f, 0);

        glVertex3f( 0.10f, 1.05f, 0);
        glVertex3f( 0.10f, 0.25f, 0);
    glEnd();

    // dudukan ayunan (RENDAH)
    glColor3f(0.55f, 0.3f, 0.15f);
    glBegin(GL_QUADS);
        glVertex3f(-0.25f, 0.25f, 0.1f);
        glVertex3f( 0.25f, 0.25f, 0.1f);
        glVertex3f( 0.25f, 0.32f, 0.1f);
        glVertex3f(-0.25f, 0.32f, 0.1f);
    glEnd();

    glPopMatrix();
}

void updateSwing(int value) {
    swingTime += 0.05f;
    swingAngle = sin(swingTime) * 12.0f;
    glutPostRedisplay();
    glutTimerFunc(16, updateSwing, 0);
}


void drawFlower() {
    glPushMatrix();

    // BATANG 
    glColor3f(0.1f, 0.6f, 0.2f);
    glBegin(GL_QUADS);
        glVertex3f(-0.02f, 0.0f, 0);
        glVertex3f( 0.02f, 0.0f, 0);
        glVertex3f( 0.02f, 0.6f, 0);
        glVertex3f(-0.02f, 0.6f, 0);
    glEnd();

    // DAUN KIRI
    glBegin(GL_TRIANGLES);
        glVertex3f(0.0f, 0.3f, 0);
        glVertex3f(-0.25f, 0.25f, 0);
        glVertex3f(-0.1f, 0.35f, 0);
    glEnd();

    // DAUN KANAN 
    glBegin(GL_TRIANGLES);
        glVertex3f(0.0f, 0.35f, 0);
        glVertex3f(0.25f, 0.3f, 0);
        glVertex3f(0.1f, 0.45f, 0);
    glEnd();

    // KELopak 
    glColor3f(0.9f, 0.3f, 0.4f);
    for (int i = 0; i < 8; i++) {
        float angle1 = i * 45.0f * 3.14159f / 180.0f;
        float angle2 = (i + 1) * 45.0f * 3.14159f / 180.0f;

        glBegin(GL_TRIANGLES);
            glVertex3f(0, 0.6f, 0);
            glVertex3f(cos(angle1) * 0.15f, 0.75f, sin(angle1) * 0.15f);
            glVertex3f(cos(angle2) * 0.15f, 0.75f, sin(angle2) * 0.15f);
        glEnd();
    }

    // PUTIK
    glColor3f(1.0f, 0.85f, 0.1f);
    glTranslatef(0.0f, 0.7f, 0.0f);
    glutSolidSphere(0.05f, 16, 16);

    glPopMatrix();
}

void drawFlowers() {
    for (float x = -3.0f; x <= 3.0f; x += 0.6f) {
        glPushMatrix();
             glDisable(GL_LIGHTING);
            glTranslatef(x, BASE_Y, 6.6f);
            drawFlower();
        glPopMatrix();
    }
}

void updateStars(int value) {
    starTwinkle += 0.02f;
    glutPostRedisplay();
    glutTimerFunc(33, updateStars, 0); 
}

void drawStars() {
    glDisable(GL_LIGHTING);
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

    srand(100);

    for (int i = 0; i < 100; i++) {
        float x = -25.0f + (rand() % 500) / 10.0f;
        float y = 6.0f   + (rand() % 80)  / 10.0f; 
        float z = -25.0f + (rand() % 500) / 10.0f;

        float alpha = 0.6f + 0.3f * sin(starTwinkle + i);

        glColor4f(1.0f, 1.0f, 0.9f, alpha);

        glPushMatrix();
            glTranslatef(x, y, z);
            glutSolidSphere(0.05f, 6, 6);
        glPopMatrix();
    }

    glDisable(GL_BLEND);
    glEnable(GL_LIGHTING);
}

void updateCloud(int value) {
    cloudOffset += 0.01f;   // gerak pelan
    if (cloudOffset > 20.0f)
        cloudOffset = -20.0f;

    glutPostRedisplay();
    glutTimerFunc(33, updateCloud, 0);
}

void drawNightCloud(float x, float y, float z, float scale) {
    glDisable(GL_LIGHTING);
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

    glColor4f(0.6f, 0.6f, 0.7f, 0.25f); // abu kebiruan transparan

    glPushMatrix();
        glTranslatef(x + cloudOffset, y, z);
        glScalef(scale, scale * 0.5f, scale);

        // awan dari beberapa bola
        glutSolidSphere(0.8f, 20, 20);
        glTranslatef(0.9f, 0.1f, 0);
        glutSolidSphere(0.6f, 20, 20);
        glTranslatef(-1.8f, -0.1f, 0);
        glutSolidSphere(0.7f, 20, 20);
        
         glutSolidSphere(0.8f, 20, 20);
        glTranslatef(0.9f, 0.1f, 0);
        glutSolidSphere(0.6f, 20, 20);
        glTranslatef(-1.8f, -0.1f, 0);
        glutSolidSphere(0.7f, 20, 20);
    glPopMatrix();

    glDisable(GL_BLEND);
    glEnable(GL_LIGHTING);
}

// LAMPU oleh : Nenden Nurdianti
void drawGardenLamp(float x, float z, GLenum lightID) {
    float baseY = BASE_Y;

    // TIANG 
    glDisable(GL_LIGHTING);
    glColor3f(0.15f, 0.15f, 0.15f); // besi hitam
    glPushMatrix();
        glTranslatef(x, baseY + 0.8f, z);
        glScalef(0.08f, 1.6f, 0.08f);
        glutSolidCube(1);
    glPopMatrix();
	// KAP LAMPU 
	glColor3f(0.9f, 0.9f, 0.7f);
	glPushMatrix();
	    glTranslatef(x, baseY + 1.6f, z);
	    glutSolidSphere(0.18f, 20, 20);
	glPopMatrix();

//  EFEK PENDAR 
drawLampGlow(x, baseY + 1.6f, z);


    // CAHAYA (HANYA MALAM) 
    if (!isDay) {
        glEnable(lightID);

        GLfloat pos[]     = { x, baseY + 1.6f, z, 1.0f };
        GLfloat diffuse[] = { 0.9f, 0.85f, 0.6f, 1.0f };
        GLfloat ambient[] = { 0.1f, 0.1f, 0.05f, 1.0f };

        glLightfv(lightID, GL_POSITION, pos);
        glLightfv(lightID, GL_DIFFUSE, diffuse);
        glLightfv(lightID, GL_AMBIENT, ambient);

        glLightf(lightID, GL_CONSTANT_ATTENUATION, 1.0f);
        glLightf(lightID, GL_LINEAR_ATTENUATION, 0.35f);
        glLightf(lightID, GL_QUADRATIC_ATTENUATION, 0.25f);
    } else {
        glDisable(lightID);
    }

    glEnable(GL_LIGHTING);
}


void drawGardenLamps() {
    // DEPAN PAGAR 
    drawGardenLamp(-5.5f, YARD_MAX_Z + 1.5f, gardenLights[0]);
    drawGardenLamp( 5.5f, YARD_MAX_Z + 1.5f, gardenLights[1]);

    // SAMPING PAGAR
    drawGardenLamp(YARD_MIN_X - 1.5f,  1.5f, gardenLights[2]);
    drawGardenLamp(YARD_MAX_X + 1.5f, -1.5f, gardenLights[3]);
}

void drawLampGlow(float x, float y, float z) {
    if (isDay) return; // hanya malam

    glDisable(GL_LIGHTING);
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

    glPushMatrix();
        glTranslatef(x, y, z);

        // LAYER 1 (terang)
        glColor4f(1.0f, 0.85f, 0.4f, 0.35f);
        glutSolidSphere(0.25f, 20, 20);

        // LAYER 2 (lebih besar & lembut)
        glColor4f(1.0f, 0.75f, 0.3f, 0.18f);
        glutSolidSphere(0.20f, 20, 20);
        // LAYER 3 (paling luar)
        glColor4f(1.0f, 0.7f, 0.2f, 0.08f);
    glPopMatrix();

    glDisable(GL_BLEND);
    glEnable(GL_LIGHTING);
}

void updateWindmill(int value) {
    windmillAngle += 2.5f; // Kecepatan
    if (windmillAngle > 360.0f)
        windmillAngle -= 360.0f;

    glutPostRedisplay();
    glutTimerFunc(16, updateWindmill, 0);
}


void drawDutchBlades() {
    glColor3f(0.85f, 0.85f, 0.85f);

    for (int i = 0; i < 4; i++) {
        glPushMatrix();
            glRotatef(i * 90.0f, 0, 0, 1);

            glBegin(GL_QUADS);
                glVertex3f(0.1f, -0.05f, 0.02f);
                glVertex3f(1.0f, -0.12f, 0.02f);
                glVertex3f(1.0f,  0.12f, 0.02f);
                glVertex3f(0.1f,  0.05f, 0.02f);
            glEnd();
        glPopMatrix();
    }
}

void drawWindmillRoof() {
    glColor3f(0.45f, 0.25f, 0.15f);

    glBegin(GL_TRIANGLES);
        // Depan
        glVertex3f(-1.1f, 0.0f,  1.1f);
        glVertex3f( 1.1f, 0.0f,  1.1f);
        glVertex3f( 0.0f, 1.2f,  0.0f);

        // Belakang
        glVertex3f(-1.1f, 0.0f, -1.1f);
        glVertex3f( 1.1f, 0.0f, -1.1f);
        glVertex3f( 0.0f, 1.2f,  0.0f);

        // Kiri
        glVertex3f(-1.1f, 0.0f, -1.1f);
        glVertex3f(-1.1f, 0.0f,  1.1f);
        glVertex3f( 0.0f, 1.2f,  0.0f);

        // Kanan
        glVertex3f( 1.1f, 0.0f, -1.1f);
        glVertex3f( 1.1f, 0.0f,  1.1f);
        glVertex3f( 0.0f, 1.2f,  0.0f);
    glEnd();
}

void drawDutchWindmill(float x, float z) {
    float towerHeight = 5.0f;

    glPushMatrix();
    glTranslatef(x, BASE_Y, z);  // LANGSUNG DI TANAH

    glDisable(GL_LIGHTING);

    GLUquadric* q = gluNewQuadric();

    // PONDASI BATU 
    glColor3f(0.5f, 0.5f, 0.5f);
    glPushMatrix();
        glTranslatef(0, 0.4f, 0);
        glScalef(2.2f, 0.8f, 2.2f);
        glutSolidCube(1);
    glPopMatrix();

    //  MENARA SILINDER Oleh : Nenden Nurdianti
    glColor3f(0.85f, 0.85f, 0.8f);
    glPushMatrix();
        glTranslatef(0, 0.8f, 0);
        glRotatef(-90, 1, 0, 0);
        gluCylinder(q, 0.9f, 1.0f, towerHeight, 32, 32);
    glPopMatrix();

    // ATAP RUMAH 
    glPushMatrix();
        glTranslatef(0, towerHeight + 0.8f, 0);
         drawWindmillRoof();
    glPopMatrix();

    // KEPALA KINCIR 
    glColor3f(0.3f, 0.3f, 0.3f);
    glPushMatrix();
        glTranslatef(0, towerHeight + 1.4f, 1.2f);
        glutSolidSphere(0.18f, 20, 20);
    glPopMatrix();

    // BALING-BALING 
   glPushMatrix();
        glTranslatef(0, towerHeight + 1.4f, 1.35f);
        glRotatef(windmillAngle, 0, 0, 1);
        drawDutchBlades();
    glPopMatrix();

    gluDeleteQuadric(q);
    glEnable(GL_LIGHTING);
    glPopMatrix();
}

void drawRabbit(int i) {
    glPushMatrix();

    // POSISI DEPAN PAGAR
 glTranslatef(
        rabbitX[i],
        BASE_Y + rabbitJump[i],
        rabbitZ[i]
    );
    // ARAH HADAP
    if (rabbitDir[i] < 0)
        glRotatef(180, 0, 1, 0);

    glScalef(0.4f, 0.4f, 0.4f);
    glDisable(GL_LIGHTING);

    // BADAN
    glColor3f(0.85f, 0.85f, 0.8f);
    glPushMatrix();
        glTranslatef(0, 0.6f, 0);
        glScalef(1.5f, 1.0f, 1.0f);
        glutSolidSphere(0.5, 20, 20);
    glPopMatrix();

    // KEPALA
    glPushMatrix();
        glTranslatef(0.8f, 0.9f, 0);
        glutSolidSphere(0.35, 20, 20);
    glPopMatrix();

    // TELINGA
    glColor3f(0.9f, 0.9f, 0.85f);
    float earZ[2] = {0.15f, -0.15f};
    for (int e = 0; e < 2; e++) {
        glPushMatrix();
            glTranslatef(0.9f, 1.4f, earZ[e]);
            glRotatef(-10, 0, 0, 1);
            glScalef(0.2f, 0.9f, 0.2f);
            glutSolidCube(1);
        glPopMatrix();
    }

    // WAJAH
    glColor3f(0,0,0);
    glPushMatrix();
        glTranslatef(1.05f, 1.0f, 0.12f);
        glutSolidSphere(0.05, 10, 10);
    glPopMatrix();
    glPushMatrix();
        glTranslatef(1.05f, 1.0f, -0.12f);
        glutSolidSphere(0.05, 10, 10);
    glPopMatrix();

    glColor3f(1.0f, 0.6f, 0.6f);
    glPushMatrix();
        glTranslatef(1.15f, 0.9f, 0);
        glutSolidSphere(0.04, 10, 10);
    glPopMatrix();

    // KAKI
    glColor3f(0.8f, 0.8f, 0.75f);
    float legZ[2] = {0.25f, -0.25f};
    for (int l = 0; l < 2; l++) {
        glPushMatrix();
            glTranslatef(-0.2f, 0.2f, legZ[l]);
            glScalef(0.35f, 0.25f, 0.35f);
            glutSolidCube(1);
        glPopMatrix();
    }

    // EKOR
    glColor3f(0.95f, 0.95f, 0.9f);
    glPushMatrix();
        glTranslatef(-0.8f, 0.7f, 0);
        glutSolidSphere(0.15, 12, 12);
    glPopMatrix();

    glEnable(GL_LIGHTING);
    glPopMatrix();
}

void updateRabbit(int value) {
    for (int i = 0; i < 2; i++) {
        rabbitX[i] += 0.02f * rabbitDir[i];

        if (rabbitX[i] > 6.0f)  rabbitDir[i] = -1.0f;
        if (rabbitX[i] < -6.5f) rabbitDir[i] =  1.0f;

        if (rabbitUp[i])
            rabbitJump[i] += 0.01f;
        else
            rabbitJump[i] -= 0.01f;

        if (rabbitJump[i] > 0.15f) rabbitUp[i] = false;
        if (rabbitJump[i] < 0.0f)  rabbitUp[i] = true;
    }

    glutPostRedisplay();
    glutTimerFunc(16, updateRabbit, 0);
}

void drawRainbow(float cx, float cy, float cz, float radius) {
    if (!isDay) return;

    glDisable(GL_LIGHTING);
    glLineWidth(10.0f);

    float colors[7][3] = {
        {1,0,0},{1,0.5,0},{1,1,0},
        {0,1,0},{0,0,1},{0.29,0,0.51},{0.56,0,1}
    };

    for (int i = 0; i < 7; i++) {
        glColor3fv(colors[i]);
        glBegin(GL_LINE_STRIP);

    
        for (int a = 0; a <= 180; a += 2) {
            float rad = a * 3.14159f / 180.0f;
            float r   = radius - i * 0.12f;

            glVertex3f(
                cx + cos(rad) * r,
                cy + sin(rad) * r,
                cz
            );
        }
        glEnd();
    }

    glEnable(GL_LIGHTING);
}

void updateFountain(int value) {
    fountainTime += 0.05f;
    glutPostRedisplay();
    glutTimerFunc(16, updateFountain, 0);
}

void drawFountainWithPool(float x, float z) {
  float baseY = BASE_Y;

    int segments = 64;
    float outerR = 1.3f;
    float innerR = 1.05f;
    float height = 0.4f;

    glDisable(GL_LIGHTING);

    //  DINDING LUAR
    glBegin(GL_QUAD_STRIP);
    for (int i = 0; i <= segments; i++) {
        float a = i * 2.0f * 3.14159f / segments;
        float nx = cos(a);
        float nz = sin(a);

        glNormal3f(nx, 0, nz);

        float shade = 0.65f + 0.08f * sin(i * 0.7f);
        glColor3f(shade, shade * 0.98f, shade * 0.95f);

        glVertex3f(x + nx * outerR, baseY,          z + nz * outerR);
        glVertex3f(x + nx * outerR, baseY + height, z + nz * outerR);
    }
    glEnd();

    // DINDING DALAM
    glBegin(GL_QUAD_STRIP);
    for (int i = 0; i <= segments; i++) {
        float a = i * 2.0f * 3.14159f / segments;
        float nx = cos(a);
        float nz = sin(a);

        glNormal3f(-nx, 0, -nz);

        float shade = 0.55f + 0.06f * cos(i * 0.6f);
        glColor3f(shade, shade * 0.97f, shade * 0.92f);

        glVertex3f(x + nx * innerR, baseY + 0.05f,  z + nz * innerR);
        glVertex3f(x + nx * innerR, baseY + height, z + nz * innerR);
    }
    glEnd();

    // BIBIR ATAS (COKLAT) 
    glBegin(GL_QUAD_STRIP);
    for (int i = 0; i <= segments; i++) {
        float a = i * 2.0f * 3.14159f / segments;
        float nx = cos(a);
        float nz = sin(a);

        glNormal3f(0, 1, 0);

        // warna coklat batu
        glColor3f(0.55f, 0.42f, 0.30f);

        glVertex3f(x + nx * innerR, baseY + height + 0.02f, z + nz * innerR);
        glVertex3f(x + nx * outerR, baseY + height + 0.02f, z + nz * outerR);
    }
    glEnd();

    // DASAR KOLAM 
    glBegin(GL_TRIANGLE_FAN);
        glNormal3f(0, 1, 0);
        glColor3f(0.45f, 0.45f, 0.45f);
        glVertex3f(x, baseY + 0.05f, z);
        for (int i = 0; i <= segments; i++) {
            float a = i * 2.0f * 3.14159f / segments;
            glVertex3f(
                x + cos(a) * innerR,
                baseY + 0.05f,
                z + sin(a) * innerR
            );
        }
    glEnd();

    // AIR KOLAM 
    glDisable(GL_LIGHTING);
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

    glColor4f(0.35f, 0.65f, 0.9f, 0.55f);

    glBegin(GL_TRIANGLE_FAN);
        glVertex3f(x, baseY + 0.28f, z);
        for (int i = 0; i <= segments; i++) {
            float a = i * 2.0f * 3.14159f / segments;
            glVertex3f(
                x + cos(a) * (innerR - 0.05f),
                baseY + 0.28f,
                z + sin(a) * (innerR - 0.05f)
            );
        }
    glEnd();

    // AIR MANCUR KUAT 
    float jetHeight = 1.6f + sin(fountainTime) * 0.25f;

    glColor4f(0.6f, 0.85f, 1.0f, 0.75f);

    glPushMatrix();
        glTranslatef(x, baseY + height + 0.05f, z);
        glRotatef(-90, 1, 0, 0);

        GLUquadric* jet = gluNewQuadric();
        gluCylinder(jet, 0.10f, 0.02f, jetHeight, 16, 1);
        gluDeleteQuadric(jet);
    glPopMatrix();

    // CIPRATAN AIR ATAS 
    for (int i = 0; i < 16; i++) {
        float a = i * 22.5f * 3.14159f / 180.0f;
        glPushMatrix();
            glTranslatef(
                x + cos(a) * 0.9f,
                baseY + height + jetHeight * 0.8f,
                z + sin(a) * 0.9f
            );
            glutSolidSphere(0.06f, 14, 14);
        glPopMatrix();
    }

    glDisable(GL_BLEND);
    glDisable(GL_LIGHTING);
}

void drawGrassBlade(float h) {
    glBegin(GL_TRIANGLES);
        glColor3f(0.1f, 0.6f, 0.1f);
        glVertex3f(0.0f, 0.0f, 0.0f);
        glVertex3f(0.03f, 0.0f, 0.0f);
        glVertex3f(0.015f, h,   0.0f);
    glEnd();
}

void drawGrassPatch(float x, float z, int count) {
    glPushMatrix();
    glTranslatef(x, BASE_Y, z);

    for (int i = 0; i < count; i++) {
        float h = 0.15f + (rand() % 100) / 400.0f;
        float r = rand() % 360;

        glPushMatrix();
            glRotatef(r, 0, 1, 0);
            drawGrassBlade(h);
        glPopMatrix();
    }
    glPopMatrix();
}

void drawOuterYardGrass() {

    // depan pagar
    for (float x = YARD_MIN_X - 2.0f; x <= YARD_MAX_X + 2.0f; x += 0.6f)
        drawGrassPatch(x, YARD_MAX_Z + 0.6f, 6);

    // belakang pagar
    for (float x = YARD_MIN_X - 2.0f; x <= YARD_MAX_X + 2.0f; x += 0.3f)
        drawGrassPatch(x, YARD_MIN_Z - 0.6f, 6);

    // kiri pagar
    for (float z = YARD_MIN_Z; z <= YARD_MAX_Z; z += 0.3f)
        drawGrassPatch(YARD_MIN_X - 0.6f, z, 6);

    // kanan pagar
    for (float z = YARD_MIN_Z; z <= YARD_MAX_Z; z += 0.3f)
        drawGrassPatch(YARD_MAX_X + 0.6f, z, 6);
}

// DISPLAY 
void display() {
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    glLoadIdentity();
    gluLookAt(camX, camY, camZ, 0,0,0, 0,1,0);
    
     if (isDay) {
        // SIANG 
        glClearColor(0.6f, 0.85f, 1.0f, 1.0f); // langit biru
        drawSun(2.5f, 4.5f, -6.0f);
        
        float rainbowRadius  = 5.5f;
		float rainbowCenterY = GROUND_Y;
   		drawRainbow(0.0f, GROUND_Y, -15.0f, 10.0f);


    } else {
        // MALAM 
        glClearColor(0.05f, 0.05f, 0.15f, 1.0f);
        drawMoon(2.5f, 4.5f, -6.0f);
    }
    
    drawGround();
    
    drawBigRealisticFence();
    drawFrontGate();
    drawGardenLamps();

    drawHouseBody();
    drawHousePorch(); 
    drawDoor();
    drawRoof();

	drawUpperDoor();     // pintu atas balkon
	drawUpperWindows();  // jendela lantai 2
	drawLowerBalconyWindows();
	
    drawTree(-3, 2, 1.6f);
    drawTree( 3, 2, 2.2f);
    drawSwing();
    drawFlowers();
    drawFountainWithPool(-4.0f, 9.5f);
    drawFountainWithPool(+4.0f, 9.5f);
    drawRandomTreesOutsideFence();
    
    if (!isDay) {
    drawStars();
    drawNightCloud(-6.0f, 9.0f, -15.0f, 2.5f);
    drawNightCloud( 3.0f, 8.0f, -18.0f, 2.0f);
}

    // Cemara belakang rumah
	drawPineTree(-1.5f, -4.0f, 2.8f);
	drawPineTree( 1.5f, -4.5f, 3.2f);
	
	// KINCIR DI LUAR PAGAR 
	drawDutchWindmill(-8.0f, -1.5f);  // kiri pekarangan
	drawDutchWindmill( 8.0f, -3.0f);  // kanan belakang
	
	// KELINCI 
	drawRabbit(0);
	drawRabbit(1);	
	
	drawOuterYardGrass();

    glutSwapBuffers();
}

// INPUT 
void keyboard(unsigned char key, int, int) {
    if(key=='w') camZ -= camSpeed;
    if(key=='s') camZ += camSpeed;
    if(key=='a') camX -= camSpeed;
    if(key=='d') camX += camSpeed;
    if(key=='q') camY += camSpeed;
    if(key=='e') camY -= camSpeed;

    if(key=='n') {      // MALAM
        isDay = false;
        updateLighting();
    }

    if(key=='m') {      // SIANG
        isDay = true;
        updateLighting();
    }
    
    
	if (key == 'o') {   // buka
    gateOpening = true;
    gateClosing = false;
}

if (key == 'c') {   // tutup
    gateClosing = true;
    gateOpening = false;
}

// KONTROL UKURAN POHON
if(key == 'b') {
    treeScale += scaleStep;
    if(treeScale > 3.0f) treeScale = 3.0f;
}
if(key == 'k') {
    treeScale -= scaleStep;
    if(treeScale < 0.2f) treeScale = 0.2f;
}

    if(key==27) exit(0);
    glutPostRedisplay();
}

// RESHAPE 
void reshape(int w, int h) {
    glViewport(0,0,w,h);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluPerspective(45, (float)w/h, 1, 100);
    glMatrixMode(GL_MODELVIEW);
}

// INIT 
void init() {
   glEnable(GL_DEPTH_TEST);
   

    glEnable(GL_LIGHTING);
    glEnable(GL_LIGHT0);
    glEnable(GL_COLOR_MATERIAL);

	glCullFace(GL_BACK);
	glFrontFace(GL_CCW);
	
    GLfloat ambient[] = { 0.5f, 0.5f, 0.5f, 1.0f };
    GLfloat diffuse[] = { 1.0f, 1.0f, 1.0f, 1.0f };
    GLfloat pos[]     = { 3.0f, 5.0f, 5.0f, 1.0f };

    glLightfv(GL_LIGHT0, GL_AMBIENT, ambient);
    glLightfv(GL_LIGHT0, GL_DIFFUSE, diffuse);
    glLightfv(GL_LIGHT0, GL_POSITION, pos);

    glEnable(GL_COLOR_MATERIAL);
    glColorMaterial(GL_FRONT, GL_AMBIENT_AND_DIFFUSE);
    
    setupMoonLight();

}


// MAIN 
int main(int argc, char** argv) {
	glEnable(GL_DEPTH_TEST);
    glDepthFunc(GL_LEQUAL);
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB | GLUT_DEPTH);
    glutInitWindowSize(800,600);
    glutCreateWindow("TB Prak Grafkom Kelompok 1");

    init();
    glutDisplayFunc(display);
    glutKeyboardFunc(keyboard);
    glutReshapeFunc(reshape);
    glutTimerFunc(33, updateStars, 0);
    glutTimerFunc(33, updateCloud, 0);
    glutTimerFunc(16, updateSwing, 0);
    glutTimerFunc(16, updateGate, 0);
    glutTimerFunc(16, updateWindmill, 0);
    glutTimerFunc(16, updateRabbit, 0);
    glutTimerFunc(16, updateFountain, 0);
  
    glutMainLoop();
    return 0;
}

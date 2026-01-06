#include <GL/glut.h>
#include <cmath>
#include <cstdlib>
#include <algorithm>
#define STB_IMAGE_IMPLEMENTATION
#include <FreeImage.h> 

// AREA PAGAR PEKARANGAN
#define YARD_MIN_X -4.0f
#define YARD_MAX_X  4.0f
#define YARD_MIN_Z -4.0f
#define YARD_MAX_Z  4.0f

const float BASE_Y     = -0.75f;
const float FLOOR1_H   = 1.6f;
const float FLOOR2_H   = 1.4f;
const float HOUSE_W    = 1.5f;
const float HOUSE_D    = 1.2f;

#define JUMLAH_AWAN 15

float cloudX[JUMLAH_AWAN];
float cloudY[JUMLAH_AWAN];
float cloudZ[JUMLAH_AWAN];
float cloudScale[JUMLAH_AWAN];
float cloudSpeed[JUMLAH_AWAN];

float swingAngle = 0.0f;
float swingTime  = 0.0f;
float starTwinkle = 0.0f;
float cloudOffset = 0.0f;


// ================= KAMERA =================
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


void setupMoonLight() {
    glEnable(GL_LIGHT1);

    GLfloat pos[]     = { 2.5f, 4.5f, -6.0f, 1.0f };
    GLfloat diffuse[] = { 0.4f, 0.4f, 0.45f, 1.0f };
    GLfloat ambient[] = { 0.15f, 0.15f, 0.2f, 1.0f };

    glLightfv(GL_LIGHT1, GL_POSITION, pos);
    glLightfv(GL_LIGHT1, GL_DIFFUSE, diffuse);
    glLightfv(GL_LIGHT1, GL_AMBIENT, ambient);
}


// ================= WARNA DAUN ACAK =================
void randomLeafColor() {
    float r = 0.1f + (rand() % 30) / 100.0f;
    float g = 0.5f + (rand() % 40) / 100.0f;
    float b = 0.1f + (rand() % 20) / 100.0f;
    glColor3f(r, g, b);
}

// ================= TANAH =================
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

    glColor3f(0.55f, 0.35f, 0.2f); // kayu realistis

    // ================= DEPAN =================
    for (int i = 0; i <= posts; i++) {
        float x = YARD_MIN_X + i * (YARD_MAX_X - YARD_MIN_X) / posts;
        drawFencePost3D(x, YARD_MAX_Z, fenceH);
    }
    drawFenceRail3D(YARD_MIN_X, YARD_MAX_Z, YARD_MAX_X, YARD_MAX_Z, BASE_Y + 0.25f);
    drawFenceRail3D(YARD_MIN_X, YARD_MAX_Z, YARD_MAX_X, YARD_MAX_Z, BASE_Y + fenceH - 0.25f);

    // ================= BELAKANG =================
    for (int i = 0; i <= posts; i++) {
        float x = YARD_MIN_X + i * (YARD_MAX_X - YARD_MIN_X) / posts;
        drawFencePost3D(x, YARD_MIN_Z, fenceH);
    }
    drawFenceRail3D(YARD_MIN_X, YARD_MIN_Z, YARD_MAX_X, YARD_MIN_Z, BASE_Y + 0.25f);
    drawFenceRail3D(YARD_MIN_X, YARD_MIN_Z, YARD_MAX_X, YARD_MIN_Z, BASE_Y + fenceH - 0.25f);

    // ================= KIRI =================
    for (int i = 0; i <= posts; i++) {
        float z = YARD_MIN_Z + i * (YARD_MAX_Z - YARD_MIN_Z) / posts;
        drawFencePost3D(YARD_MIN_X, z, fenceH);
    }
    drawFenceRail3D(YARD_MIN_X, YARD_MIN_Z, YARD_MIN_X, YARD_MAX_Z, BASE_Y + 0.25f);
    drawFenceRail3D(YARD_MIN_X, YARD_MIN_Z, YARD_MIN_X, YARD_MAX_Z, BASE_Y + fenceH - 0.25f);

    // ================= KANAN =================
    for (int i = 0; i <= posts; i++) {
        float z = YARD_MIN_Z + i * (YARD_MAX_Z - YARD_MIN_Z) / posts;
        drawFencePost3D(YARD_MAX_X, z, fenceH);
    }
    drawFenceRail3D(YARD_MAX_X, YARD_MIN_Z, YARD_MAX_X, YARD_MAX_Z, BASE_Y + 0.25f);
    drawFenceRail3D(YARD_MAX_X, YARD_MIN_Z, YARD_MAX_X, YARD_MAX_Z, BASE_Y + fenceH - 0.25f);

    // ================= TIANG POJOK BESAR =================
    glColor3f(0.45f, 0.25f, 0.15f);
    drawFencePost3D(YARD_MIN_X, YARD_MIN_Z, fenceH + 0.3f);
    drawFencePost3D(YARD_MIN_X, YARD_MAX_Z, fenceH + 0.3f);
    drawFencePost3D(YARD_MAX_X, YARD_MIN_Z, fenceH + 0.3f);
    drawFencePost3D(YARD_MAX_X, YARD_MAX_Z, fenceH + 0.3f);
}




// ================= RUMAH =================
void drawHouseBody() {
    glDisable(GL_TEXTURE_2D);
    glColor3f(1.0f, 0.95f, 0.85f); // putih gading

    // ===== LANTAI 1 =====
    glBegin(GL_QUADS);
    // depan
    glVertex3f(-HOUSE_W, BASE_Y,  HOUSE_D);
    glVertex3f( HOUSE_W, BASE_Y,  HOUSE_D);
    glVertex3f( HOUSE_W, BASE_Y + FLOOR1_H, HOUSE_D);
    glVertex3f(-HOUSE_W, BASE_Y + FLOOR1_H, HOUSE_D);

    // belakang
    glVertex3f(-HOUSE_W, BASE_Y, -HOUSE_D);
    glVertex3f( HOUSE_W, BASE_Y, -HOUSE_D);
    glVertex3f( HOUSE_W, BASE_Y + FLOOR1_H, -HOUSE_D);
    glVertex3f(-HOUSE_W, BASE_Y + FLOOR1_H, -HOUSE_D);

    // kiri
    glVertex3f(-HOUSE_W, BASE_Y, -HOUSE_D);
    glVertex3f(-HOUSE_W, BASE_Y,  HOUSE_D);
    glVertex3f(-HOUSE_W, BASE_Y + FLOOR1_H, HOUSE_D);
    glVertex3f(-HOUSE_W, BASE_Y + FLOOR1_H, -HOUSE_D);

    // kanan
    glVertex3f( HOUSE_W, BASE_Y, -HOUSE_D);
    glVertex3f( HOUSE_W, BASE_Y,  HOUSE_D);
    glVertex3f( HOUSE_W, BASE_Y + FLOOR1_H, HOUSE_D);
    glVertex3f( HOUSE_W, BASE_Y + FLOOR1_H, -HOUSE_D);
    glEnd();

    // ===== LANTAI 2 (LEBIH KECIL) =====
    float w2 = 1.2f;
    float d2 = 0.9f;
    float y2 = BASE_Y + FLOOR1_H;

    glBegin(GL_QUADS);
    // depan
    glVertex3f(-w2, y2,  d2);
    glVertex3f( w2, y2,  d2);
    glVertex3f( w2, y2 + FLOOR2_H, d2);
    glVertex3f(-w2, y2 + FLOOR2_H, d2);

    // belakang
    glVertex3f(-w2, y2, -d2);
    glVertex3f( w2, y2, -d2);
    glVertex3f( w2, y2 + FLOOR2_H, -d2);
    glVertex3f(-w2, y2 + FLOOR2_H, -d2);

    // kiri
    glVertex3f(-w2, y2, -d2);
    glVertex3f(-w2, y2,  d2);
    glVertex3f(-w2, y2 + FLOOR2_H, d2);
    glVertex3f(-w2, y2 + FLOOR2_H, -d2);

    // kanan
    glVertex3f( w2, y2, -d2);
    glVertex3f( w2, y2,  d2);
    glVertex3f( w2, y2 + FLOOR2_H, d2);
    glVertex3f( w2, y2 + FLOOR2_H, -d2);
    glEnd();
}

void drawBalcony() {
    glDisable(GL_TEXTURE_2D);

    float y = BASE_Y + FLOOR1_H + 0.05f;
    float z = HOUSE_D + 0.02f; // ?? keluar dari dinding

    glColor3f(0.7f, 0.7f, 0.7f);
    glBegin(GL_QUADS);
        glVertex3f(-0.9f, y, z);
        glVertex3f( 0.9f, y, z);
        glVertex3f( 0.9f, y, z - 0.35f);
        glVertex3f(-0.9f, y, z - 0.35f);
    glEnd();

    // pagar
    glColor3f(0.4f, 0.25f, 0.1f);
    glBegin(GL_QUADS);
        glVertex3f(-0.9f, y, z);
        glVertex3f( 0.9f, y, z);
        glVertex3f( 0.9f, y + 0.4f, z);
        glVertex3f(-0.9f, y + 0.4f, z);
    glEnd();
}


void drawRealisticDoor(float x1, float x2,
                       float y1, float y2) {
    float zFrame  = HOUSE_D + 0.018f;
    float zDoor   = HOUSE_D + 0.015f;
    float zHandle = HOUSE_D + 0.022f;

    float frame = 0.05f;

    // ===== KUSEN =====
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

    // ===== DAUN PINTU =====
    glColor3f(0.45f, 0.25f, 0.1f);
    glBegin(GL_QUADS);
        glVertex3f(x1 + frame, y1, zDoor);
        glVertex3f(x2 - frame, y1, zDoor);
        glVertex3f(x2 - frame, y2 - frame, zDoor);
        glVertex3f(x1 + frame, y2 - frame, zDoor);
    glEnd();

    // ===== PANEL KAYU (GARIS) =====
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

    // ===== GAGANG PINTU =====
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


// ================= PINTU =================
void drawDoor() {
    drawRealisticDoor(-0.3f, 0.3f,
                      BASE_Y,
                      BASE_Y + 1.15f);
}

// ================= PINTU LANTAI 2 =================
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

    // ===== KUSEN =====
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

    // ===== KACA =====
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

    // ===== GARIS PEMBAGI KACA =====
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

// ================= JENDELA LANTAI 2 =================
void drawUpperWindows() {
     float y1 = BASE_Y + FLOOR1_H + 0.35f;
    float y2 = y1 + 0.35f;

    drawRealisticWindow(-0.75f, -0.45f, y1, y2);
    drawRealisticWindow( 0.45f,  0.75f, y1, y2);
}

// ================= JENDELA DI BAWAH BALKON =================
void drawLowerBalconyWindows() {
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

    // ================= WARNA ATAP =================
    glColor3f(0.45f, 0.25f, 0.12f);

    // ===== DEPAN =====
    glBegin(GL_TRIANGLES);
        glVertex3f(-w - over, wallTop,  d + over);
        glVertex3f( w + over, wallTop,  d + over);
        glVertex3f( 0,        wallTop + roofHeight, 0);
    glEnd();

    // ===== BELAKANG =====
    glBegin(GL_TRIANGLES);
        glVertex3f(-w - over, wallTop, -d - over);
        glVertex3f( w + over, wallTop, -d - over);
        glVertex3f( 0,        wallTop + roofHeight, 0);
    glEnd();

    // ===== SISI KIRI =====
    glBegin(GL_QUADS);
        glVertex3f(-w - over, wallTop,  d + over);
        glVertex3f(-w - over, wallTop, -d - over);
        glVertex3f( 0,        wallTop + roofHeight, 0);
        glVertex3f( 0,        wallTop + roofHeight, 0);
    glEnd();

    // ===== SISI KANAN =====
    glBegin(GL_QUADS);
        glVertex3f( w + over, wallTop,  d + over);
        glVertex3f( w + over, wallTop, -d - over);
        glVertex3f( 0,        wallTop + roofHeight, 0);
        glVertex3f( 0,        wallTop + roofHeight, 0);
    glEnd();

    // ================= BAWAH ATAP (KETEBALAN) =================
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

    // ================= NOK ATAP =================
    glColor3f(0.25f, 0.15f, 0.08f);
    glLineWidth(3.0f);

    glBegin(GL_LINES);
        glVertex3f(0, wallTop + roofHeight, -d);
        glVertex3f(0, wallTop + roofHeight,  d);
    glEnd();
}



// ================= POHON =================
void drawTree(float x, float z, float height) {
    float groundY = -0.75f;

    glColor3f(0.55f,0.27f,0.07f);
    glPushMatrix();
        glTranslatef(x, groundY + height/2, z);
        glScalef(0.3f, height, 0.3f);
        glutSolidCube(1);
    glPopMatrix();

    randomLeafColor();
    glPushMatrix();
        glTranslatef(x, groundY + height + 0.3f, z);
        glutSolidSphere(0.6, 25, 25);
    glPopMatrix();

    randomLeafColor();
    glPushMatrix();
        glTranslatef(x, groundY + height + 0.8f, z);
        glutSolidSphere(0.45, 25, 25);
    glPopMatrix();

    randomLeafColor();
    glPushMatrix();
        glTranslatef(x, groundY + height + 1.2f, z);
        glutSolidSphere(0.3, 25, 25);
    glPopMatrix();
    
    
}

void drawPineTree(float x, float z, float height) {
    float groundY = -0.75f;

    // ===== BATANG =====
    float trunkHeight = height;
    glColor3f(0.45f, 0.25f, 0.1f);
    glPushMatrix();
        glTranslatef(x, groundY + trunkHeight / 2.0f, z);
        glScalef(0.25f, trunkHeight, 0.25f);
        glutSolidCube(1);
    glPopMatrix();

    // ===== DAUN CEMARA (KERUCUT) =====
    // Kerucut 1 (paling bawah)
    randomLeafColor();
    glPushMatrix();
        glTranslatef(x,
                     groundY + trunkHeight + 0.0f, // TEPAT DI ATAS BATANG
                     z);
        glRotatef(-90, 1, 0, 0);
        glutSolidCone(1.0f, 1.2f, 30, 30);
    glPopMatrix();

    // Kerucut 2
    randomLeafColor();
    glPushMatrix();
        glTranslatef(x,
                     groundY + trunkHeight + 0.8f,
                     z);
        glRotatef(-90, 1, 0, 0);
        glutSolidCone(0.75f, 1.0f, 30, 30);
    glPopMatrix();

    // Kerucut 3 (puncak)
    randomLeafColor();
    glPushMatrix();
        glTranslatef(x,
                     groundY + trunkHeight + 1.4f,
                     z);
        glRotatef(-90, 1, 0, 0);
        glutSolidCone(0.5f, 0.8f, 30, 30);
    glPopMatrix();
}
void drawTree() {
    glPushMatrix();

    // batang
    glColor3f(0.4f, 0.25f, 0.1f);
    glBegin(GL_QUADS);
        glVertex3f(-0.1f, 0, 0);
        glVertex3f( 0.1f, 0, 0);
        glVertex3f( 0.1f, 0.8f, 0);
        glVertex3f(-0.1f, 0.8f, 0);
    glEnd();

    // daun
    glColor3f(0.1f, 0.6f, 0.2f);
    glTranslatef(0, 0.9f, 0);
    glutSolidSphere(0.5f, 20, 20);

    glPopMatrix();
}

void drawRandomTreesOutsideFence() {
    srand(42); // posisi konsisten

    

    // ================= SAMPING KIRI =================
    for (int i = 0; i < 3; i++) {
        float z = 2.0f + i * 1.8f;

        glPushMatrix();
            glTranslatef(-6.5f, BASE_Y, z); // ?? lebih jauh dari pagar
            glScalef(1.5f, 1.5f, 1.5f);
            drawTree();
        glPopMatrix();
    }

    // ================= SAMPING KANAN =================
    for (int i = 0; i < 3; i++) {
        float z = 2.0f + i * 1.8f;

        glPushMatrix();
            glTranslatef(6.5f, BASE_Y, z); // ?? lebih jauh dari pagar
            glScalef(1.5f, 1.5f, 1.5f);
            drawTree();
        glPopMatrix();
    }
}



void drawSwing() {
    glPushMatrix();

    // POSISI AYUNAN (HALAMAN DEPAN, JAUH DARI RUMAH)
    glTranslatef(-2.4f, BASE_Y, 2.6f);

    // ================= TIANG =================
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

    // ================= AYUNAN BERGERAK =================
    // titik putar TETAP RENDAH
    glTranslatef(0.0f, 1.4f, 0.0f);
    glRotatef(swingAngle, 0, 0, 1);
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

    // HITUNG SUDUT AYUNAN DI SINI
    swingAngle = sin(swingTime) * 12.0f;

    glutPostRedisplay();
    glutTimerFunc(16, updateSwing, 0);
}

void drawFlower() {
    glPushMatrix();

    // ================= BATANG =================
    glColor3f(0.1f, 0.6f, 0.2f);
    glBegin(GL_QUADS);
        glVertex3f(-0.02f, 0.0f, 0);
        glVertex3f( 0.02f, 0.0f, 0);
        glVertex3f( 0.02f, 0.6f, 0);
        glVertex3f(-0.02f, 0.6f, 0);
    glEnd();

    // ================= DAUN KIRI =================
    glBegin(GL_TRIANGLES);
        glVertex3f(0.0f, 0.3f, 0);
        glVertex3f(-0.25f, 0.25f, 0);
        glVertex3f(-0.1f, 0.35f, 0);
    glEnd();

    // ================= DAUN KANAN =================
    glBegin(GL_TRIANGLES);
        glVertex3f(0.0f, 0.35f, 0);
        glVertex3f(0.25f, 0.3f, 0);
        glVertex3f(0.1f, 0.45f, 0);
    glEnd();

    // ================= KELopak =================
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

    // ================= PUTIK =================
    glColor3f(1.0f, 0.85f, 0.1f);
    glTranslatef(0.0f, 0.7f, 0.0f);
    glutSolidSphere(0.05f, 16, 16);

    glPopMatrix();
}

void drawFlowers() {
    for (float x = -3.0f; x <= 3.0f; x += 0.6f) {
        glPushMatrix();
            // ?? BUNGA DI LUAR PAGAR
            glTranslatef(x, BASE_Y, 6.6f);
            drawFlower();
        glPopMatrix();
    }
}

void updateStars(int value) {
    starTwinkle += 0.02f;
    glutPostRedisplay();
    glutTimerFunc(33, updateStars, 0); // ~30 FPS
}

void drawStars() {
    glDisable(GL_LIGHTING);
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

    srand(100);

    for (int i = 0; i < 100; i++) {
        float x = -25.0f + (rand() % 500) / 10.0f;
        float y = 6.0f   + (rand() % 80)  / 10.0f; // ? lebih rendah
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


// ================= DISPLAY =================
void display() {
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    glLoadIdentity();
    gluLookAt(camX, camY, camZ, 0,0,0, 0,1,0);
	drawMoon(2.5f, 4.5f, -6.0f); 
    drawGround();
    drawBigRealisticFence();
    drawHouseBody();
    drawDoor();
  
    drawRoof();

drawUpperDoor();     // pintu atas balkon
drawUpperWindows();  // jendela lantai 2
drawLowerBalconyWindows();
    drawTree(-3, 2, 1.6f);
    drawTree( 3, 2, 2.2f);
    drawSwing();
    drawFlowers();
    drawRandomTreesOutsideFence();
      glDisable(GL_LIGHTING);
    glColor3f(0.05f, 0.05f, 0.15f); // biru langit malam
    glEnable(GL_LIGHTING);
    drawStars();
    drawNightCloud(-6.0f, 9.0f, -15.0f, 2.5f);
drawNightCloud( 3.0f, 8.0f, -18.0f, 2.0f);
    // Cemara belakang rumah
drawPineTree(-1.5f, -4.0f, 2.8f);
drawPineTree( 1.5f, -4.5f, 3.2f);

    glutSwapBuffers();
}

// ================= INPUT =================
void keyboard(unsigned char key, int, int) {
    if(key=='w') camZ -= camSpeed;
    if(key=='s') camZ += camSpeed;
    if(key=='a') camX -= camSpeed;
    if(key=='d') camX += camSpeed;
    if(key=='q') camY += camSpeed;
    if(key=='e') camY -= camSpeed;
    if(key==27) exit(0);
    glutPostRedisplay();
}

// ================= RESHAPE =================
void reshape(int w, int h) {
    glViewport(0,0,w,h);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluPerspective(45, (float)w/h, 1, 100);
    glMatrixMode(GL_MODELVIEW);
}

// ================= INIT =================
void init() {
   glEnable(GL_DEPTH_TEST);
   

//    glClearColor(
//        0.6f,  // merah
//        0.85f, // hijau
//        1.0f,  // biru
//        1.0f
//    );  

    // lighting (punyamu)
    glEnable(GL_LIGHTING);
    glEnable(GL_LIGHT0);
    glEnable(GL_COLOR_MATERIAL);

    glEnable(GL_LIGHTING);
    glEnable(GL_LIGHT0);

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

// ================= MAIN =================
int main(int argc, char** argv) {
	glEnable(GL_DEPTH_TEST);
    glDepthFunc(GL_LEQUAL);
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB | GLUT_DEPTH);
    glutInitWindowSize(800,600);
    glutCreateWindow("Rumah 3D Lengkap");

    init();
    glutDisplayFunc(display);
    glutKeyboardFunc(keyboard);
    glutReshapeFunc(reshape);
    glutTimerFunc(33, updateStars, 0);
    glutTimerFunc(33, updateCloud, 0);

    glutMainLoop();
    return 0;
}


#define _USE_MATH_DEFINES
#include <GL/glut.h>
#include <ctime>
#include <cstdlib>
#include <vector>
#include <string>
#include <iostream>
#include <cmath>
#include <algorithm>

//230411100013 IRNA KHALDA LUQYANA
//230411100063 NABILA DHARIFAH
//230411100094 SILVIA RENATA SUWANDI
//230411100136 ABDUL MALIK ADZ-DZIKRI
//230411100154 ALI RIDWAN NURHASAN
//230411100204 NAJMA BASMA MAULIDA

const int ROWS = 14;
const int COLS = 6;
const int CELL_SIZE = 60;
const int MAX_CELL = ROWS * COLS;
const int TOTAL_TILES = MAX_CELL; // Alias for ROWS * COLS

// --- PENTING: Pindahkan deklarasi BOARD_WIDTH dan BOARD_HEIGHT ke sini ---
const float BOARD_WIDTH = COLS * CELL_SIZE;  // <--- DEKLARASIKAN DI SINI
const float BOARD_HEIGHT = ROWS * CELL_SIZE; // <--- DEKLARASIKAN DI SINI
// ---------------------------------------------------------------------

// Total tiles and number of players
const int numPlayers = 2;

// Player variables
int playerTurn = 0;
int playerPos[numPlayers] = {0};
int diceRoll = 0;
int winner = -1;
bool gameWon = false;

// Ladders (start -> end)
std::vector<int> laddersStart = {2, 73, 17};
std::vector<int> laddersEnd    = {26, 77, 47};

// Snakes (start -> end)
std::vector<int> snakesStart = {15, 66, 81};
std::vector<int> snakesEnd    = {5, 45, 60};

// Display modes
// 0 = 2D Ortho, 1 = Isometric (Rotatable/Zoomable), 2 = Walkthrough
int cameraMode = 0;
bool useCenterCamera = false; // true = static camera, false = rotatable/zoomable camera

// Variabel untuk objek observer (marker) - ini yang digerakkan WASD dan terlihat
float observerX = BOARD_WIDTH / 2.0f;
float observerY = BOARD_HEIGHT / 2.0f;
float observerZ = 30.0f; // Ketinggian objek observer
float observerYaw = 0.0f;    // Yaw untuk objek observer (mungkin tidak perlu jika hanya bola/kerucut)
float observerPitch = 0.0f; // Pitch untuk objek observer (mungkin tidak perlu)


// Variabel untuk kamera walkthrough (INI YANG BARU UNTUK POSISI MATA KAMERA)
float walkthroughCamX = 0.0f;
float walkthroughCamY = 0.0f;
float walkthroughCamZ = 0.0f;
float walkthroughCamYaw = 0.0f;  // Yaw untuk arah pandang kamera walkthrough
float walkthroughCamPitch = 0.0f; // Pitch untuk arah pandang kamera walkthrough


const float OBSERVER_RADIUS_3D = 8.0f; // Radius bola observer 3D
const float OBSERVER_RADIUS_2D = 6.0f; // Radius lingkaran observer 2D

// Camera distance from the center of the board (for rotatable/zoomable 3D mode)
float cameraDistanceZ = 500.0f; // Initial distance to see the whole board

// Variables for shifting the observer (marker)
float geser_observer_X = 0.1f; // Ini mungkin tidak lagi relevan jika WASD langsung memindahkan observerX/Y
float geser_observer_Y = 0.1f; // Ini mungkin tidak lagi relevan jika WASD langsung memindahkan observerX/Y

// Observer (marker) boundary variables
const float batas_observer_kiri = 0.0f;
const float batas_observer_kanan = COLS * CELL_SIZE;
const float batas_observer_bawah = 0.0f;
const float batas_observer_atas = ROWS * CELL_SIZE;

// Fixed camera (looking at the center of the board)
float centerCamX = 0.0f;
float centerCamY = 0.0f;
float centerCamZ = 300.0f;

// Camera rotation (used in isometric mode, when useCenterCamera is false)
float rotateX = 75.0f; // More upright view
float rotateY = 0.0f;

// Untuk rotasi observer dengan mouse
float observerRotateX = 0.0f;
float observerRotateY = 0.0f;
float observerRotateZ = 0.0f;

// Untuk interaksi mouse
int lastMouseX, lastMouseY;
bool rotatingObserverWithMouse = false; // TRUE jika mouse tengah ditekan
int rotationControlMode = 0;           // 0=otomatis (animasi), 1=mouse drag, 2=stop

// Untuk animasi rotasi otomatis (sekarang kembali ke atas-bawah/sumbu X)
bool observerAutoRotateX = false;     // Mengontrol rotasi otomatis di sumbu X
float animationSpeedX = 4.5f;         // Kecepatan animasi rotasi X
float animationDirectionX = 1.0f;     // 1.0f untuk maju, -1.0f untuk mundur (untuk animasi 180 derajat)
const float MAX_ROTATE_X = 60.0f;     // Batas rotasi positif (atas)
const float MIN_ROTATE_X = -80.0f;
// Tambahkan di bagian variabel global Anda
GLfloat light_ambient[] = { 0.2f, 0.2f, 0.2f, 1.0f }; // Intensitas ambient light
GLfloat light_diffuse_pos[] = { 100.0f, 200.0f, 300.0f, 1.0f }; // Posisi diffuse light (point light)
GLfloat light_diffuse_color[] = { 0.8f, 0.8f, 0.8f, 1.0f }; // Intensitas diffuse light
GLfloat light_specular_pos[] = { -100.0f, -200.0f, 300.0f, 1.0f }; // Posisi specular light (point light)
GLfloat light_specular_color[] = { 1.0f, 1.0f, 1.0f, 1.0f }; // Intensitas specular light

// Status on/off untuk setiap jenis cahaya
bool ambient_on = false;
bool diffuse_on = false;
bool specular_on = false;

// Untuk material default
GLfloat default_shininess = 10.0f; // Tingkat shininess umum
// Function to draw a cuboid with 24 vertices
void calculateAndSetNormal(float p1x, float p1y, float p1z,
                           float p2x, float p2y, float p2z,
                           float p3x, float p3y, float p3z) {
    // Vektor 1 (P2 - P1)
    float v1x = p2x - p1x;
    float v1y = p2y - p1y;
    float v1z = p2z - p1z;

    // Vektor 2 (P3 - P1)
    float v2x = p3x - p1x;
    float v2y = p3y - p1y;
    float v2z = p3z - p1z;

    // Cross product (V1 x V2) - Ini menghasilkan vektor yang tegak lurus terhadap bidang yang dibentuk oleh V1 dan V2
    float nx = v1y * v2z - v1z * v2y;
    float ny = v1z * v2x - v1x * v2z;
    float nz = v1x * v2y - v1y * v2x;

    // Normalisasi (membuat panjang vektor menjadi 1)
    float length = sqrt(nx * nx + ny * ny + nz * nz);
    if (length == 0.0f) { // Hindari pembagian dengan nol jika vektornya nol (misal: titik-titik kolinear)
        glNormal3f(0.0f, 0.0f, 1.0f); // Berikan normal default jika tidak bisa dihitung
        return;
    }
    glNormal3f(nx / length, ny / length, nz / length);
}
void drawCuboid(float x, float y, float z, float width, float height, float depth) {
    float x1 = x;
    float x2 = x + width;
    float y1 = y;
    float y2 = y + height;
    float z1 = z;
    float z2 = z + depth;

    glBegin(GL_QUADS);

    // Face 1: Front face (+Z)
    glNormal3f(0.0f, 0.0f, 1.0f); // Normal menunjuk ke depan (+Z)
    glVertex3f(x1, y1, z2);
    glVertex3f(x2, y1, z2);
    glVertex3f(x2, y2, z2);
    glVertex3f(x1, y2, z2);

    // Face 2: Back face (-Z)
    glNormal3f(0.0f, 0.0f, -1.0f); // Normal menunjuk ke belakang (-Z)
    glVertex3f(x1, y1, z1);
    glVertex3f(x1, y2, z1);
    glVertex3f(x2, y2, z1);
    glVertex3f(x2, y1, z1);

    // Face 3: Top face (+Y)
    glNormal3f(0.0f, 1.0f, 0.0f); // Normal menunjuk ke atas (+Y)
    glVertex3f(x1, y2, z1);
    glVertex3f(x1, y2, z2);
    glVertex3f(x2, y2, z2);
    glVertex3f(x2, y2, z1);

    // Face 4: Bottom face (-Y)
    glNormal3f(0.0f, -1.0f, 0.0f); // Normal menunjuk ke bawah (-Y)
    glVertex3f(x1, y1, z1);
    glVertex3f(x2, y1, z1);
    glVertex3f(x2, y1, z2);
    glVertex3f(x1, y1, z2);

    // Face 5: Right face (+X)
    glNormal3f(1.0f, 0.0f, 0.0f); // Normal menunjuk ke kanan (+X)
    glVertex3f(x2, y1, z1);
    glVertex3f(x2, y2, z1);
    glVertex3f(x2, y2, z2);
    glVertex3f(x2, y1, z2);

    // Face 6: Left face (-X)
    glNormal3f(-1.0f, 0.0f, 0.0f); // Normal menunjuk ke kiri (-X)
    glVertex3f(x1, y1, z1);
    glVertex3f(x1, y1, z2);
    glVertex3f(x1, y2, z2);
    glVertex3f(x1, y2, z1);

    glEnd();
}

void drawQuad3D(float x1, float y1, float x2, float y2, float x3, float y3, float x4, float y4, float depth = 10.0f) {
    float z1 = 0.0f;
    float z2 = depth;

    glBegin(GL_QUADS);
    // Front face (assuming this is the visible side)
    // Hitung normal dari 3 titik (misal: (x1,y1,z1), (x2,y2,z1), (x3,y3,z1))
    // Pastikan fungsi calculateAndSetNormal sudah didefinisikan di tempat lain dalam kode Anda.
    calculateAndSetNormal(x1, y1, z1, x2, y2, z1, x3, y3, z1);
    glVertex3f(x1, y1, z1);
    glVertex3f(x2, y2, z1);
    glVertex3f(x3, y3, z1);
    glVertex3f(x4, y4, z1);

    // Back face
    // Hitung normal dari 3 titik (misal: (x1,y1,z2), (x4,y4,z2), (x3,y3,z2))
    // Perhatikan urutan titik untuk normal yang mengarah keluar dari objek.
    calculateAndSetNormal(x1, y1, z2, x4, y4, z2, x3, y3, z2);
    glVertex3f(x1, y1, z2);
    glVertex3f(x4, y4, z2);
    glVertex3f(x3, y3, z2);
    glVertex3f(x2, y2, z2);

    // Connect sides
    // Sisi 1 (menghubungkan x1,y1 ke x2,y2)
    calculateAndSetNormal(x1, y1, z1, x2, y2, z1, x2, y2, z2);
    glVertex3f(x1, y1, z1); glVertex3f(x2, y2, z1); glVertex3f(x2, y2, z2); glVertex3f(x1, y1, z2);

    // Sisi 2 (menghubungkan x2,y2 ke x3,y3)
    calculateAndSetNormal(x2, y2, z1, x3, y3, z1, x3, y3, z2);
    glVertex3f(x2, y2, z1); glVertex3f(x3, y3, z1); glVertex3f(x3, y3, z2); glVertex3f(x2, y2, z2);

    // Sisi 3 (menghubungkan x3,y3 ke x4,y4)
    calculateAndSetNormal(x3, y3, z1, x4, y4, z1, x4, y4, z2);
    glVertex3f(x3, y3, z1); glVertex3f(x4, y4, z1); glVertex3f(x4, y4, z2); glVertex3f(x3, y3, z2);

    // Sisi 4 (menghubungkan x4,y4 ke x1,y1)
    calculateAndSetNormal(x4, y4, z1, x1, y1, z1, x1, y1, z2);
    glVertex3f(x4, y4, z1); glVertex3f(x1, y1, z1); glVertex3f(x1, y1, z2); glVertex3f(x4, y4, z2);
    glEnd();
}

void drawSlantedCuboid(float x1, float y1, float x2, float y2,
                       float x3, float y3, float x4, float y4,
                       float depth = 10.0f) {
    float z1 = 0.0f; // Ketinggian dasar balok
    float z2 = depth; // Ketinggian atas balok

    float slantOffsetX = 5.0f; // Geseran X untuk sisi atas (menciptakan kemiringan)
    float slantOffsetY = 5.0f; // Geseran Y untuk sisi atas (menciptakan kemiringan)

    glBegin(GL_QUADS);

    // --- Bottom face (Wajah Bawah) ---
    // Titik-titik: (x1,y1,z1), (x2,y2,z1), (x3,y3,z1), (x4,y4,z1)
    // Urutan titik penting untuk arah normal. Di sini, diharapkan normal mengarah ke bawah.
    calculateAndSetNormal(x1, y1, z1, x2, y2, z1, x3, y3, z1);
    glVertex3f(x1, y1, z1); // A
    glVertex3f(x2, y2, z1); // B
    glVertex3f(x3, y3, z1); // C
    glVertex3f(x4, y4, z1); // D

    // --- Top face (Wajah Atas) ---
    // Perhatikan bahwa koordinat X dan Y untuk sisi atas digeser oleh slantOffsetX/Y.
    // Titik-titik: (x1+sX, y1+sY, z2), (x2+sX, y2+sY, z2), (x3,y3,z2), (x4,y4,z2)
    // Normal diharapkan mengarah ke atas.
    calculateAndSetNormal(x1 + slantOffsetX, y1 + slantOffsetY, z2,
                          x2 + slantOffsetX, y2 + slantOffsetY, z2,
                          x3, y3, z2);
    glVertex3f(x1 + slantOffsetX, y1 + slantOffsetY, z2); // E
    glVertex3f(x2 + slantOffsetX, y2 + slantOffsetY, z2); // F
    glVertex3f(x3, y3, z2); // G
    glVertex3f(x4, y4, z2); // H

    // --- Front face (Wajah Depan) (A-B-F-E) - Ini adalah sisi miring ---
    // Normal dihitung dari titik-titik ini untuk mencerminkan kemiringannya.
    calculateAndSetNormal(x1, y1, z1,
                          x2, y2, z1,
                          x2 + slantOffsetX, y2 + slantOffsetY, z2);
    glVertex3f(x1, y1, z1); // A
    glVertex3f(x2, y2, z1); // B
    glVertex3f(x2 + slantOffsetX, y2 + slantOffsetY, z2); // F
    glVertex3f(x1 + slantOffsetX, y1 + slantOffsetY, z2); // E

    // --- Right face (Wajah Kanan) (B-C-G-F) ---
    calculateAndSetNormal(x2, y2, z1,
                          x3, y3, z1,
                          x3, y3, z2);
    glVertex3f(x2, y2, z1); // B
    glVertex3f(x3, y3, z1); // C
    glVertex3f(x3, y3, z2); // G
    glVertex3f(x2 + slantOffsetX, y2 + slantOffsetY, z2); // F

    // --- Back face (Wajah Belakang) (C-D-H-G) ---
    calculateAndSetNormal(x3, y3, z1,
                          x4, y4, z1,
                          x4, y4, z2);
    glVertex3f(x3, y3, z1); // C
    glVertex3f(x4, y4, z1); // D
    glVertex3f(x4, y4, z2); // H
    glVertex3f(x3, y3, z2); // G

    // --- Left face (Wajah Kiri) (D-A-E-H) ---
    calculateAndSetNormal(x4, y4, z1,
                          x1, y1, z1,
                          x1 + slantOffsetX, y1 + slantOffsetY, z2);
    glVertex3f(x4, y4, z1); // D
    glVertex3f(x1, y1, z1); // A
    glVertex3f(x1 + slantOffsetX, y1 + slantOffsetY, z2); // E
    glVertex3f(x4, y4, z2); // H

    glEnd();
}


// Function to draw 3D numbers (filtered digits '3', '4', '6')
void draw3DNumber(std::string text, float x, float y, float z, float scale = 0.3f) {
    glPushMatrix();
    glTranslatef(x, y, z);

    // Apply rotation for walkthrough mode
    if (cameraMode == 2) {
        glRotatef(90.0f, 1.0f, 0.0f, 0.0f); // Rotate 90 degrees around X-axis
        // Adjust Y and Z translation after rotation if needed
        // translateY: menggeser "ke dalam/keluar" layar dari sudut pandang kamera setelah rotasi
        // translateZ: menggeser "ke atas/bawah" layar dari sudut pandang kamera setelah rotasi
        glTranslatef(0.0f, -10.0f, 0.0f); // Contoh: move slightly up after rotation (ini sudah ada)

        // Tambahkan translasi Z tambahan untuk mengangkat angka sedikit ke atas
        // Nilai ini akan mengangkat angka relatif terhadap "lantai" setelah rotasi
        // Anda bisa menyesuaikan nilai 5.0f ini.
        glTranslatef(0.0f, 13.0f, -15.0f); // <--- TAMBAHKAN BARIS INI
    }

    glColor3f(0, 0, 0);

    float charOffsetX = 0.0f;
    float blockWidth = 10.0f * scale; // Roughly the width of a character at this scale
    float blockHeight = 15.0f * scale; // Roughly the height of a character
    float blockDepth = 5.0f * scale; // Thickness of the "background block"

    for (char c : text) {
        glPushMatrix();

        // Draw the 24-vertex cuboid as a background for the character
        drawCuboid(charOffsetX, 0.0f, -blockDepth, blockWidth, blockHeight, blockDepth);

        // Draw stroke character with thickness
        const int thickness = 10;      // total layer
        const float zStep = 0.2f;      // jarak antar layer di sumbu z (px)

        for (int i = 0; i < thickness; ++i) {
            glPushMatrix();
            glTranslatef(charOffsetX, 0.0f, -i * zStep); // offset Z for thickness
            glScalef(scale, scale, scale);
            glutStrokeCharacter(GLUT_STROKE_ROMAN, c);
            glPopMatrix();
        }

        glPopMatrix();

        charOffsetX += 100 * scale * 0.6f; // spacing between characters
    }

    glPopMatrix();
}



void draw2DStrokeNumber(const std::string& text, float x, float y, float scale = 0.1f) {
    glPushMatrix();
    glTranslatef(x, y, 0.0f);
    glScalef(scale, scale, 1.0f);
    glColor3f(0, 0, 0);

    for (char c : text) {
        glutStrokeCharacter(GLUT_STROKE_ROMAN, c);
    }
    glPopMatrix();
}



int getCellX(int idx) {
    int row = idx / COLS;
    int col = idx % COLS;
    if (row % 2 == 1)
        col = COLS - 1 - col;
    return col * CELL_SIZE;
}

int getCellY(int idx) {
    int row = idx / COLS;
    return row * CELL_SIZE;
}

void reshape(int w, int h) {
    glViewport(0, 0, w, h);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    if (cameraMode == 0) { // 2D Ortho
        gluOrtho2D(0, w, 0, h);
    } else { // Isometric or Walkthrough (Perspective)
        gluPerspective(60.0, (float)w / (float)h, 1.0, 1000.0);
    }
    glMatrixMode(GL_MODELVIEW);
}

// Function to draw only the top faces of the board cells
void drawBoardTopFaces() {
    // Material properties for the top faces of the board
    // glColorMaterial is enabled, so glColor sets GL_AMBIENT_AND_DIFFUSE
    GLfloat mat_specular[] = { 0.5f, 0.5f, 0.5f, 1.0f }; // Greyish specular highlight
    glMaterialfv(GL_FRONT_AND_BACK, GL_SPECULAR, mat_specular);
    glMaterialf(GL_FRONT_AND_BACK, GL_SHININESS, 30.0f); // Shininess value (adjust as needed)

    for (int i = 0; i < MAX_CELL; i++) {
        int x = getCellX(i);
        int y = getCellY(i);

        if (i % 2 == 0)
            glColor3f(1.0f, 1.0f, 1.0f); // Opaque White (for ambient and diffuse)
        else
            glColor3f(1.0f, 0.75f, 0.8f); // Opaque Pinkish (for ambient and diffuse)

        glBegin(GL_QUADS);


        // --- NORMAL VECTOR for the top face: pointing straight up (+Z) ---
        glNormal3f(0.0f, 0.0f, 1.0f);

        glVertex3f(x, y, 0.0f);
        glVertex3f(x + CELL_SIZE, y, 0.0f);
        glVertex3f(x + CELL_SIZE, y + CELL_SIZE, 0.0f);
        glVertex3f(x, y + CELL_SIZE, 0.0f);
        glEnd();
    }
}

// Function to draw the bottom faces and side faces of the board cells as transparent
void drawBoardTransparentFaces(float alpha) {
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

    for (int i = 0; i < MAX_CELL; i++) {
        int x = getCellX(i);
        int y = getCellY(i);
        float z_bottom = -5.0f; // Give the board a small thickness

        if (i % 2 == 0)
            glColor4f(1.0f, 1.0f, 1.0f, alpha); // White with transparency
        else
            glColor4f(1.0f, 0.75f, 0.8f, alpha); // Pinkish with transparency

        glBegin(GL_QUADS);
        // Bottom face (at z_bottom) - Note: Winding order might need to be reversed for proper culling if drawn as back face
        glVertex3f(x, y, z_bottom);
        glVertex3f(x, y + CELL_SIZE, z_bottom);
        glVertex3f(x + CELL_SIZE, y + CELL_SIZE, z_bottom);
        glVertex3f(x + CELL_SIZE, y, z_bottom);

        // Side faces (connecting top at Z=0 to bottom at z_bottom)
        // Back side (Y+)
        glVertex3f(x, y + CELL_SIZE, 0.0f);
        glVertex3f(x + CELL_SIZE, y + CELL_SIZE, 0.0f);
        glVertex3f(x + CELL_SIZE, y + CELL_SIZE, z_bottom);
        glVertex3f(x, y + CELL_SIZE, z_bottom);

        // Front side (Y-)
        glVertex3f(x, y, 0.0f);
        glVertex3f(x, y, z_bottom);
        glVertex3f(x + CELL_SIZE, y, z_bottom);
        glVertex3f(x + CELL_SIZE, y, 0.0f);

        // Right side (X+)
        glVertex3f(x + CELL_SIZE, y, 0.0f);
        glVertex3f(x + CELL_SIZE, y, z_bottom);
        glVertex3f(x + CELL_SIZE, y + CELL_SIZE, z_bottom);
        glVertex3f(x + CELL_SIZE, y + CELL_SIZE, 0.0f);

        // Left side (X-)
        glVertex3f(x, y, 0.0f);
        glVertex3f(x, y + CELL_SIZE, 0.0f);
        glVertex3f(x, y + CELL_SIZE, z_bottom);
        glVertex3f(x, y, z_bottom);

        glEnd();
    }
    glDisable(GL_BLEND);
}


// This function draws the board's numbers, which should always be opaque
void drawBoardNumbers() {
    for (int i = 0; i < MAX_CELL; i++) {
        int x = getCellX(i);
        int y = getCellY(i);

        std::string str = std::to_string(i + 1);
        std::string filtered = "";
        for (char d : str) {
            if (d == '3' || d == '4' || d == '6') {
                filtered += d;
            }
        }

        if (!filtered.empty()) {
            glColor3f(0, 0, 0); // Black for numbers, ensuring opacity
            if (cameraMode == 0) { // 2D Ortho
                draw2DStrokeNumber(filtered, x + 5, y + 20, 0.1f);
            } else { // Isometric or Walkthrough
                // Numbers are drawn on top surface (Z=0)
                // Adjust position to center the number within the cell's 3D block
                float numX = (float)x + CELL_SIZE / 2.0f - (filtered.length() * 100 * 0.15f * 0.6f) / 2.0f;
                float numY = (float)y + CELL_SIZE / 2.0f - (100 * 0.15f * 0.5f) / 2.0f;
                // Add a small positive Z offset to lift the numbers above the board surface
                draw3DNumber(filtered, numX, numY, 2.0f, 0.15f); // Changed Z from 0.0f to 2.0f
            }
        }
    }
}


void drawBordersAndDividers() {
    int width = COLS * CELL_SIZE;
    int height = ROWS * CELL_SIZE;
    int thickness = 6;
    float depth = 10.0f; // Thickness of the borders

    // --- Set Material Properties for Borders and Dividers ---
    // glColorMaterial is active, so glColor will set ambient and diffuse colors.
    GLfloat mat_specular[] = { 0.2f, 0.2f, 0.2f, 1.0f }; // Slightly reflective black/grey
    glMaterialfv(GL_FRONT_AND_BACK, GL_SPECULAR, mat_specular);
    glMaterialf(GL_FRONT_AND_BACK, GL_SHININESS, 10.0f); // Low shininess for a matte look
    // ---------------------------------------------------------

    glColor3f(0.1f, 0.1f, 0.1f); // Opaque black for ambient and diffuse (set by glColorMaterial)

    // Top border
    drawCuboid(0, height - thickness, 0, width, thickness, depth);

    // Bottom border
    drawCuboid(0, 0, 0, width, thickness, depth);

    // Left border
    drawCuboid(0, 0, 0, thickness, height, depth);

    // Right border
    drawCuboid(width - thickness, 0, 0, thickness, height, depth);

    // Horizontal dividing lines between rows
    for (int row = 1; row < ROWS; row++) {
        int y = row * CELL_SIZE;
        int openSide = row % 2;
        int startX = openSide ? 0 : CELL_SIZE;
        int endX = width - (openSide ? CELL_SIZE : 0);

        drawCuboid(startX, y - thickness / 2, 0, endX - startX, thickness, depth);
    }
}


void drawLadders() {
    float handleWidth = 4.0f;
    float stepThickness = 9.0f;

    glColor3f(0.55f, 0.27f, 0.07f); // Opaque wood brown color

    for (int i = 0; i < laddersStart.size(); i++) {
        int sx = getCellX(laddersStart[i]) + CELL_SIZE / 2;
        int sy = getCellY(laddersStart[i]) + CELL_SIZE / 2;
        int ex = getCellX(laddersEnd[i]) + CELL_SIZE / 2;
        int ey = getCellY(laddersEnd[i]) + CELL_SIZE / 2;

        float dx = ex - sx;
        float dy = ey - sy;
        float length = sqrt(dx * dx + dy * dy);

        float nx_handle = -dy / length * handleWidth;
        float ny_handle = dx / length * handleWidth;

        drawQuad3D(sx - nx_handle, sy - ny_handle,
                   sx + nx_handle, sy + ny_handle,
                   ex + nx_handle, ey + ny_handle,
                   ex - nx_handle, ey - ny_handle);

        float offsetX = nx_handle * 4;
        float offsetY = ny_handle * 4;

        drawQuad3D(sx - nx_handle + offsetX, sy - ny_handle + offsetY,
                   sx + nx_handle + offsetX, sy + ny_handle + offsetY,
                   ex + nx_handle + offsetX, ey + ny_handle + offsetY,
                   ex - nx_handle + offsetX, ey - ny_handle + offsetY);

        for (int j = 1; j <= 4; j++) {
            float t = float(j) / 5;
            float px = sx + dx * t;
            float py = sy + dy * t;

            float leftX = px;
            float leftY = py;
            float rightX = px + offsetX;
            float rightY = py + offsetY;

            float vx = rightX - leftX;
            float vy = rightY - leftY;
            float vlen = sqrt(vx * vx + vy * vy);

            float nx = -vy / vlen * stepThickness / 2;
            float ny = vx / vlen * stepThickness / 2;

            drawQuad3D(leftX - nx, leftY - ny,
                       leftX + nx, leftY + ny,
                       rightX + nx, rightY + ny,
                       rightX - nx, rightY - ny);
        }
    }
}


void drawSnakes() {
    glColor3f(0.8f, 0.0f, 0.0f); // Opaque red for snakes
    float bodyWidth = 10.0f;

    for (int i = 0; i < snakesStart.size(); i++) {
        int sx = getCellX(snakesStart[i]) + CELL_SIZE / 2;
        int sy = getCellY(snakesStart[i]) + CELL_SIZE / 2;
        int ex = getCellX(snakesEnd[i]) + CELL_SIZE / 2;
        int ey = getCellY(snakesEnd[i]) + CELL_SIZE / 2;

        float mx1 = sx + (ex - sx) * 0.3f + ((i % 2 == 0) ? 40 : -20);
        float my1 = sy + (ey - sy) * 0.3f;
        float mx2 = sx + (ex - sx) * 0.5f + ((i % 2 == 0) ? -25 : 35);
        float my2 = sy + (ey - sy) * 0.5f;

        std::vector<std::pair<float, float>> path = {
            {sx, sy}, {mx1, my1}, {mx2, my2}, {ex, ey}
        };

        for (int j = 0; j < path.size() - 1; j++) {
            float x1 = path[j].first, y1 = path[j].second;
            float x2 = path[j + 1].first, y2 = path[j + 1].second;

            float dx = x2 - x1, dy = y2 - y1;
            float len = std::sqrt(dx * dx + dy * dy);

            float nx = -dy / len * bodyWidth / 2;
            float ny = dx / len * bodyWidth / 2;

            drawSlantedCuboid(
                x1 + nx, y1 + ny,
                x1 - nx, y1 - ny,
                x2 - nx, y2 - ny,
                x2 + nx, y2 + ny,
                10.0f
            );
        }
    }
}


void drawPlayers() {
    // Material specular dan shininess untuk Player 1 (Kubus)
    GLfloat player1_specular[] = { 0.8f, 0.8f, 0.8f, 1.0f }; // Reflektifitas tinggi
    GLfloat player1_shininess = 60.0f;

    // Material specular dan shininess untuk Player 2 (Piramida)
    GLfloat player2_specular[] = { 1.0f, 0.5f, 0.5f, 1.0f }; // Reflektifitas merah/oranye
    GLfloat player2_shininess = 40.0f;

    // Material specular dan shininess untuk Observer
    GLfloat observer_specular[] = { 0.7f, 0.7f, 1.0f, 1.0f }; // Reflektifitas biru
    GLfloat observer_shininess = 50.0f;

    // Material specular dan shininess untuk cone observer
    GLfloat observer_cone_specular[] = { 0.3f, 0.3f, 0.3f, 1.0f };
    GLfloat observer_cone_shininess = 20.0f;


    for (int i = 0; i < numPlayers; i++) {
        int baseX = getCellX(playerPos[i]) + CELL_SIZE / 2;
        int baseY = getCellY(playerPos[i]) + CELL_SIZE / 2;
        // Penyesuaian posisi visual pemain (atas-bawah)
        int offsetX_player = (i == 0) ? -15 : 15;
        int offsetY_player = (i == 0) ? -10 : 10; // Pemain 1 di bawah, Pemain 2 di atas

        int cx = baseX + offsetX_player;
        int cy = baseY + offsetY_player;

        if (cameraMode == 0) { // 2D Ortho
            if (i == 0) {
                glColor3f(0.0f, 0.8f, 0.0f); // Opaque green
                glBegin(GL_POLYGON);
                glVertex2i(cx - 8, cy - 8);
                glVertex2i(cx + 8, cy - 8);
                glVertex2i(cx + 8, cy + 8);
                glVertex2i(cx - 8, cy + 8);
                glEnd();
            } else {
                glColor3f(1.0f, 0.0f, 0.0f); // Opaque red
                glBegin(GL_TRIANGLES);
                glVertex2i(cx, cy + 10);
                glVertex2i(cx - 10, cy - 10);
                glVertex2i(cx + 10, cy - 10);
                glEnd();
            }
        } else { // Isometric or Walkthrough (3D)
            float fx = static_cast<float>(cx);
            float fy = static_cast<float>(cy);
            float fz_base = 5.0f; // Base Z position for players

            glPushMatrix();
            glTranslatef(fx, fy, fz_base);

            if (cameraMode == 2) { // Walkthrough mode, rotate players to stand upright
                if (i == 0) { // Player 1 (Cube)
                    // glutSolidCube secara default berpusat di origin, jadi translasi Z diperlukan
                    // untuk mengangkatnya sehingga alasnya berada di fz_base.
                    // glRotatef(0.0f, 1.0f, 0.0f, 0.0f); // Ini tidak melakukan apa-apa, bisa dihapus
                    glTranslatef(0.0f, 0.0f, 7.5f); // Angkat setengah tinggi kubus (15.0f/2)
                } else { // Player 2 (Pyramid)
                    // Piramida digambar dengan alas di Z=0 dan apex di Z=20
                    // Jadi translasi Z diperlukan agar alasnya berada di fz_base
                    glTranslatef(0.0f, 0.0f, 0.0f); // Alas piramida sudah di Z=0, jadi tidak perlu translasi lagi jika fz_base adalah dasarnya
                }
            }

            if (i == 0) {
                // Player 1 - green cube
                glColor3f(0.0f, 0.8f, 0.0f); // Green for diffuse/ambient
                glMaterialfv(GL_FRONT_AND_BACK, GL_SPECULAR, player1_specular);
                glMaterialf(GL_FRONT_AND_BACK, GL_SHININESS, player1_shininess);
                glutSolidCube(15.0f); // Size of the cube
            } else {
                // Player 2 - red pyramid
                glColor3f(1.0f, 0.0f, 0.0f); // Red for diffuse/ambient
                glMaterialfv(GL_FRONT_AND_BACK, GL_SPECULAR, player2_specular);
                glMaterialf(GL_FRONT_AND_BACK, GL_SHININESS, player2_shininess);

                glBegin(GL_TRIANGLES);
                // Base (square on XY plane at Z=0)
                glNormal3f(0.0f, 0.0f, -1.0f); // Normal base menunjuk ke bawah (-Z)
                glVertex3f(-10.0f, -10.0f, 0.0f);
                glVertex3f( 10.0f, -10.0f, 0.0f);
                glVertex3f( 10.0f,  10.0f, 0.0f);

                glVertex3f(-10.0f, -10.0f, 0.0f);
                glVertex3f( 10.0f,  10.0f, 0.0f);
                glVertex3f(-10.0f,  10.0f, 0.0f);


                // Normalisasi: (0, -0.894, 0.447)
                glNormal3f(0.0f, -0.8944f, 0.4472f); // Normal menunjuk ke luar (depan-bawah)
                glVertex3f(-10.0f, -10.0f, 0.0f);
                glVertex3f( 10.0f, -10.0f, 0.0f);
                glVertex3f( 0.0f,    0.0f, 20.0f); // Apex

                // Sisi 2: (10,-10,0), (10,10,0), (0,0,20)
                // V1 = (10,-10,0), V2 = (10,10,0), V3 = (0,0,20)
                // Vec1 = V2 - V1 = (0, 20, 0)
                // Vec2 = V3 - V1 = (-10, 10, 20)
                // Normal = Vec1 x Vec2 = (20*20 - 0*10, 0*(-10) - 0*20, 0*10 - 20*(-10)) = (400, 0, 200)
                // Normalisasi: (0.894, 0, 0.447)
                glNormal3f(0.8944f, 0.0f, 0.4472f); // Normal menunjuk ke luar (kanan-bawah)
                glVertex3f( 10.0f, -10.0f, 0.0f);
                glVertex3f( 10.0f,  10.0f, 0.0f);
                glVertex3f( 0.0f,    0.0f, 20.0f); // Apex

                // Sisi 3: (10,10,0), (-10,10,0), (0,0,20)
                // V1 = (10,10,0), V2 = (-10,10,0), V3 = (0,0,20)
                // Vec1 = V2 - V1 = (-20, 0, 0)
                // Vec2 = V3 - V1 = (-10, -10, 20)
                // Normal = Vec1 x Vec2 = (0*20 - 0*(-10), 0*(-10) - (-20)20, (-20)(-10) - 0*(-10)) = (0, 400, 200)
                // Normalisasi: (0, 0.894, 0.447)
                glNormal3f(0.0f, 0.8944f, 0.4472f); // Normal menunjuk ke luar (belakang-bawah)
                glVertex3f( 10.0f,  10.0f, 0.0f);
                glVertex3f(-10.0f,  10.0f, 0.0f);
                glVertex3f( 0.0f,    0.0f, 20.0f); // Apex

                // Sisi 4: (-10,10,0), (-10,-10,0), (0,0,20)
                // V1 = (-10,10,0), V2 = (-10,-10,0), V3 = (0,0,20)
                // Vec1 = V2 - V1 = (0, -20, 0)
                // Vec2 = V3 - V1 = (10, -10, 20)
                // Normal = Vec1 x Vec2 = ((-20)20 - 0(-10), 0*10 - 0*20, 0*(-10) - (-20)*10) = (-400, 0, 200)
                // Normalisasi: (-0.894, 0, 0.447)
                glNormal3f(-0.8944f, 0.0f, 0.4472f); // Normal menunjuk ke luar (kiri-bawah)
                glVertex3f(-10.0f,  10.0f, 0.0f);
                glVertex3f(-10.0f, -10.0f, 0.0f);
                glVertex3f( 0.0f,    0.0f, 20.0f); // Apex
                glEnd();
            }
            glPopMatrix();
        }
    }
    // ==== Draw Observer (Blue Sphere with Gray Cone) ====
    if (cameraMode == 0) { // 2D Ortho
        glColor3f(0.2f, 0.2f, 1.0f);
        glBegin(GL_POLYGON);
        // observerX dan observerY adalah pusat lingkaran observer
        for (int i = 0; i < 20; i++) {
            float theta = 2.0f * M_PI * float(i) / 20.0f;
            float dx = OBSERVER_RADIUS_2D * cosf(theta);
            float dy = OBSERVER_RADIUS_2D * sinf(theta);
            glVertex2f(observerX + dx, observerY + dy);
        }
        glEnd();
    } else { // Isometric or Walkthrough (3D)
        glPushMatrix();
        // observerX, observerY, observerZ adalah posisi observer
        glTranslatef(observerX, observerY, observerZ); // Gunakan observerZ untuk menggambar

        if (cameraMode == 1) { // Hanya di mode Isometric (view 2)
            // Terapkan rotasi observer dari mouse/animasi
            glRotatef(observerRotateZ, 0.0f, 0.0f, 1.0f); // Rotasi Z
            glRotatef(observerRotateY, 0.0f, 1.0f, 0.0f); // Rotasi Y
            glRotatef(observerRotateX, 1.0f, 0.0f, 0.0f); // Rotasi X
        } else if (cameraMode == 2) { // Walkthrough mode
            // Rotasi standar agar observer tetap tegak lurus (opsional, tergantung model)
            // Karena cone defaultnya menunjuk ke +Y dan kita ingin menunjuk ke +Z
            glRotatef(0.0f, 1.0f, 0.0f, 0.0f); // Putar 90 derajat di sekitar sumbu X agar kerucut menunjuk ke +Z
        }

        glColor3f(0.2f, 0.2f, 1.0f); // Bola Biru Buram (untuk diffuse/ambient)
        glMaterialfv(GL_FRONT_AND_BACK, GL_SPECULAR, observer_specular);
        glMaterialf(GL_FRONT_AND_BACK, GL_SHININESS, observer_shininess);
        glutSolidSphere(OBSERVER_RADIUS_3D, 50, 50);

        // Kerucut Abu-abu Buram
        glPushMatrix(); // PUSH MATRIKS BARU UNTUK KERUCUT

        glColor3f(0.5f, 0.5f, 0.5f); // Gray for diffuse/ambient
        glMaterialfv(GL_FRONT_AND_BACK, GL_SPECULAR, observer_cone_specular);
        glMaterialf(GL_FRONT_AND_BACK, GL_SHININESS, observer_cone_shininess);


        // Sekarang tinggal geser ke atas di sumbu Z lokal (yang sebenarnya Y dunia)
        glTranslatef(0.0f, 0.0f, OBSERVER_RADIUS_3D); // Posisikan kerucut di atas bola

        glutSolidCone(OBSERVER_RADIUS_3D * 0.625f, OBSERVER_RADIUS_3D * 1.875f, 20, 20);
        glPopMatrix(); // POP MATRIKS KERUCUT

        glPopMatrix();
    }
}
void clampObserverPosition() {
    float currentObserverRadius = (cameraMode == 0) ? OBSERVER_RADIUS_2D : OBSERVER_RADIUS_3D;

    observerX = std::max(batas_observer_kiri + currentObserverRadius,
                             std::min(observerX, batas_observer_kanan - currentObserverRadius));
    observerY = std::max(batas_observer_bawah + currentObserverRadius,
                             std::min(observerY, batas_observer_atas - currentObserverRadius));

    if (cameraDistanceZ < 50) cameraDistanceZ = 50;
    if (cameraDistanceZ > 1000) cameraDistanceZ = 1000;
}

void initCameraPositions() {
    // Inisialisasi posisi objek observer (marker)
    observerX = getCellX(0) + CELL_SIZE / 2.0f;
    observerY = getCellY(0) + CELL_SIZE / 2.0f;
    observerZ = 30.0f; // Ketinggian objek observer

    // Inisialisasi posisi dan orientasi kamera walkthrough
    walkthroughCamX = getCellX(0) + CELL_SIZE / 2.0f; // Mulai di petak 0
    walkthroughCamY = getCellY(0) + CELL_SIZE / 2.0f;
    walkthroughCamZ = 20.0f; // Eye level height
    walkthroughCamYaw = 0.0f; // Menghadap kanan
    walkthroughCamPitch = 0.0f;

    // Pastikan posisi observer dan kamera terjepit
    clampObserverPosition(); // Ini akan mengclamp observerX, observerY
    // Perlu fungsi clamp baru jika Anda ingin membatasi walkthroughCamX/Y juga

    // Inisialisasi pengaturan kamera isometric/2D
    cameraDistanceZ = 800.0f;
    rotateX = 75.0f;
    rotateY = 0.0f;
    centerCamX = BOARD_WIDTH / 2.0f;
    centerCamY = BOARD_HEIGHT / 2.0f;
    centerCamZ = 300.0f;
}
void mouse(int button, int state, int x, int y) {
    if (cameraMode == 1) { // Hanya aktif di mode view kedua (isometrik)
        if (state == GLUT_DOWN) { // Ketika tombol mouse ditekan
            lastMouseX = x;
            lastMouseY = y;

            if (button == GLUT_MIDDLE_BUTTON) {
                // Klik tengah ditekan: Aktifkan mode drag mouse
                rotatingObserverWithMouse = true;
                observerAutoRotateX = false; // Penting: Hentikan animasi otomatis X
                rotationControlMode = 1;     // Set mode kontrol ke mouse drag
            } else if (button == GLUT_RIGHT_BUTTON) {
                // Klik kanan ditekan: Hentikan semua rotasi
                rotatingObserverWithMouse = false; // Nonaktifkan drag mouse
                observerAutoRotateX = false;       // Nonaktifkan animasi otomatis
                rotationControlMode = 2;           // Set mode kontrol ke berhenti
            } else if (button == GLUT_LEFT_BUTTON) {
                // Klik kiri ditekan: Lanjutkan animasi otomatis dengan arah tergantung posisi
                rotatingObserverWithMouse = false; // Nonaktifkan drag mouse (jika sebelumnya aktif)
                observerAutoRotateX = true;        // Aktifkan kembali animasi otomatis
                rotationControlMode = 0;           // Set mode kontrol ke otomatis

                // Tentukan arah animasi berdasarkan posisi observerRotateX saat ini
                if (observerRotateX >= 0) { // Jika sedang menghadap ke atas atau di tengah
                    animationDirectionX = 1.0f; // Lanjutkan bergerak ke atas
                } else { // Jika sedang menghadap ke bawah
                    animationDirectionX = -1.0f; // Lanjutkan bergerak ke bawah
                }
            }
        } else if (state == GLUT_UP) { // Ketika tombol mouse dilepas
            if (button == GLUT_MIDDLE_BUTTON) {
                // Klik tengah dilepas: Hentikan mode drag mouse
                rotatingObserverWithMouse = false;
                // rotationControlMode TIDAK diubah di sini, biarkan diam.
                // User harus klik kiri untuk melanjutkan animasi, atau kanan untuk stop.
            }
        }
    } else {
        // Jika tidak di mode 1, pastikan semua kontrol rotasi observer dinonaktifkan
        rotatingObserverWithMouse = false;
        observerAutoRotateX = false;
        rotationControlMode = 2;
    }
    glutPostRedisplay();
}

void motion(int x, int y) {
    if (rotatingObserverWithMouse && cameraMode == 1 && rotationControlMode == 1) {
        float deltaX = x - lastMouseX;
        float deltaY = y - lastMouseY;

        float mouseSensitivity = 0.3f;

        // Gerakan horizontal (deltaX) untuk rotasi Y dan Z
        observerRotateY += deltaX * mouseSensitivity;
        observerRotateZ += deltaX * mouseSensitivity;

        // Gerakan vertikal (deltaY) untuk rotasi X
        observerRotateX += deltaY * mouseSensitivity;

        lastMouseX = x;
        lastMouseY = y;
        glutPostRedisplay();
    }
}
void update(int value) {
    if (cameraMode == 1) { // Hanya aktif di mode Isometric (View 2)
        if (rotationControlMode == 0 && observerAutoRotateX) { // Jika dalam mode otomatis dan animasi X aktif
            observerRotateX += animationSpeedX * animationDirectionX; // Terapkan rotasi pada X

            // Cek batas dan balik arah jika sudah mencapai batas
            if (animationDirectionX == 1.0f) { // Jika bergerak ke atas
                if (observerRotateX >= MAX_ROTATE_X) {
                    observerRotateX = MAX_ROTATE_X; // Pastikan tidak melebihi batas
                    animationDirectionX = -1.0f;    // Balik arah menjadi bergerak ke bawah
                }
            } else { // Jika bergerak ke bawah
                if (observerRotateX <= MIN_ROTATE_X) {
                    observerRotateX = MIN_ROTATE_X; // Pastikan tidak kurang dari batas
                    animationDirectionX = 1.0f;     // Balik arah menjadi bergerak ke atas
                }
            }
        }
    }
    glutPostRedisplay();
    glutTimerFunc(16, update, 0); // Memanggil diri sendiri setiap 16 ms (~60 FPS)
}
// Tambahkan fungsi ini di atas display() atau renderScene()
void initLighting() {
    glEnable(GL_LIGHTING); // Aktifkan sistem pencahayaan OpenGL
    glEnable(GL_LIGHT0);   // Gunakan LIGHT0 untuk diffuse
    glEnable(GL_LIGHT1);   // Gunakan LIGHT1 untuk specular

    // Set properti Ambient Light
    glLightModelfv(GL_LIGHT_MODEL_AMBIENT, light_ambient);

    // Set properti Diffuse Light (LIGHT0)
    glLightfv(GL_LIGHT0, GL_POSITION, light_diffuse_pos);
    glLightfv(GL_LIGHT0, GL_DIFFUSE, light_diffuse_color);

    // Set properti Specular Light (LIGHT1)
    glLightfv(GL_LIGHT1, GL_POSITION, light_specular_pos);
    glLightfv(GL_LIGHT1, GL_SPECULAR, light_specular_color);

    glEnable(GL_COLOR_MATERIAL); // Aktifkan Color Material
    glColorMaterial(GL_FRONT_AND_BACK, GL_AMBIENT_AND_DIFFUSE); // Warna material akan mengikuti glColor
    // Namun, kita akan tetap mengatur specular dan shininess material secara manual
}
void display() {
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();

    if (cameraMode == 0) { // Mode 2D Ortho
        // Disable 3D-specific features that don't make sense in 2D
        glDisable(GL_DEPTH_TEST);
        glDisable(GL_CULL_FACE);
        glDisable(GL_BLEND);

        gluOrtho2D(0, COLS * CELL_SIZE, 0, ROWS * CELL_SIZE); // Set 2D projection

        glMatrixMode(GL_MODELVIEW); // Switch to MODELVIEW to draw 2D objects
        glLoadIdentity();           // Reset modelview transform for 2D

    } else { // Isometric or Walkthrough (Perspective 3D views)
        glEnable(GL_DEPTH_TEST);
        glEnable(GL_CULL_FACE);
        glCullFace(GL_BACK);
        glDisable(GL_BLEND);

        gluPerspective(60.0, (float)glutGet(GLUT_WINDOW_WIDTH) / (float)glutGet(GLUT_WINDOW_HEIGHT), 1.0, 1000.0);

        glMatrixMode(GL_MODELVIEW);
        glLoadIdentity();

        // Camera setup for Isometric and Walkthrough modes
        if (cameraMode == 1) { // Isometric
            if (useCenterCamera) {
                gluLookAt(centerCamX, centerCamY, centerCamZ,
                          BOARD_WIDTH / 2.0f, BOARD_HEIGHT / 2.0f, 0.0f,
                          0, 1, 0);
            } else {
                float targetX = BOARD_WIDTH / 2.0f;
                float targetY = BOARD_HEIGHT / 2.0f;
                float targetZ = 0.0f;

                float camX = targetX + cameraDistanceZ * sin(rotateY * M_PI / 180.0f) * cos(rotateX * M_PI / 180.0f);
                float camY = targetY + cameraDistanceZ * sin(rotateX * M_PI / 180.0f);
                float camZ = targetZ + cameraDistanceZ * cos(rotateY * M_PI / 180.0f) * cos(rotateX * M_PI / 180.0f);

                gluLookAt(camX, camY, camZ,
                          targetX, targetY, targetZ,
                          0, 1, 0);
            }
        } else if (cameraMode == 2) { // Walkthrough
            float pitchRad = walkthroughCamPitch * M_PI / 180.0f;
            float yawRad = walkthroughCamYaw * M_PI / 180.0f;

            float lookAtX = walkthroughCamX + cos(yawRad) * cos(pitchRad);
            float lookAtY = walkthroughCamY + sin(yawRad) * cos(pitchRad);
            float lookAtZ = walkthroughCamZ + sin(pitchRad);

            gluLookAt(walkthroughCamX, walkthroughCamY, walkthroughCamZ,
                      lookAtX, lookAtY, lookAtZ,
                      0, 0, 1);
        }
    }

    // --- GLOBAL LIGHTING CONTROL (APPLIES TO ALL CAMERA MODES) ---
    // If all lights are off, disable the entire lighting system.
    // Otherwise, enable it and configure individual lights.
    if (!ambient_on && !diffuse_on && !specular_on) {
        glDisable(GL_LIGHTING);
    } else {
        glEnable(GL_LIGHTING);
    }

    // Configure Ambient Light
    if (ambient_on) {
        glLightModelfv(GL_LIGHT_MODEL_AMBIENT, light_ambient);
    } else {
        GLfloat no_ambient[] = { 0.0f, 0.0f, 0.0f, 1.0f };
        glLightModelfv(GL_LIGHT_MODEL_AMBIENT, no_ambient);
    }

    // Configure Diffuse Light (GL_LIGHT0)
    if (diffuse_on) {
        glEnable(GL_LIGHT0);
        glLightfv(GL_LIGHT0, GL_DIFFUSE, light_diffuse_color); // Use the defined color
    } else {
        glDisable(GL_LIGHT0);
    }

    // Configure Specular Light (GL_LIGHT1)
    if (specular_on) {
        glEnable(GL_LIGHT1);
        glLightfv(GL_LIGHT1, GL_SPECULAR, light_specular_color); // Use the defined color
    } else {
        glDisable(GL_LIGHT1);
    }

    // --- IMPORTANT: Set light positions AFTER camera transformations ---
    // Light positions are transformed by the current Modelview matrix.
    // To keep lights fixed in world space (not move with camera),
    // reset Modelview to identity, set light positions, then restore Modelview.
    glPushMatrix(); // Save the current Modelview matrix (with camera transform)
    glLoadIdentity(); // Reset Modelview to place lights in world coordinates

    glLightfv(GL_LIGHT0, GL_POSITION, light_diffuse_pos); // Position Diffuse Light
    glLightfv(GL_LIGHT1, GL_POSITION, light_specular_pos); // Position Specular Light

    glPopMatrix(); // Restore the camera's Modelview matrix
    // -----------------------------------------------------------------

    // Rendering opaque objects
    glMatrixMode(GL_MODELVIEW); // Ensure this is set after projection

    // Setup for 3D opaque objects (culling, blending off, normalize on)
    if (cameraMode != 0) {
        glDisable(GL_BLEND);
        glEnable(GL_CULL_FACE);
        glCullFace(GL_BACK);
        glEnable(GL_NORMALIZE); // Enable normalization for correct normals after scaling
    } else { // Setup for 2D objects (culling and blending usually off)
        glDisable(GL_CULL_FACE);
        glDisable(GL_BLEND);
        // Note: GL_NORMALIZE should ideally be enabled once in initLighting()
        // and stay enabled, as it affects all transformations.
    }

    drawBoardTopFaces();
    drawBoardNumbers();
    drawBordersAndDividers();
    drawLadders();
    drawSnakes();
    drawPlayers();

    // Rendering transparent objects (only in 3D modes)
    if (cameraMode != 0) {
        glDisable(GL_CULL_FACE); // Disable culling to draw all faces of transparent objects
        glEnable(GL_BLEND);      // Enable blending for transparent objects
        glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA); // Standard alpha blending
        drawBoardTransparentFaces(0.3f);
    }

    glutSwapBuffers();
}


void updatePlayer() {
    if (gameWon) return;

    playerPos[playerTurn] += diceRoll;
    if (playerPos[playerTurn] >= TOTAL_TILES - 1) {
        playerPos[playerTurn] = TOTAL_TILES - 1;
        gameWon = true;
        winner = playerTurn;
        std::cout << "Player " << (winner + 1) << " wins!!!" << std::endl;
        return;
    }

    for (int i = 0; i < laddersStart.size(); i++) {
        if (playerPos[playerTurn] == laddersStart[i]) {
            playerPos[playerTurn] = laddersEnd[i];
        }
    }

    for (int i = 0; i < snakesStart.size(); i++) {
        if (playerPos[playerTurn] == snakesStart[i]) {
            playerPos[playerTurn] = snakesEnd[i];
        }
        glutPostRedisplay();
    }
    glutPostRedisplay();

    playerTurn = 1 - playerTurn;
}

void keyboard(unsigned char key, int x, int y) {
    if (key == ' ' && !gameWon) {
        diceRoll = rand() % 6 + 1;
        int startPos = playerPos[playerTurn];
        int tempPos = startPos + diceRoll;

        std::string info = "Player " + std::to_string(playerTurn + 1) +
                                         " rolled a " + std::to_string(diceRoll) +
                                         " and moved to tile " + std::to_string(tempPos + 1);

        bool jumped = false;
        for (int i = 0; i < laddersStart.size(); i++) {
            if (tempPos == laddersStart[i]) {
                tempPos = laddersEnd[i];
                info += ", climbed a ladder to tile " + std::to_string(tempPos + 1);
                jumped = true;
                break;
            }
        }

        if (!jumped) {
            for (int i = 0; i < snakesStart.size(); i++) {
                if (tempPos == snakesStart[i]) {
                    tempPos = snakesEnd[i];
                    info += ", slid down a snake to tile " + std::to_string(tempPos + 1);
                    break;
                }
            }
        }

        std::cout << info << std::endl;
        playerPos[playerTurn] = tempPos;

        if (playerPos[playerTurn] >= TOTAL_TILES - 1) {
            playerPos[playerTurn] = TOTAL_TILES - 1;
            gameWon = true;
            std::cout << "Player " << (playerTurn + 1) << " wins the game!" << std::endl;
        } else {
            playerTurn = (playerTurn + 1) % numPlayers;
        }

        glutPostRedisplay();
    }

    if (key == 'v' || key == 'V') {
        cameraMode = (cameraMode + 1) % 3; // Cycle through 0, 1, 2

        if (cameraMode == 1) { // If entering isometric mode (view 2)
            cameraDistanceZ = 800.0f;
            useCenterCamera = false;
            rotateX = 75.0f; // Reset isometric rotation
            rotateY = 0.0f;
            // --- AKTIFKAN ROTASI OTOMATIS X SAAT MASUK MODE 1 ---
            observerAutoRotateX = true;
            rotationControlMode = 0; // Set mode ke otomatis
            rotatingObserverWithMouse = false; // Pastikan drag mouse mati
            animationDirectionX = 1.0f; // Set arah awal ke atas (untuk animasi awal)
            // -----------------------------------------------------
        } else if (cameraMode == 2) { // If entering walkthrough mode (view 3)
            // Ketika masuk mode walkthrough, inisialisasi kamera walkthrough ke posisi default
            walkthroughCamX = getCellX(0) + CELL_SIZE / 2.0f; // Start at center of tile 0
            walkthroughCamY = getCellY(0) + CELL_SIZE / 2.0f;
            walkthroughCamZ = 10.0f; // Eye level height (sesuaikan jika terlalu rendah/tinggi)
            walkthroughCamYaw = 0.0f; // Look right

            // --- INI ADALAH PERUBAHAN UTAMA: Atur pitch sedikit ke bawah ---
            walkthroughCamPitch = -15.0f; // Nilai negatif akan membuat kamera melihat ke bawah.
                                          // Anda bisa mencoba nilai lain seperti -10.0f, -20.0f, dll.
                                          // Nilai awal Anda 0.0f, ini yang menyebabkan tidak ada kemiringan.
            // -----------------------------------------------------------------

            // Pastikan ketinggian observer visual juga disetel saat masuk mode ini
            observerZ = 30.0f; // Tinggi objek observer
            // --- HENTIKAN SEMUA ROTASI SAAT MASUK MODE 2 ---
            observerAutoRotateX = false;
            rotatingObserverWithMouse = false;
            rotationControlMode = 2; // Set mode ke berhenti
            // -----------------------------------------------
        } else { // cameraMode == 0 (2D Ortho)
            // --- HENTIKAN SEMUA ROTASI SAAT MASUK MODE 0 ---
            observerAutoRotateX = false;
            rotatingObserverWithMouse = false;
            rotationControlMode = 2; // Set mode ke berhenti
            // -----------------------------------------------
        }
        reshape(glutGet(GLUT_WINDOW_WIDTH), glutGet(GLUT_WINDOW_HEIGHT));
        glutPostRedisplay();
    }

    if (key == 'c' || key == 'C') {
        if (cameraMode == 1) { // Only toggle center camera in isometric mode
            useCenterCamera = !useCenterCamera;
        }
        glutPostRedisplay();
    }

    // --- KONTROL LAMPU: Tombol 1, 2, 3 ---
    if (key == '1') {
        ambient_on = !ambient_on;
        std::cout << "Ambient Light: " << (ambient_on ? "ON" : "OFF") << std::endl;
        glutPostRedisplay();
    } else if (key == '2') {
        diffuse_on = !diffuse_on;
        std::cout << "Diffuse Light: " << (diffuse_on ? "ON" : "OFF") << std::endl;
        glutPostRedisplay();
    } else if (key == '3') {
        specular_on = !specular_on;
        std::cout << "Specular Light: " << (specular_on ? "ON" : "OFF") << std::endl;
        glutPostRedisplay();
    }
    // ------------------------------------

    // KONTROL PERGERAKAN OBSERVER (WASD)
    // Ini berlaku di SEMUA mode kamera.
    float observerMoveSpeed = 10.0f; // Sesuaikan kecepatan gerak observer
    switch (key) {
        case 'w': case 'W': observerY += observerMoveSpeed; break;
        case 's': case 'S': observerY -= observerMoveSpeed; break;
        case 'a': case 'A': observerX -= observerMoveSpeed; break;
        case 'd': case 'D': observerX += observerMoveSpeed; break;
    }
    // Pastikan objek observer tidak keluar dari papan
    clampObserverPosition(); // Ini akan meng-clamp observerX, observerY

    // --- KONTROL KAMERA UNTUK MODE ISOMETRIC (VIEW 1) ---
    // Hanya aktif jika cameraMode == 1 DAN !useCenterCamera
    if (cameraMode == 1 && !useCenterCamera) {
        switch (key) {
            case 'i': case 'I': rotateX += 5; break;
            case 'k': case 'K': rotateX -= 5; break;
            case 'j': case 'J': rotateY += 5; break;
            case 'l': case 'L': rotateY -= 5; break;
            case 'q': case 'Q': cameraDistanceZ = std::max(50.0f, cameraDistanceZ - 20.0f); break;
            case 'e': case 'E': cameraDistanceZ = std::min(1000.0f, cameraDistanceZ + 20.0f); break;
        }
    }

    // --- KONTROL KAMERA UNTUK MODE WALKTHROUGH (VIEW 2) ---
    // Hanya aktif saat cameraMode == 2
    if (cameraMode == 2) {
        float cameraRotateSpeed = 2.0f; // Kecepatan rotasi kamera walkthrough
        switch (key) {
            case 'i': case 'I': // Look Up (mengurangi pitch)
                walkthroughCamPitch += cameraRotateSpeed;
                if (walkthroughCamPitch > 89.0f) walkthroughCamPitch = 89.0f;
                break;
            case 'k': case 'K': // Look Down (menambah pitch)
                walkthroughCamPitch -= cameraRotateSpeed;
                if (walkthroughCamPitch < -89.0f) walkthroughCamPitch = -89.0f;
                break;
            case 'j': case 'J': // Rotate Left (mengurangi yaw)
                walkthroughCamYaw -= cameraRotateSpeed;
                // Pastikan yaw tetap dalam rentang 0-360
                if (walkthroughCamYaw < 0.0f) walkthroughCamYaw += 360.0f;
                break;
            case 'l': case 'L': // Rotate Right (menambah yaw)
                walkthroughCamYaw += cameraRotateSpeed;
                // Pastikan yaw tetap dalam rentang 0-360
                if (walkthroughCamYaw > 360.0f) walkthroughCamYaw -= 360.0f;
                break;
        }
    }

    glutPostRedisplay();
}

void specialKeys(int key, int x, int y) {
    if (cameraMode == 2) { // Navigation for walkthrough mode
        float moveSpeed = 5.0f;
        float rotateSpeed = 2.0f;

        switch (key) {
            case GLUT_KEY_UP:
                // Gerakkan kamera walkthrough maju (berdasarkan arah yaw saat ini)
                walkthroughCamX += cos(walkthroughCamYaw * M_PI / 180.0f) * moveSpeed;
                walkthroughCamY += sin(walkthroughCamYaw * M_PI / 180.0f) * moveSpeed;
                break;
            case GLUT_KEY_DOWN:
                // Gerakkan kamera walkthrough mundur
                walkthroughCamX -= cos(walkthroughCamYaw * M_PI / 180.0f) * moveSpeed;
                walkthroughCamY -= sin(walkthroughCamYaw * M_PI / 180.0f) * moveSpeed;
                break;
            case GLUT_KEY_LEFT:
                // Putar kamera walkthrough ke kiri (mengurangi yaw)
                walkthroughCamYaw += rotateSpeed; // Perhatikan: ini sekarang menambah yaw untuk putar kiri
                // Pastikan yaw tetap dalam rentang 0-360
                if (walkthroughCamYaw >= 360.0f) walkthroughCamYaw -= 360.0f;
                break;
            case GLUT_KEY_RIGHT:
                // Putar kamera walkthrough ke kanan (menambah yaw)
                walkthroughCamYaw -= rotateSpeed; // Perhatikan: ini sekarang mengurangi yaw untuk putar kanan
                // Pastikan yaw tetap dalam rentang 0-360
                if (walkthroughCamYaw < 0.0f) walkthroughCamYaw += 360.0f;
                break;
        }

        glutPostRedisplay();
    }
}


void init() {
    glClearColor(1, 1, 1, 1);
    glEnable(GL_DEPTH_TEST);
    glEnable(GL_CULL_FACE); // Always enable culling
    glCullFace(GL_BACK);    // Cull back-facing polygons by default

    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluOrtho2D(0, COLS * CELL_SIZE, 0, ROWS * CELL_SIZE);
    srand(time(0));
}


int main(int argc, char** argv) {
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB | GLUT_DEPTH);
    glutInitWindowSize(COLS * CELL_SIZE, ROWS * CELL_SIZE);
    glutCreateWindow("Ular Tangga - OpenGL");

    // --- Panggil fungsi inisialisasi pencahayaan di sini ---
    initLighting();
    // --------------------------------------------------------

    initCameraPositions();
    init(); // Pastikan initGame() dan setupGL() dipanggil di dalam init() jika itu strukturnya
    glutDisplayFunc(display);
    glutReshapeFunc(reshape);
    glutKeyboardFunc(keyboard);
    glutSpecialFunc(specialKeys);
    glutMouseFunc(mouse); // Untuk klik mouse
    glutMotionFunc(motion); // Untuk drag mouse
    glutTimerFunc(0, update, 0); // Untuk animasi // Register special key callback
    glutMainLoop();
    return 0;
}

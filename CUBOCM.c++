#include <SPI.h>
#include <Adafruit_GFX.h>
#include <Adafruit_GC9A01A.h>
#include <math.h>

// =========================
// PINOS
// =========================

#define TFT_CS    5
#define TFT_DC    1
#define TFT_RST   0
#define TFT_MOSI  4
#define TFT_SCLK  2

// =========================
// DISPLAY
// =========================

Adafruit_GC9A01A tft(
  TFT_CS,
  TFT_DC,
  TFT_MOSI,
  TFT_SCLK,
  TFT_RST
);

// =========================
// CORES
// =========================

#define BLACK 0x0000
#define WHITE 0xFFFF
#define CYAN  0x07FF

// =========================
// CONFIGURAÇÃO
// =========================

#define SCREEN_WIDTH  240
#define SCREEN_HEIGHT 240

#define CUBE_SIZE 55

float angleX = 0;
float angleY = 0;
float angleZ = 0;

// =========================
// VÉRTICES DO CUBO
// =========================

float vertices[8][3] =
{
  {-1, -1, -1},
  { 1, -1, -1},
  { 1,  1, -1},
  {-1,  1, -1},

  {-1, -1,  1},
  { 1, -1,  1},
  { 1,  1,  1},
  {-1,  1,  1}
};

// =========================
// CONEXÕES DO CUBO
// =========================

int edges[12][2] =
{
  {0,1},
  {1,2},
  {2,3},
  {3,0},

  {4,5},
  {5,6},
  {6,7},
  {7,4},

  {0,4},
  {1,5},
  {2,6},
  {3,7}
};

// =========================
// POSIÇÕES ANTERIORES
// =========================

int previousX[8];
int previousY[8];

bool hasPreviousFrame = false;

// =========================
// DESENHAR LINHAS
// =========================

void drawCube(int x[], int y[], uint16_t color)
{
  for (int i = 0; i < 12; i++)
  {
    int p1 = edges[i][0];
    int p2 = edges[i][1];

    tft.drawLine(
      x[p1],
      y[p1],
      x[p2],
      y[p2],
      color
    );
  }
}

// =========================
// CALCULAR CUBO ROTACIONADO
// =========================

void calculateCube(int projectedX[], int projectedY[])
{
  for (int i = 0; i < 8; i++)
  {
    float x = vertices[i][0] * CUBE_SIZE;
    float y = vertices[i][1] * CUBE_SIZE;
    float z = vertices[i][2] * CUBE_SIZE;

    // =========================
    // ROTAÇÃO X
    // =========================

    float y1 =
      y * cos(angleX) -
      z * sin(angleX);

    float z1 =
      y * sin(angleX) +
      z * cos(angleX);

    // =========================
    // ROTAÇÃO Y
    // =========================

    float x2 =
      x * cos(angleY) +
      z1 * sin(angleY);

    float z2 =
      -x * sin(angleY) +
      z1 * cos(angleY);

    // =========================
    // ROTAÇÃO Z
    // =========================

    float x3 =
      x2 * cos(angleZ) -
      y1 * sin(angleZ);

    float y3 =
      x2 * sin(angleZ) +
      y1 * cos(angleZ);

    // =========================
    // PROJEÇÃO 3D -> 2D
    // =========================

    float distance = 180;

    float scale =
      distance /
      (distance + z2);

    projectedX[i] =
      SCREEN_WIDTH / 2 +
      x3 * scale;

    projectedY[i] =
      SCREEN_HEIGHT / 2 +
      y3 * scale;
  }
}

// =========================
// SETUP
// =========================

void setup()
{
  Serial.begin(115200);

  tft.begin();

  tft.setRotation(0);

  tft.fillScreen(BLACK);

  // Fundo fixo
  tft.setTextColor(WHITE);
  tft.setTextSize(2);

  tft.setCursor(65, 15);
  tft.println("3D CUBE");

  tft.setTextColor(CYAN);
  tft.setTextSize(1);

  tft.setCursor(52, 220);
  tft.println("ESP32-C3 + GC9A01");
}

// =========================
// LOOP
// =========================

void loop()
{
  int currentX[8];
  int currentY[8];

  // =========================
  // APAGAR FRAME ANTERIOR
  // =========================

  if (hasPreviousFrame)
  {
    drawCube(
      previousX,
      previousY,
      BLACK
    );
  }

  // =========================
  // CALCULAR NOVA POSIÇÃO
  // =========================

  calculateCube(
    currentX,
    currentY
  );

  // =========================
  // DESENHAR NOVO FRAME
  // =========================

  drawCube(
    currentX,
    currentY,
    CYAN
  );

  // =========================
  // SALVAR FRAME ATUAL
  // =========================

  for (int i = 0; i < 8; i++)
  {
    previousX[i] = currentX[i];
    previousY[i] = currentY[i];
  }

  hasPreviousFrame = true;

  // =========================
  // ATUALIZAR ÂNGULOS
  // =========================

  angleX += 0.025;
  angleY += 0.030;
  angleZ += 0.015;

  // Evitar valores muito grandes

  if (angleX >= TWO_PI)
    angleX = 0;

  if (angleY >= TWO_PI)
    angleY = 0;

  if (angleZ >= TWO_PI)
    angleZ = 0;

  // Velocidade da animação

  delay(16);
}

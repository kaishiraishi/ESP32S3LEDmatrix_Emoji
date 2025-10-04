#include <Adafruit_GFX.h>
#include <Adafruit_NeoMatrix.h>
#include <Adafruit_NeoPixel.h>

// ==== ハードウェア設定 ====
#define LED_PIN   14
#define W 8
#define H 8
#define NUM_LEDS (W*H)

// NeoPixelの型（WS2812B / GRB / 800kHz）
#define PIXEL_TYPE (NEO_GRB + NEO_KHZ800)

// ==== 全体の明るさ（0–255） ====
#define GLOBAL_BRIGHTNESS  50

// 配線レイアウト：左上原点・行優先・ジグザグ（蛇行）
Adafruit_NeoMatrix matrix(
  W, H, LED_PIN,
  NEO_MATRIX_TOP + NEO_MATRIX_LEFT + NEO_MATRIX_ROWS + NEO_MATRIX_ZIGZAG,
  PIXEL_TYPE
);

// ==== 修正済みの画像データ ====
// 64ピクセル分の [R, G, B] データ
const uint8_t imageData[NUM_LEDS][3] = {
{0, 0, 0}, {0, 0, 0}, {0, 0, 0}, {0, 0, 0}, {0, 0, 0}, {0, 0, 0}, {0, 0, 0}, {0, 0, 0},
{0, 0, 0}, {255, 255, 0}, {0, 0, 0}, {0, 0, 0}, {255, 255, 0}, {255, 255, 0}, {255, 255, 0}, {0, 0, 0},
{0, 0, 0}, {255, 255, 0}, {255, 255, 0}, {255, 255, 0}, {0, 0, 0}, {0, 0, 0}, {0, 0, 0}, {255, 255, 0},
{255, 255, 0}, {0, 0, 0}, {0, 0, 0}, {0, 0, 0}, {0, 0, 0}, {0, 0, 0}, {0, 0, 0}, {0, 0, 0},
{0, 0, 0}, {0, 0, 0}, {0, 0, 0}, {0, 0, 0}, {0, 0, 0}, {0, 0, 0}, {0, 0, 0}, {255, 255, 0},
{255, 255, 0}, {0, 0, 0}, {0, 0, 0}, {0, 0, 0}, {0, 0, 0}, {255, 255, 0}, {0, 0, 0}, {0, 0, 0},
{0, 0, 0}, {255, 255, 0}, {0, 0, 0}, {255, 255, 0}, {0, 0, 0}, {0, 0, 0}, {255, 255, 0}, {0, 0, 0},
{0, 0, 0}, {0, 0, 0}, {0, 0, 0}, {0, 0, 0}, {0, 0, 0}, {0, 0, 0}, {0, 0, 0}, {0, 0, 0}
};


void setup() {
  matrix.begin();
  matrix.setBrightness(GLOBAL_BRIGHTNESS);
  matrix.fillScreen(0); // 画面を一度クリア

  // 配列のデータをマトリックスに描画
  for (int y = 0; y < H; y++) {
    for (int x = 0; x < W; x++) {
      // 2次元座標(x, y)を1次元配列のインデックスに変換
      int index = y * W + x;
      
      // 配列からR, G, Bの値を取得
      uint8_t r = imageData[index][0];
      uint8_t g = imageData[index][1];
      uint8_t b = imageData[index][2];
      
      // ピクセルを描画
      matrix.drawPixel(x, y, matrix.Color(r, g, b));
    }
  }
  
  // 描画内容をマトリックスに反映
  matrix.show();
}

void loop() {
  // setup()で一度描画するだけなので、loop()は空でOK
}
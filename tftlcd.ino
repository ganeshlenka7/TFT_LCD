#include <Adafruit_GFX.h>
#include <MCUFRIEND_kbv.h>

// LCD Pin Definitions
#define LCD_RESET A4
#define LCD_CS    A3
#define LCD_CD    A2
#define LCD_WR    A1
#define LCD_RD    A0

// Color Palette
#define COLOR_BLACK       0x0000
#define COLOR_WHITE       0xFFFF
#define COLOR_RED_YOUTUBE 0xF800
#define COLOR_YELLOW      0xFFE0
#define COLOR_GREY        0x8410 // A medium grey for the 'Subscribed' button
#define COLOR_LIGHT_GREY  0xC618

// Global object for the TFT display
MCUFRIEND_kbv tft;

void setup() {
  Serial.begin(9600);

  // Initialize the TFT display
  tft.reset();
  uint16_t identifier = tft.readID();
  if (identifier == 0x0) identifier = 0x9486; // Default to common ID if read fails
  tft.begin(identifier);
  tft.setRotation(1); // Use landscape mode

  // Run the animation sequence
  playAnimationSequence();
}

void loop() {
  // The animation runs only once in setup(), so the loop is empty.
}

/**
 * @brief Plays the entire animation sequence in order.
 */
void playAnimationSequence() {
  showIntroScene();
  delay(2000);

  showLikeScene();
  delay(1500);

  showShareScene();
  delay(1500);

  showSubscribeScene();
}

//================================================================
// SCENE FUNCTIONS
//================================================================

/**
 * @brief Displays the YouTube logo and channel name.
 */
void showIntroScene() {
  tft.fillScreen(COLOR_BLACK);
  int screenW = tft.width();
  int screenH = tft.height();

  drawYouTubeLogo(screenW / 2, screenH / 2 - 40, 120, 80);

  tft.setTextColor(COLOR_WHITE);
  tft.setTextSize(4);
  centerText("Ecempire7", screenH / 2 + 50);
}

/**
 * @brief Displays the "Like" icon and text.
 */
void showLikeScene() {
  tft.fillScreen(COLOR_BLACK);
  int screenW = tft.width();
  int screenH = tft.height();
  
  // **** CHANGE: Now calls the new drawHeartIcon function with a red color ****
  drawHeartIcon(screenW / 2 - 70, screenH / 2, 35, COLOR_RED_YOUTUBE);
  
  tft.setTextColor(COLOR_WHITE);
  tft.setTextSize(4);
  tft.setCursor(screenW / 2 - 20, screenH / 2 - 15);
  tft.print("Like");
}

/**
 * @brief Displays the "Share" icon and text.
 */
void showShareScene() {
    tft.fillScreen(COLOR_BLACK);
    int screenW = tft.width();
    int screenH = tft.height();

    drawShareIcon(screenW / 2 - 80, screenH / 2 - 20, 40, COLOR_WHITE);

    tft.setTextColor(COLOR_WHITE);
    tft.setTextSize(4);
    tft.setCursor(screenW / 2 - 15, screenH / 2 - 15);
    tft.print("Share");
}


/**
 * @brief Displays the interactive subscribe button animation.
 */
void showSubscribeScene() {
  tft.fillScreen(COLOR_BLACK);
  int screenW = tft.width();
  int screenH = tft.height();
  int btnW = 180;
  int btnH = 50;
  int btnX = (screenW - btnW) / 2;
  int btnY = (screenH - btnH) / 2;
  int handStartX = screenW;
  int handEndY = btnY + btnH;
  int handTargetX = btnX + btnW - 30;

  // 1. Draw Subscribe Button (Red with white text)
  tft.fillRoundRect(btnX, btnY, btnW, btnH, 8, COLOR_RED_YOUTUBE);
  tft.setTextColor(COLOR_WHITE);
  tft.setTextSize(3);
  centerText("SUBSCRIBE", btnY + 18);

  // 2. Animate hand moving in
  for (int x = handStartX; x > handTargetX; x -= 5) {
    if (x < handStartX) {
        tft.fillRect(x + 5, handEndY - 21, 24, 22, COLOR_BLACK);
    }
    drawHandCursor(x, handEndY, 20, COLOR_WHITE);
    delay(20);
  }
  delay(500);
  
  // 3. Animate the click
  tft.fillRect(handTargetX - 1, handEndY - 21, 24, 22, COLOR_BLACK);
  drawHandCursor(handTargetX, handEndY - 5, 20, COLOR_WHITE);
  delay(150);
  
  // 4. Change button to "SUBSCRIBED"
  // **** CHANGE: Swapped to a white button with red text ****
  tft.fillRoundRect(btnX, btnY, btnW, btnH, 8, COLOR_WHITE);
  tft.setTextColor(COLOR_RED_YOUTUBE);
  tft.setTextSize(3);
  centerText("SUBSCRIBED", btnY + 18);
  delay(500);
  
  // 5. Draw Bell, then show hand moving to it
  int bellX = btnX + btnW + 25;
  int bellY = btnY + btnH / 2;
  drawBell(bellX, bellY, 18, COLOR_LIGHT_GREY);
  delay(500);

  drawHandCursor(bellX, handEndY, 20, COLOR_WHITE);
  delay(500);
  
  // Animate bell ring click
  tft.fillRect(bellX - 1, handEndY - 21, 24, 22, COLOR_BLACK);
  drawHandCursor(bellX, handEndY - 5, 20, COLOR_WHITE);
  delay(150);

  for (int i = 0; i < 3; i++) {
    drawBell(bellX, bellY, 18, COLOR_YELLOW);
    delay(200);
    drawBell(bellX, bellY, 18, COLOR_LIGHT_GREY);
    delay(200);
  }
  drawBell(bellX, bellY, 18, COLOR_YELLOW);
}

//================================================================
// DRAWING HELPER FUNCTIONS
//================================================================

/**
 * @brief Draws a YouTube logo centered at (x, y).
 */
void drawYouTubeLogo(int16_t x, int16_t y, int16_t w, int16_t h) {
  tft.fillRoundRect(x - w / 2, y - h / 2, w, h, 15, COLOR_RED_YOUTUBE);
  int16_t triW = w / 3;
  int16_t triH = h / 2;
  int16_t triX = x - triW / 2 + 5;
  int16_t triY = y;
  tft.fillTriangle(
    triX, triY - triH / 2,
    triX, triY + triH / 2,
    triX + triW, triY,
    COLOR_WHITE
  );
}

/**
 * @brief Draws a heart 'Like' icon. ❤
 */
void drawHeartIcon(int16_t x, int16_t y, int16_t size, uint16_t color) {
    int16_t radius = size / 4;
    int16_t topY = y - radius;
    // Draw the two top circles (lobes)
    tft.fillCircle(x + radius, topY, radius, color);
    tft.fillCircle(x - radius, topY, radius, color);
    // Draw the bottom triangle to complete the shape
    tft.fillTriangle(
        x - size / 2, topY,      // Left corner
        x + size / 2, topY,      // Right corner
        x, y + size / 2,         // Bottom point
        color
    );
}


/**
 * @brief Draws a 'Share' icon.
 */
void drawShareIcon(int16_t x, int16_t y, int16_t size, uint16_t color) {
    int s = size / 4; // Scale factor
    tft.fillCircle(x, y + s, s / 2, color);
    tft.fillCircle(x + s * 3, y, s / 2, color);
    tft.fillCircle(x + s * 3, y + s * 2, s / 2, color);
    tft.drawLine(x, y + s, x + s * 3, y, color);
    tft.drawLine(x, y + s, x + s * 3, y + s * 2, color);
}

/**
 * @brief Draws a hand cursor icon.
 */
void drawHandCursor(int16_t x, int16_t y, int16_t size, uint16_t color) {
  int s = size / 4; // Scale factor
  tft.fillRoundRect(x, y - size, s, s * 2, s/2, color);
  tft.fillRoundRect(x + s, y - size + s, s * 3, s * 3, s, color);
  tft.fillRoundRect(x + s*3, y - size + s*2, s, s, s/2, color);
}

/**
 * @brief Draws a notification bell icon.
 */
void drawBell(int16_t x, int16_t y, int16_t size, uint16_t color) {
  int s = size / 4;
  int topY = y - size / 2;
  tft.fillCircle(x, topY, size / 2, color);
  tft.fillRect(x - size / 2, topY, size, size / 2 + 1, color);
  tft.fillRect(x - size/2 - s/2, y, size + s, s, color);
  tft.fillCircle(x, y + s, s/2, color);
}

/**
 * @brief Calculates the position to center text and prints it.
 */
void centerText(const char *text, int y) {
  int16_t x1, y1;
  uint16_t w, h;
  tft.getTextBounds(text, 0, 0, &x1, &y1, &w, &h);
  int x = (tft.width() - w) / 2;
  tft.setCursor(x, y);
  tft.print(text);
}
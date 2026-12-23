#include "onboard.h"

lv_display_t *display = nullptr;

//  display

static SPISettings lcdSpiSettings(void) {
  return SPISettings(LCD_SPI_HZ, MSBFIRST, SPI_MODE0);
}

static uint32_t lvTick(void) { return millis(); }

static void lcdSendCommand(lv_display_t *disp, const uint8_t *cmd,
                           size_t cmdSize, const uint8_t *param,
                           size_t paramSize) {
  (void)disp;
  SPI.beginTransaction(lcdSpiSettings());
  digitalWrite(LCD_CS, LOW);
  digitalWrite(LCD_DC, LOW);
  SPI.writeBytes(const_cast<uint8_t *>(cmd), cmdSize);
  if (paramSize > 0) {
    digitalWrite(LCD_DC, HIGH);
    SPI.writeBytes(const_cast<uint8_t *>(param), paramSize);
  }
  digitalWrite(LCD_CS, HIGH);
  SPI.endTransaction();
}

// Blocking transfer. If you move this to DMA later, keep the transaction open
// and call lv_display_flush_ready() from the transfer-complete callback.
static void lcdSendColor(lv_display_t *disp, const uint8_t *cmd, size_t cmdSize,
                         uint8_t *pixels, size_t pixelBytes) {
  SPI.beginTransaction(lcdSpiSettings());
  digitalWrite(LCD_CS, LOW);
  digitalWrite(LCD_DC, LOW);
  SPI.writeBytes(const_cast<uint8_t *>(cmd), cmdSize);
  digitalWrite(LCD_DC, HIGH);
  SPI.writeBytes(pixels, pixelBytes);
  digitalWrite(LCD_CS, HIGH);
  SPI.endTransaction();
  lv_display_flush_ready(disp);
}

alignas(4) static uint8_t drawBuffer[LCD_WIDTH * LCD_BUF_LINES * 2]; // RGB565

static bool displaySetup(void) {
  // LCD_DOUT is not connected on this board, so MISO must be -1.
  SPI.begin(LCD_SCK, -1, LCD_MOSI, LCD_CS);

  pinMode(LCD_CS, OUTPUT);
  pinMode(LCD_DC, OUTPUT);
  pinMode(LCD_RST, OUTPUT);
  pinMode(LCD_BL, OUTPUT);
  digitalWrite(LCD_CS, HIGH);
  digitalWrite(LCD_BL, LOW); // stay dark until the first frame is drawn

  // The driver sends its own init sequence but does not toggle reset.
  digitalWrite(LCD_RST, LOW);
  delay(10);
  digitalWrite(LCD_RST, HIGH);
  delay(120);

  lv_init();
  lv_tick_set_cb(lvTick);

  display = lv_st7789_create(LCD_WIDTH, LCD_HEIGHT, LV_LCD_FLAG_NONE,
                             lcdSendCommand, lcdSendColor);
  if (display == nullptr)
    return false;

  lv_st7789_set_gap(display, LCD_GAP_X, LCD_GAP_Y);

  // Panel wants high-byte-first on SPI; LVGL does the swapping for us,
  // so lcdSendColor must NOT swap again.
  lv_display_set_color_format(display, LV_COLOR_FORMAT_RGB565_SWAPPED);

  // If the image looks like a photo negative, add:
  //   lv_st7789_set_invert(display, false);
  // If red and blue are swapped, rebuild with LV_LCD_FLAG_BGR instead --
  // that lands in MADCTL and cannot be changed afterwards.

  lv_display_set_buffers(display, drawBuffer, nullptr, sizeof(drawBuffer),
                         LV_DISPLAY_RENDER_MODE_PARTIAL);
  return true;
}

// -------------------------------------------------------------------- touch

static bool touchWriteReg(uint8_t reg, uint8_t value) {
  Wire.beginTransmission(TOUCH_I2C_ADDR);
  Wire.write(reg);
  Wire.write(value);
  return Wire.endTransmission() == 0;
}

static bool touchReadRegs(uint8_t reg, uint8_t *out, size_t len) {
  Wire.beginTransmission(TOUCH_I2C_ADDR);
  Wire.write(reg);
  if (Wire.endTransmission(false) != 0)
    return false;
  if (Wire.requestFrom((uint8_t)TOUCH_I2C_ADDR, (uint8_t)len) != len)
    return false;
  for (size_t i = 0; i < len; i++)
    out[i] = Wire.read();
  return true;
}

static void touchSetup(void) {
  Wire.begin(SHARED_SDA, SHARED_SCL, I2C_HZ);

  pinMode(TOUCH_RST, OUTPUT);
  pinMode(TOUCH_INT, INPUT_PULLUP);
  digitalWrite(TOUCH_RST, LOW);
  delay(10);
  digitalWrite(TOUCH_RST, HIGH);
  delay(50);

  // Without this the controller auto-sleeps and stops answering I2C polls
  // a few seconds after the last touch.
  touchWriteReg(0xEC, 0x00);
}

// Register map: 0x01 gesture, 0x02 finger count, 0x03/0x04 X, 0x05/0x06 Y.
// One burst from 0x01 keeps X and Y from different frames.
static void touchRead(lv_indev_t *indev, lv_indev_data_t *data) {
  (void)indev;
  uint8_t b[6];

  if (!touchReadRegs(0x01, b, sizeof(b)) || (b[1] & 0x0F) == 0) {
    data->state = LV_INDEV_STATE_RELEASED;
    return;
  }

  // Touch panel is bonded to the glass, so these already map to 0..239 /
  // 0..279 -- the display's 20-row RAM gap must not be added here.
  data->point.x = ((uint16_t)(b[2] & 0x0F) << 8) | b[3];
  data->point.y = ((uint16_t)(b[4] & 0x0F) << 8) | b[5];
  if (data->point.x >= LCD_WIDTH)
    data->point.x = LCD_WIDTH - 1;
  if (data->point.y >= LCD_HEIGHT)
    data->point.y = LCD_HEIGHT - 1;
  data->state = LV_INDEV_STATE_PRESSED;
}

static void touchRegister(void) {
  lv_indev_t *indev = lv_indev_create();
  lv_indev_set_type(indev, LV_INDEV_TYPE_POINTER);
  lv_indev_set_read_cb(indev, touchRead);
  lv_indev_set_display(indev, display);
}

// --------------------------------------------------------------------- init

bool onboard_setup(void) {
  if (!displaySetup())
    return false;
  touchSetup();
  touchRegister();

  lv_timer_handler();         // first frame, backlight still off
  digitalWrite(LCD_BL, HIGH); // use analogWrite()/LEDC to fade instead
  return true;
}

static void setDisplayRotation(lv_display_rotation_t rotation)
{
    lv_display_set_rotation(display, rotation);

    switch (rotation) {
    case LV_DISPLAY_ROTATION_90:
    case LV_DISPLAY_ROTATION_270:
        lv_st7789_set_gap(display, 20, 0);
        break;

    case LV_DISPLAY_ROTATION_0:
    case LV_DISPLAY_ROTATION_180:
    default:
        lv_st7789_set_gap(display, 0, 20);
        break;
    }
}
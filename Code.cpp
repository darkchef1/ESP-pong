#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

#define LEFT_BTN  0
#define RIGHT_BTN 1
#define MID_BTN   20
#define PRESSED   LOW

#define OLED_SDA 7
#define OLED_SCK 5

#define W 128
#define H 64
#define PAD_W 20
#define PAD_H 2
#define TOP_Y 2
#define BOT_Y 60
#define BALL 3
#define NET_Y 32

Adafruit_SSD1306 oled(W, H, &Wire, -1);

int px, cx;
float bx, by, vx, vy;
int me, cpu, rally;
int cpuAim = W / 2;
int cpuLag = 0;
bool playing = false;
bool midWasDown = false;

void scores() {
  oled.setTextSize(1);
  oled.setTextColor(SSD1306_WHITE);
  oled.setCursor(122, 22); oled.print(cpu);
  oled.setCursor(122, 35); oled.print(me);
}

void draw() {
  oled.clearDisplay();
  for (int x = 0; x < W; x += 8) oled.drawFastHLine(x, NET_Y, 4, SSD1306_WHITE);
  oled.fillRect(cx, TOP_Y, PAD_W, PAD_H, SSD1306_WHITE);
  oled.fillRect(px, BOT_Y, PAD_W, PAD_H, SSD1306_WHITE);
  oled.fillRect(bx, by, BALL, BALL, SSD1306_WHITE);
  scores();
  oled.display();
}

void screen(const char *txt, uint8_t size) {
  oled.clearDisplay();
  oled.setTextColor(SSD1306_WHITE);
  oled.setTextSize(size);
  oled.setCursor((W - strlen(txt) * 6 * size) / 2, 14);
  oled.print(txt);
  oled.setTextSize(1);
  oled.setCursor(7, 50);
  oled.print("press middle button");
  oled.display();
}

void serve(int dir) {
  bx = W / 2 - 1; by = NET_Y - 1;
  vx = random(3, 9) / 10.0;
  if (random(2)) vx = -vx;
  vy = dir;
  rally = 0;
  draw();
  delay(600);
}

void cpuThink() {
  if (vy >= 0) return;
  float t = (by - (TOP_Y + PAD_H)) / -vy;
  float x = bx + vx * t;
  float span = W - BALL;
  while (x < 0 || x > span) x = x < 0 ? -x : 2 * span - x;
  int miss = (by - TOP_Y) / 6;
  cpuAim = x + 1 + random(-miss, miss + 1);
}

void gameStep() {
  if (digitalRead(LEFT_BTN) == PRESSED)  px -= 3;
  if (digitalRead(RIGHT_BTN) == PRESSED) px += 3;
  px = constrain(px, 0, W - PAD_W);

  if (++cpuLag >= 8) { cpuLag = 0; cpuThink(); }
  cx += constrain(cpuAim - (cx + PAD_W / 2), -2, 2);
  cx = constrain(cx, 0, W - PAD_W);

  float lastTop = by;
  bx += vx; by += vy;
  if (bx < 0)        { bx = -bx; vx = -vx; }
  if (bx > W - BALL) { bx = 2 * (W - BALL) - bx; vx = -vx; }

  bool hit = false;
  int padX = 0;
  if (vy > 0 && lastTop + BALL <= BOT_Y && by + BALL >= BOT_Y) { hit = true; padX = px; }
  if (vy < 0 && lastTop >= TOP_Y + PAD_H && by <= TOP_Y + PAD_H) { hit = true; padX = cx; }
  if (hit && bx + BALL > padX && bx < padX + PAD_W) {
    vx = (bx + 1.5 - padX - 10) / 10.0 * 2;
    rally++;
    float spd = min(1 + rally * 0.15, 2.5);
    vy = vy > 0 ? -spd : spd;
    by = vy < 0 ? BOT_Y - BALL : TOP_Y + PAD_H;
  }

  if (by > H || by < -BALL) {
    int dir;
    if (by > H) { cpu++; dir = -1; }
    else        { me++;  dir = 1; }
    Serial.printf("%d %d\n", me, cpu);
    if (me == 5 || cpu == 5) {
      playing = false;
      screen(me > cpu ? "you won" : "you lost", 2);
    } else {
      serve(dir);
    }
    return;
  }

  draw();
}

void setup() {
  Serial.begin(115200);
  delay(2000);
  pinMode(LEFT_BTN, INPUT);
  pinMode(RIGHT_BTN, INPUT);
  pinMode(MID_BTN, INPUT);

  Wire.begin(OLED_SDA, OLED_SCK);
  Wire.setClock(400000);

  byte addr = 0x3C;
  Wire.beginTransmission(0x3C);
  if (Wire.endTransmission() != 0) addr = 0x3D;
  Serial.printf("oled at 0x%02X\n", addr);

  if (!oled.begin(SSD1306_SWITCHCAPVCC, addr)) {
    Serial.println("no oled");
    while (1);
  }
  screen("PONG", 3);
  Serial.println("ready");
}

void loop() {
  bool mid = digitalRead(MID_BTN) == PRESSED;
  if (mid && !midWasDown) {
    randomSeed(micros());
    me = cpu = 0;
    px = cx = (W - PAD_W) / 2;
    cpuAim = W / 2;
    playing = true;
    serve(1);
  }
  midWasDown = mid;

  if (playing) gameStep();
  delay(10);
}

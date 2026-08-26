#include <Arduino.h>

#include "animations.h"

namespace
{
constexpr uint8_t LCD_COLUMNS = 16;
constexpr uint16_t FRAME_TIME_MS = 160;
constexpr uint16_t ANIMATION_TIME_MS = 4200;

enum Animation : uint8_t
{
  HELLO,
  BOUNCING_FACE,
  LOADING,
  RUNNER,
  HEARTS,
  ANIMATION_COUNT
};

enum CustomCharacter : uint8_t
{
  HEART_SMALL,
  HEART_BIG,
  FACE_OPEN,
  FACE_BLINK,
  RUNNER_A,
  RUNNER_B,
  ARROW_RIGHT,
  SPARKLE
};

LiquidCrystal_I2C *lcd = nullptr;

uint8_t currentAnimation = HELLO;
uint8_t frame = 0;
uint32_t lastFrameTime = 0;
uint32_t lastAnimationTime = 0;
bool animationsStarted = false;

uint8_t heartSmall[8] = {0x00, 0x00, 0x0A, 0x1F, 0x0E, 0x04, 0x00, 0x00};
uint8_t heartBig[8] = {0x00, 0x0A, 0x1F, 0x1F, 0x1F, 0x0E, 0x04, 0x00};
uint8_t faceOpen[8] = {0x00, 0x0A, 0x0A, 0x00, 0x11, 0x0E, 0x00, 0x00};
uint8_t faceBlink[8] = {0x00, 0x00, 0x0A, 0x00, 0x11, 0x0E, 0x00, 0x00};
uint8_t runnerA[8] = {0x04, 0x0E, 0x05, 0x0E, 0x14, 0x04, 0x0A, 0x11};
uint8_t runnerB[8] = {0x04, 0x0E, 0x14, 0x0E, 0x05, 0x04, 0x0A, 0x04};
uint8_t arrowRight[8] = {0x00, 0x04, 0x02, 0x1F, 0x02, 0x04, 0x00, 0x00};
uint8_t sparkle[8] = {0x00, 0x04, 0x15, 0x0E, 0x15, 0x04, 0x00, 0x00};

void printCentered(uint8_t row, const char *text)
{
  uint8_t length = 0;

  while (text[length] != '\0' && length < LCD_COLUMNS)
    ++length;

  lcd->setCursor(0, row);

  for (uint8_t column = 0; column < LCD_COLUMNS; ++column)
    lcd->write(' ');

  lcd->setCursor((LCD_COLUMNS - length) / 2, row);
  lcd->print(text);
}

void createCustomCharacters()
{
  lcd->createChar(HEART_SMALL, heartSmall);
  lcd->createChar(HEART_BIG, heartBig);
  lcd->createChar(FACE_OPEN, faceOpen);
  lcd->createChar(FACE_BLINK, faceBlink);
  lcd->createChar(RUNNER_A, runnerA);
  lcd->createChar(RUNNER_B, runnerB);
  lcd->createChar(ARROW_RIGHT, arrowRight);
  lcd->createChar(SPARKLE, sparkle);
}

void startAnimation(uint8_t animation)
{
  currentAnimation = animation;
  frame = 0;
  lcd->clear();

  switch (currentAnimation)
  {
  case HELLO:
    printCentered(0, "Mini LCD Show");
    break;

  case BOUNCING_FACE:
    printCentered(0, "Pegue-me! :D");
    break;

  case LOADING:
    printCentered(0, "Carregando...");
    lcd->setCursor(0, 1);
    lcd->write('[');
    lcd->setCursor(15, 1);
    lcd->write(']');
    break;

  case RUNNER:
    printCentered(0, "Corrida maluca!");
    break;

  case HEARTS:
    printCentered(0, "Ate a proxima!");
    break;
  }
}

void animateHello()
{
  const uint8_t face = frame % 6 == 5 ? FACE_BLINK : FACE_OPEN;

  lcd->setCursor(5, 1);
  lcd->write(face);
  lcd->setCursor(7, 1);
  lcd->write(frame & 1 ? HEART_BIG : HEART_SMALL);
  lcd->setCursor(9, 1);
  lcd->write(face);
}

void animateBouncingFace()
{
  lcd->setCursor(0, 1);
  lcd->print("                ");

  uint8_t position = frame % 30;

  if (position > 15)
    position = 30 - position;

  lcd->setCursor(position, 1);
  lcd->write(frame % 7 == 0 ? FACE_BLINK : FACE_OPEN);
}

void animateLoading()
{
  const uint8_t progress = frame < 14 ? frame : 14;

  lcd->setCursor(1, 1);

  for (uint8_t column = 0; column < 14; ++column)
    lcd->write(column < progress ? 0xFF : ' ');

  if (progress == 14)
    printCentered(0, "Tudo pronto!");
}

void animateRunner()
{
  const uint8_t position = frame % LCD_COLUMNS;

  lcd->setCursor(0, 1);
  lcd->print("                ");
  lcd->setCursor(position, 1);
  lcd->write(frame & 1 ? RUNNER_B : RUNNER_A);

  if (position < LCD_COLUMNS - 1)
  {
    lcd->setCursor(position + 1, 1);
    lcd->write(ARROW_RIGHT);
  }
}

void animateHearts()
{
  lcd->setCursor(0, 1);

  for (uint8_t column = 0; column < LCD_COLUMNS; ++column)
  {
    if ((column + frame) % 4 == 0)
      lcd->write(frame & 1 ? HEART_BIG : HEART_SMALL);
    else if ((column + frame) % 7 == 0)
      lcd->write(SPARKLE);
    else
      lcd->write(' ');
  }
}

void updateAnimation()
{
  switch (currentAnimation)
  {
  case HELLO:
    animateHello();
    break;

  case BOUNCING_FACE:
    animateBouncingFace();
    break;

  case LOADING:
    animateLoading();
    break;

  case RUNNER:
    animateRunner();
    break;

  case HEARTS:
    animateHearts();
    break;
  }
}
}

void initializeAnimations(LiquidCrystal_I2C &display)
{
  lcd = &display;
  currentAnimation = HELLO;
  frame = 0;
  lastFrameTime = 0;
  lastAnimationTime = 0;
  animationsStarted = false;
  createCustomCharacters();
}

void runAnimations()
{
  if (lcd == nullptr)
    return;

  const uint32_t now = millis();

  if (!animationsStarted)
  {
    animationsStarted = true;
    lastFrameTime = now;
    lastAnimationTime = now;
    startAnimation(HELLO);
  }

  if (now - lastAnimationTime >= ANIMATION_TIME_MS)
  {
    lastAnimationTime = now;
    lastFrameTime = now;
    startAnimation((currentAnimation + 1) % ANIMATION_COUNT);
  }

  if (now - lastFrameTime < FRAME_TIME_MS)
    return;

  lastFrameTime = now;
  ++frame;
  updateAnimation();
}

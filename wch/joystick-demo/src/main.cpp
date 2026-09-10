#include <Arduino.h>
#include <stdint.h>

namespace
{
  constexpr uint8_t JOYSTICK_VX_PIN = PC4;
  constexpr uint8_t JOYSTICK_VY_PIN = PD2;
  constexpr uint16_t ADC_MAX_VALUE = 1023;
  constexpr uint8_t RGB_RED_PIN = PD4;
  constexpr uint8_t RGB_GREEN_PIN = PD3;
  constexpr uint8_t RGB_BLUE_PIN = PC0;
  constexpr uint32_t RGB_PWM_FREQUENCY_HZ = 5000;
  constexpr uint8_t RGB_COMPONENT_MAX = UINT8_MAX;
  constexpr uint16_t HUE_MAX_DEGREES = 359;
  constexpr uint8_t HUE_SECTOR_DEGREES = 60;
  constexpr uint8_t PERCENT_MAX = 100;
  constexpr uint32_t SERIAL_BAUD_RATE = 115200;
  constexpr uint32_t CONTROL_PERIOD_MS = 20;

  uint16_t clampAdcValue(uint16_t value)
  {
    return value > ADC_MAX_VALUE ? ADC_MAX_VALUE : value;
  }

  void rgbSet(uint8_t red, uint8_t green, uint8_t blue)
  {
    analogWrite(RGB_RED_PIN, red);
    analogWrite(RGB_GREEN_PIN, green);
    analogWrite(RGB_BLUE_PIN, blue);
  }

  void hsvToRgb(uint16_t hue, uint8_t brightness, uint8_t &red, uint8_t &green, uint8_t &blue)
  {
    const uint8_t hueSector = hue / HUE_SECTOR_DEGREES;
    const uint8_t positionInSector = static_cast<uint16_t>(hue % HUE_SECTOR_DEGREES) * RGB_COMPONENT_MAX / HUE_SECTOR_DEGREES;
    const uint8_t decreasingComponent = RGB_COMPONENT_MAX - positionInSector;

    uint8_t baseRed;
    uint8_t baseGreen;
    uint8_t baseBlue;

    switch (hueSector)
    {
    case 0:
      baseRed = RGB_COMPONENT_MAX;
      baseGreen = positionInSector;
      baseBlue = 0;
      break;
    case 1:
      baseRed = decreasingComponent;
      baseGreen = RGB_COMPONENT_MAX;
      baseBlue = 0;
      break;
    case 2:
      baseRed = 0;
      baseGreen = RGB_COMPONENT_MAX;
      baseBlue = positionInSector;
      break;
    case 3:
      baseRed = 0;
      baseGreen = decreasingComponent;
      baseBlue = RGB_COMPONENT_MAX;
      break;
    case 4:
      baseRed = positionInSector;
      baseGreen = 0;
      baseBlue = RGB_COMPONENT_MAX;
      break;
    default:
      baseRed = RGB_COMPONENT_MAX;
      baseGreen = 0;
      baseBlue = decreasingComponent;
      break;
    }

    red = static_cast<uint16_t>(baseRed) * brightness / RGB_COMPONENT_MAX;
    green = static_cast<uint16_t>(baseGreen) * brightness / RGB_COMPONENT_MAX;
    blue = static_cast<uint16_t>(baseBlue) * brightness / RGB_COMPONENT_MAX;
  }

}

void setup()
{
  Serial.begin(SERIAL_BAUD_RATE);
  analogWriteResolution(8);
  analogWriteFrequency(RGB_PWM_FREQUENCY_HZ);
  rgbSet(0, 0, 0);
}

void loop()
{
  uint8_t red;
  uint8_t green;
  uint8_t blue;

  const uint16_t vx = analogRead(JOYSTICK_VX_PIN);
  const uint16_t vy = analogRead(JOYSTICK_VY_PIN);

  const uint16_t normalizedVx = clampAdcValue(vx);
  const uint16_t normalizedVy = clampAdcValue(vy);

  const uint16_t hue = static_cast<uint32_t>(normalizedVx) * HUE_MAX_DEGREES / ADC_MAX_VALUE;
  const uint8_t brightness = static_cast<uint32_t>(normalizedVy) * RGB_COMPONENT_MAX / ADC_MAX_VALUE;

  hsvToRgb(hue, brightness, red, green, blue);
  rgbSet(red, green, blue);

  Serial.printf("VX: %u | VY: %u | cor: %u graus | brilho: %u%%\r\n",
                static_cast<unsigned>(vx),
                static_cast<unsigned>(vy),
                static_cast<unsigned>(hue),
                static_cast<unsigned>(brightness) * PERCENT_MAX /
                    RGB_COMPONENT_MAX);

  delay(CONTROL_PERIOD_MS);
}

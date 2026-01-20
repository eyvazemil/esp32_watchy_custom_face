#include <string.h>
#include <Watchy.h>
#include <Fonts/FreeSansBold24pt7b.h>
#include <Fonts/FreeSansBold12pt7b.h>
#include <Fonts/FreeSansBold9pt7b.h>
#include "settings.h"
#include "neon_city_code.h"

#define DISPLAY_DIMENSION 200
#define IMAGE_Y_OFFSET 30
#define IMAGE_HEIGHT (DISPLAY_DIMENSION - 2 * IMAGE_Y_OFFSET - 10)

#define UPPER_PANEL_Y_OFFSET 25
#define LOWER_PANEL_Y_OFFSET (DISPLAY_DIMENSION - MEDIUM_FONT_SIZE)

#define LARGE_FONT_SIZE 24
#define MEDIUM_FONT_SIZE 12
#define SMALL_FONT_SIZE 9

#define TIME_X_OFFSET 40
#define TIME_Y_OFFSET (IMAGE_Y_OFFSET + 60)

#define PANEL_X_OFFSET 10

#define BATTERY_MIN_VOLTAGE 2.75
#define BATTERY_MAX_VOLTAGE 4.2

#define WEEK_DAY_TEXT_LEN 3

const char WEEK_DAY[7][WEEK_DAY_TEXT_LEN + 1] = {
  "SUN",
  "MON",
  "TUE",
  "WED",
  "THU",
  "FRI",
  "SAT"
};


class CustomWatchyFace : public Watchy {
public:
  CustomWatchyFace(const watchySettings& s) : Watchy(s) {}

  void drawWatchFace() override {
    int16_t background_color = GxEPD_WHITE;
    int16_t time_text_color = GxEPD_BLACK;
    int16_t misc_text_color = GxEPD_WHITE;

    // Set background image.
    const int16_t image_x_offset = 0;
    display.drawBitmap(image_x_offset, IMAGE_Y_OFFSET, NEON_CITY_BITMAP, DISPLAY_DIMENSION, IMAGE_HEIGHT, background_color);

    // Set text color for time.
    display.setTextColor(time_text_color);

    // Draw time.
    display.setFont(&FreeSansBold24pt7b);
    display.setCursor(TIME_X_OFFSET, TIME_Y_OFFSET);
    
    if (currentTime.Hour < 10) {
      display.print("0");
    }
    
    display.print(currentTime.Hour);
    display.print(" ");
    
    if (currentTime.Minute < 10) {
      display.print("0");
    }  
    
    display.println(currentTime.Minute);

    draw_upper_panel(misc_text_color);
    draw_lower_panel(misc_text_color);
  }

private:

  /**
    * @brief Draws upper panel and the text inside it, which is located above the background image.
    */
  void draw_upper_panel(int16_t text_color) {
    // Get temperature data.
    weatherData weather_data = getWeatherData();
    int8_t temperature = weather_data.temperature;

    // Stores the number of characters in temperature integer, 
    // including minus for the negative temperature.
    // This value is used to figure out the offset of Celsius sign.
    float num_temp_chars = temperature < 0 ? 2.f : 1.f;

    if (abs(temperature) >= 10) {
      // Temperature is a 2-digit number.
      ++num_temp_chars;
    }

    // Set color of the text in this panel.
    display.setTextColor(text_color);

    // Draw temperature.
    display.setFont(&FreeSansBold12pt7b);
    display.setCursor(PANEL_X_OFFSET, UPPER_PANEL_Y_OFFSET);
    display.print(temperature);

    const int16_t celcius_sign_offset = PANEL_X_OFFSET + int16_t(num_temp_chars * MEDIUM_FONT_SIZE);
    display.setFont(&FreeSansBold9pt7b);
    display.setCursor(celcius_sign_offset, UPPER_PANEL_Y_OFFSET - MEDIUM_FONT_SIZE);
    display.println("o");

    display.setFont(&FreeSansBold12pt7b);
    display.setCursor(celcius_sign_offset + SMALL_FONT_SIZE, UPPER_PANEL_Y_OFFSET);
    display.print("C");

    // Calculate X offset for the week day.
    const int16_t day_X_offset = (DISPLAY_DIMENSION - WEEK_DAY_TEXT_LEN * MEDIUM_FONT_SIZE - PANEL_X_OFFSET) / 2;

    // Draw week day. Week day value is greater than its actual index by 1, as it is implemented 
    // in `WatchyRTC::read()` function in Watchy library.
    display.setCursor(day_X_offset, UPPER_PANEL_Y_OFFSET);
    display.print(WEEK_DAY[currentTime.Wday - 1]);

    // Calculate and draw battery percentage.
    float battery_voltage = getBatteryVoltage();
    int8_t battery_percentage = (battery_voltage - BATTERY_MIN_VOLTAGE) / 
      (BATTERY_MAX_VOLTAGE - BATTERY_MIN_VOLTAGE) * 100;

    // Number needed to calculate offset of battery percentage from the screen + take into account percentage sign, 
    // which is around not full 2 characters.
    float num_battery_percentage_chars = 2.75f;

    if (battery_percentage >= 10) {
      // Percentage is a 2-digit number.
      ++num_battery_percentage_chars;
    }

    const int16_t battery_x_offset = DISPLAY_DIMENSION - int16_t(num_battery_percentage_chars * MEDIUM_FONT_SIZE) - PANEL_X_OFFSET;
    display.setCursor(battery_x_offset, UPPER_PANEL_Y_OFFSET);

    display.print(battery_percentage);
    display.println("\%");
  }

  /**
    * @brief Draws lower panel and the text inside it, which is located below the background image.
    */
  void draw_lower_panel(int16_t text_color) {
    // Set color and font of the text in this panel.
    display.setTextColor(text_color);
    display.setFont(&FreeSansBold12pt7b);

    // Draw current date.
    display.setCursor(PANEL_X_OFFSET, LOWER_PANEL_Y_OFFSET);
    
    if (currentTime.Day < 10) {
      display.print("0");
    }
    
    display.print(currentTime.Day);
    display.print("/");

    if (currentTime.Month < 10) {
      display.print("0");
    }
    
    display.print(currentTime.Month);

    // Reset step counter at midnight.
    if (currentTime.Hour == 0 && currentTime.Minute == 0){
      sensor.resetStepCounter();
    }

    // Draw step counter.
    const uint32_t num_steps = sensor.getCounter();
    const int8_t num_step_digits = CustomWatchyFace::get_num_digits(num_steps);
    const char steps_text[] = "ST";

    // Steps count should be offsetted by the number of digits in the step, the text, and space between them.
    const int16_t step_x_offset = DISPLAY_DIMENSION - int16_t((num_step_digits + strlen(steps_text) + 1) * MEDIUM_FONT_SIZE) - PANEL_X_OFFSET;
    
    display.setCursor(step_x_offset, LOWER_PANEL_Y_OFFSET);
    display.print(num_steps);
    display.print(" ");
    display.println(steps_text);
  }

  /**
    * @brief Returns number of digits in the given integer.
    */
  static int8_t get_num_digits(int32_t num) {
    int8_t num_digits = 1;

    for (int multiple = 10; ; multiple *= 10) {
      if (num / multiple == 0) {
        break;
      }

      ++num_digits;
    }

    return num_digits;
  }
};

CustomWatchyFace g_watch(settings);

void setup() {
  g_watch.init();
}

void loop() {
  // This should never run, Watchy deep sleeps after `init()`.
}

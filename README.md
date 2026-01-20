# Project description
This project is based on drawing a custom face for [Watchy](https://watchy.sqfmi.com/docs/getting-started), which is an open-source
ESP32 microcontroller based watch.

Watchy comes with a [library](https://github.com/sqfmi/Watchy#), which is an implementation of its internal software design, 
which supports WIFI, Bluetooth, connecting to NTP server, getting weather, internal barometer, and other 
[hardware specs](https://watchy.sqfmi.com/docs/hardware). Due to this library, it is possible to set current region and get current 
weather and time based on location.

From additional hardware feature is a vibrate motor, which vibrates every hour by default.

Display is represented as e-paper display, which is also called ink display, that can only display black and white colors.

Watchy has its own menu, where we can configure WIFI, set time, sync NTP, which comes prepackaged in its firmware, as it is 
implemented by its [library](https://github.com/sqfmi/Watchy#).

Project is based on Arduino and includes other libraries like
* [Adafruit GFX](https://watchy.sqfmi.com/docs/libs#adafruit-gfx) for displaying graphics primitives on ink display.
* [DS3232RTC](https://watchy.sqfmi.com/docs/libs#ds3232rtc) for RTC clock.
* [BMA423](https://watchy.sqfmi.com/docs/libs#bma423) for motion sensing.
* [WiFiManager](https://watchy.sqfmi.com/docs/libs#wifimanager) for WIFI.

# Flashing
To flash Watchy, we have to:
1. Connect Watchy to our PC via USB.
1. Set Watchy to [Enter Bootloader Mode](https://watchy.sqfmi.com/docs/getting-started#enter-bootloader-mode) (although, documentation
    recommends holding those "BACK" and "UP" buttons for at least 4 seconds, I recommend holding them a bit longer, e.g. 6-8 seconds,
    as otherwise, those buttons might not be registered).
1. Find serial device (on my Linux machine, it is recognized as `/dev/ttyACM0`). Set all permissions to that device file, e.g. 
    `sudo chmod 777 /dev/ttyACM0`.
1. Specify device and port in Arduino. Device name is explained 
    in [Watchy docs](https://watchy.sqfmi.com/docs/getting-started#enter-bootloader-mode).
1. Compile and upload sketch to Watchy.
1. [Reset Watchy](https://watchy.sqfmi.com/docs/getting-started#how-to-reset-watchy) to run the new firmware (although, documentation
    recommends holding those "BACK" and "UP" buttons for at least 4 seconds, I recommend holding them a bit longer, e.g. 6-8 seconds,
    as otherwise, those buttons might not be registered).

# Display
Based on [Watchy hardware docs](https://watchy.sqfmi.com/docs/hardware), display used is 
[1.54 inch e-paper display](https://www.e-paper-display.com/products_detail/productId=455.html), which has resolution of 200x200.

# Fonts
One of the libraries that Watchy uses is Arduino GFX, which is used for drawing primitives like text, rectangles, and other graphics.
We can choose font for our text from one of the fonts from [Arduino GFX fonts](https://github.com/WaylandM/free-fonts/tree/main) and 
include it in Arudino code, e.g. 

```
#include <Fonts/FreeMonoOblique24pt7b.h>
```

# Getting weather information
Weather info can be obtained by calling `Watchy::getWeatherData()` method, which returns `struct weatherData`, which is a structure
with all weather information, including current temperature.

In order to get temperature for the city that we are currently in, in `settings.h` file, we have to set `CITY_ID` variable to the 
proper id of other city, which can be found in [OpenWeather CityID JSON file](https://bulk.openweathermap.org/sample/). For Prague, 
it is equal to `3067696`.

Don't forget to sign up in [OpenWeather]() to get your own API key, which you will get by email, after signing up, and write that 
API key in `OPENWEATHERMAP_APIKEY` variable in `settings.h`.

# Battery
Battery used, as indicated in [Watchy hardware docs](https://watchy.sqfmi.com/docs/hardware) is 
[LiPo Battery 3.7V](https://www.powerstream.com/lip/GMB042030.pdf) with maximum voltage of 4.2V and minimal of 2.75V.

To calculate battery percentage, we have to calculate:
`(current_voltage - min_voltage) / (max_voltage - min_voltage) * 100`, i.e. `(current_voltage - 2.75) / (4.2 - 2.75) * 100`.

# Drawing an image
It is possible to draw a bitmap image via `drawBitmap()` function in
[Adafruit Gfx Library](learn.adafruit.com/adafruit-gfx-graphics-library/graphics-primitives).

For that, we need an image to be in 200x200 resolution, so whatever image we are planning to use, we have to crop, then resize it to 
fit into 200x200 resolution, as that is our e-paper display resolution.

After that, we have to convert it into bitmap via [image2cpp tool](https://javl.github.io/image2cpp/) and store it as a header file in 
the same directory, where our Arduino `.ino` file is located, as we will have to include that header file in our Arduino code, as it 
is described in [Watchy Displaying Images/Icons docs](https://watchy.sqfmi.com/docs/create-watchface#displaying-imagesicons).

An example of drawing a `NEON_CITY_BITMAP` via `drawBitmap()` function:
```
display.drawBitmap(0, 30, NEON_CITY_BITMAP, 200, 130, GxEPD_WHITE);
```
where first two arguments are X and Y origin (we set them to 0, as we want the image to begin from the beginning of our display),
value 200 is the X span and value 130 is the Y span of the image, and `GxEPD_WHITE` is a background color that should be set to 
a white color, otherwise the whole display becomes black.

Image chosen as a background is taken originally from: https://external-content.duckduckgo.com/iu/?u=https%3A%2F%2Fwallpapercave.com%2Fwp%2Fwp4789661.jpg&f=1&nofb=1&ipt=ad6b1d63382f7d22f5802a56e856016119706c5475dadaf134e6ae6b059d3346 and is cropped and resized to have equal dimensions of 200x200
(illustrated as the image on the left below), as those are the dimensions of our display. After getting its bitmap through 
`image2cpp` tool, we obtain an image illustrated on the right below (`Brightness / alpha threshold` was chosen as 100 for this image).

![Neon city original rescaled](Resources/neon_city_200_200.jpg)
![Neon city black and white](Resources/neon_city_200_200_image2cpp.png)

# Getting steps count
Watchy has barometer and accelerometer for measuring number of steps taken.

We want to get steps count for the day, because of that we reset the steps counter every midnight, which is performed by calling
`bma.h:BMA423::resetStepCounter()` method via
```
sensor.resetStepCounter();
```
where `sensor` is a global object of `BMA423`, which is declared in `Watchy.cpp` (in line: 
https://github.com/sqfmi/Watchy/blob/d1d233c43b36cac23bccc6abeae998aa3e27724e/src/Watchy.cpp#L15) and exposed in `Watchy.h` file. 
`BMA423` class is declared in https://github.com/sqfmi/Watchy/blob/master/src/bma.h.

Getting a steps count is as easy as calling
```
sensor.getCounter();
```

# Custom Watchy face
Image below illustrates the custom face of Watchy with neon city background, where face consists of 3 main parts:
* __Upper panel__ with temperature(in Celcius), day of the week, and battery percentage data.
* __Background__ with neon city and current time drawn on it.
* __Lower panel__ with current date and steps taken during the current day.

![Watchy custom face](Resources/neon_city_face.jpg)


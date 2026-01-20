#ifndef SETTINGS_H
#define SETTINGS_H

// Weather Settings for Prague.
// City ID for Prague can be found in https://openweathermap.org/current#cityid.
#define CITY_ID "3067696"
#define OPENWEATHERMAP_URL "http://api.openweathermap.org/data/2.5/weather?id={cityID}&lang={lang}&units={units}&appid={apiKey}"

// IMPORTANT NOTE: Use your own API key, which you can get by creating an 
// account in https://openweathermap.org/.
#define OPENWEATHERMAP_APIKEY "9c5bb1098a2f1e0db46171a434e1ee8e"
#define TEMP_UNIT "metric"
#define TEMP_LANG "en"

// Weather update interval is in minutes and must be greater than 5.
#define WEATHER_UPDATE_INTERVAL 60

// NTP Settings for Prague.
#define PRAGUE_UTC 1
#define NTP_SERVER "pool.ntp.org"
#define GMT_OFFSET_SEC 3600 * PRAGUE_UTC

// Buzzer settings, which configure the interval between buzzs (in milliseconds) 
// and number of those buzzs.
#define BUZZ_INTERVAL_MS 500
#define BUZZ_REPETITIONS 2

watchySettings settings{
    .cityID = CITY_ID,
    .weatherAPIKey = OPENWEATHERMAP_APIKEY,
    .weatherURL = OPENWEATHERMAP_URL,
    .weatherUnit = TEMP_UNIT,
    .weatherLang = TEMP_LANG,
    .weatherUpdateInterval = WEATHER_UPDATE_INTERVAL,
    .ntpServer = NTP_SERVER,
    .gmtOffset = GMT_OFFSET_SEC,
    .buzz_interval_ms = BUZZ_INTERVAL_MS,
    .buzz_repetitions = BUZZ_REPETITIONS,
    .vibrateOClock = true
};

#endif

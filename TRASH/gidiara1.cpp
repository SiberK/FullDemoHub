#include <Arduino.h>

//=========TEMPERATURE AHT20 SENSOR===================
#include "Wire.h"
#include "Adafruit_BMP280.h"
#include "Adafruit_AHTX0.h"
Adafruit_BMP280 bmp;
Adafruit_Sensor *bmp_temp = bmp.getTemperatureSensor();
Adafruit_Sensor *bmp_pressure = bmp.getPressureSensor();
Adafruit_AHTX0 aht20;
//----------------------------------------------------

#define AP_SSID "PASSAT-3X3"
#define AP_PASS ""

#define GH_INCLUDE_PORTAL
#include <GyverHub.h>
//#include <EEPROM.h>
//GyverHub hub;
//GyverHub hub("MyDevices", "ESP32", "?");
GyverHub hub("MyDevices", "ESP32", "f0f3");

#define relay 4
#define sensor1 13

bool startButtonValue = false;
bool sensorVal = false;
bool sensor = false;

float tempAHT20;
float humidityAHT20;
float BMP280pressure;

// билдер
void build(gh::Builder& b) {
    b.Title("My Home");
if (b.beginRow()) {

  //b.Label("INDICATOR").size(1);
  static uint32_t stamp;
  b.Time_("Time", &stamp);

b.endRow();
    }

   b.LED_("Indicator1").hint("Индикатор состояния двери").label("Дверь открыта"); // светодиодный индикатор


// Если по Click, то обновляется здесь!
  if(b.SwitchIcon_("Button1").hint("Выключатель в ванной").label("Выключатель Ванная").size(30,60).square(false).click())
  {
    startButtonValue = !startButtonValue;
    if(startButtonValue)
      hub.update("Button1").color(gh::Colors::Green);
    else
      hub.update("Button1").color(gh::Colors::Red);

    digitalWrite(relay, startButtonValue);
  }

//-----------
// Индикаторная шкала. Параметры: value (значение), range, unit, color + параметры виджета
//Widget& Gauge(AnyPtr ptr);
b.Gauge_("Temperature", &tempAHT20).range(-20,100,0.5).unit("C").color(gh::Colors::Red);
b.Gauge_("Humidity", &humidityAHT20).range(0,100,1).unit("%").color(gh::Colors::Orange);
b.Gauge_("Pressure", &BMP280pressure).range(600,1500,1).unit("ммHg").color(gh::Colors::Blue);

}


void setup()
{
    Serial.begin(115200);

#ifdef GH_ESP_BUILD
    // подключение к роутеру
    WiFi.mode(WIFI_STA);
    WiFi.begin(AP_SSID, AP_PASS);
    while (WiFi.status() != WL_CONNECTED) {
        delay(500);
        Serial.print(".");
    }
    Serial.println();
    Serial.println(WiFi.localIP());

    // hub.mqtt.config("test.mosquitto.org", 1883);
    hub.mqtt.config("секрет");  // + MQTT

    ///+++++++
pinMode (relay, OUTPUT);
pinMode (sensor1, INPUT_PULLUP);
    ///+++++++

    // режим точки доступа
    //WiFi.mode(WIFI_AP);
    //WiFi.softAP("My Hub");
    //Serial.println(WiFi.softAPIP());
#endif

    hub.config(F("MyDevices"), F("ESP"));
    hub.onBuild(build);
    hub.begin();

//=========TEMPERATURE AHT20 SENSOR voidsetup===================
  aht20.begin();
  bmp.begin();
  bmp.setSampling(Adafruit_BMP280::MODE_NORMAL,     /* Operating Mode. */
                  Adafruit_BMP280::SAMPLING_X2,     /* Temp. oversampling */
                  Adafruit_BMP280::SAMPLING_X16,    /* Pressure oversampling */
                  Adafruit_BMP280::FILTER_X16,      /* Filtering. */
                  Adafruit_BMP280::STANDBY_MS_500); /* Standby time. */
//---------TEMPERATURE AHT20 SENSOR voidsetup--------------------

}

void loop()
{
    hub.tick();

    static unsigned long timer;
  if (millis() - timer >= 2000)
  {
    timer = millis();

   sensor = digitalRead(sensor1); // исли изменения по pin, то обновление- строго в loop!!!
   //Serial.println(sensor);
   // индикация по состоянию пина 13 (sensor1)
if (sensor == HIGH)
   hub.update("Indicator1").value(1);
   else
   hub.update("Indicator1").value(0);
//________________________________
  //@@@@@@@@@@ Датчик BMP280+AHT20 **************************************************

  sensors_event_t humidity, temp;
  aht20.getEvent(&humidity, &temp);
  sensors_event_t temp_event, pressure_event;
  bmp_temp->getEvent(&temp_event);
  bmp_pressure->getEvent(&pressure_event);

    tempAHT20 = temp.temperature;
    humidityAHT20 = humidity.relative_humidity;
   //BMP280temp = temp_event.temperature; //Это температура в датчике давления
    BMP280pressure = pressure_event.pressure*0.75;

//________________________________

  }

}
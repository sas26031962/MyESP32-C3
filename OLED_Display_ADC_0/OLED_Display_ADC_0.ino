#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

#define SCREEN_WIDTH 72  // OLED width, 128px
#define SCREEN_HEIGHT 40  // OLED height, 64px
#define OLED_RESET    -1  // Reset pin (-1 if sharing reset pin)
#define I2C_ADDRESS 0x3C // I2C address (обычно 0x3C или 0x3D)
#define INITIAL_X_SHIFT 28 // Начальный сдвиг данных на экране
#define RECT_WIDTH 44     // Ширина области
#define RECT_HEIGHT 8     // Высота области
#define TEXT_SIZE 2

// Создание объекта дисплея
Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET);

const int adcPin = 1; // GPIO1 - единственный аналоговый вход

long Current = 0;
long Previous = 0;
int Counter = 0;
String str0 = "       Running string: Voltage=";
String str;

void setup() 
{
  Serial.begin(115200);

  analogReadResolution(12); // Устанавливаем разрешение 12 бит (по умолчанию)
  analogSetAttenuation(ADC_11db); // Диапазон измерения 0-3.3В

  Current = millis();
  Previous = Current;
  
  // Инициализация I2C
  Wire.begin(5, 6); // SDA, SCL (GPIO5, GPIO6)
  
  // Инициализация дисплея
  if(!display.begin(SSD1306_SWITCHCAPVCC, I2C_ADDRESS)) 
  {
    Serial.println(F("SSD1306 allocation failed"));
    for(;;); // Бесконечный цикл при ошибке
  }
  
  Serial.println("OLED started!");
  
  // Очистка дисплея
  display.clearDisplay();
  display.display();
  delay(1000);
  
  // Начальная настройка текста
  display.setTextSize(1);//TEXT_SIZE);
  display.setTextColor(SSD1306_WHITE);
  
  // Вывод приветственного сообщения
  display.setCursor(INITIAL_X_SHIFT, 0);
  display.drawPixel(INITIAL_X_SHIFT, 0, 1);
  //display.drawRect(INITIAL_X_SHIFT, 0, RECT_WIDTH, RECT_HEIGHT, 1);//44 = правая граница области
  //display.println("0123456");//text size 1
  //display.println("       ");//text size 2
  //display.println("123");//text size 2
  display.display();
  
  delay(2000);
 
}

void loop() 
{
  Current = millis();
  if(Current - Previous > 300)
  {
    Previous = Current;
    //---
    int rawValue = analogRead(adcPin);
    float voltage = rawValue * (3.3 / 4095.0);
    
    str = "";
    str = str + str0;
    str = str + String(voltage);
    str = str + "      ";

    Counter++;
    if(Counter > str.length() - 7) Counter = 0;

    display.clearDisplay();
    display.setCursor(INITIAL_X_SHIFT, 0);
    display.println(str.substring(Counter, Counter + 7));
    display.display();
  //---
  }
}//End of void loop() 
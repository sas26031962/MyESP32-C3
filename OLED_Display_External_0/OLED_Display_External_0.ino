#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

#define LED_PIN 8  

#define SCREEN_WIDTH 128  // OLED width, 128px
#define SCREEN_HEIGHT 64  // OLED height, 64px
#define OLED_RESET    -1  // Reset pin (-1 if sharing reset pin)
#define I2C_ADDRESS 0x3C  // I2C address (обычно 0x3C или 0x3D)
#define INITIAL_X_SHIFT 0 // Начальный сдвиг данных на экране
#define TEXT_SIZE 1

// Создание объекта дисплея
Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET);

int IsSerial = true;//false;

void setup() 
{
  //pinMode(LED_PIN, OUTPUT); // Светодиод встроенный
  //digitalWrite(LED_PIN, HIGH);  // Включить светодиод

  if(IsSerial)Serial.begin(115200);
  
  // Инициализация I2C
  Wire.begin(8, 9); // SDA, SCL 
  
  // Инициализация дисплея
  if(!display.begin(SSD1306_SWITCHCAPVCC, I2C_ADDRESS)) 
  {
    if(IsSerial)Serial.println(F("SSD1306 allocation failed"));
    for(;;); // Бесконечный цикл при ошибке
  }
  
  if(IsSerial)
  {
    Serial.println("OLED started!");
    Serial.flush();
    Serial.end();
  }
  // Очистка дисплея
  display.clearDisplay();
  display.display();
  delay(1000);
  
  // Начальная настройка текста
  display.setTextSize(TEXT_SIZE);
  display.setTextColor(SSD1306_WHITE);
  
  // Вывод приветственного сообщения
  display.setCursor(INITIAL_X_SHIFT,0);
  display.println("ESP32-C3 mini");
  display.display();
  
  delay(2000);
 
}

void loop() 
{
  /*
  String s = "T=";
  s = s += String(millis() / 1000);
  s = s += " s"; 
   
  display.clearDisplay();
  
  // Отображение времени работы
  display.setCursor(INITIAL_X_SHIFT, 0);
  display.setTextSize(TEXT_SIZE);
  display.println(s);
  */
  
  // Отображение случайного числа
  display.setTextSize(2);
  display.setCursor(0, 20);
  display.print("Random: ");
  display.println(random(1000));
  
  // Прогресс-бар
  int progress = (millis() / 100) % 100;
  display.setTextSize(1);
  display.setCursor(0, 45);
  display.print("Progress: ");
  display.print(progress);
  display.println("%");
  
  // Графический прогресс-бар
  display.drawRect(0, 55, 128, 8, SSD1306_WHITE);
  display.fillRect(0, 55, map(progress, 0, 100, 0, 128), 8, SSD1306_WHITE);
   
  display.display();
  delay(100);
 
}//End of void loop() 
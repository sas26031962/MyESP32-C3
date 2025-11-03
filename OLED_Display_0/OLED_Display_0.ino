#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

//#define PWR_PIN 4
//#define LED_PIN 8  

#define SCREEN_WIDTH 72  // OLED width, 128px
#define SCREEN_HEIGHT 40  // OLED height, 64px
#define OLED_RESET    -1  // Reset pin (-1 if sharing reset pin)
#define I2C_ADDRESS 0x3C // I2C address (обычно 0x3C или 0x3D)
#define INITIAL_X_SHIFT 28 // Начальный сдвиг данных на экране
#define TEXT_SIZE 1

// Создание объекта дисплея
Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET);

void setup() 
{
  //pinMode(PWR_PIN, OUTPUT); // Светодиод - индикатор питания
  //pinMode(LED_PIN, OUTPUT); // Светодиод встроенный
  //digitalWrite(PWR_PIN, LOW);  // Выключить светодиод
  //digitalWrite(LED_PIN, HIGH);  // Включить светодиод

  Serial.begin(115200);
  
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
  display.setTextSize(TEXT_SIZE);
  display.setTextColor(SSD1306_WHITE);
  
  // Вывод приветственного сообщения
  display.setCursor(INITIAL_X_SHIFT,0);
  display.println("0123456");
  display.display();
  
  delay(2000);
 
}

void loop() 
{
  String s = "T=";
  s = s += String(millis() / 1000);
  s = s += " s"; 

  display.clearDisplay();
  
  // Отображение времени работы
  display.setCursor(INITIAL_X_SHIFT, 0);
  display.setTextSize(TEXT_SIZE);
  display.println(s);

/*  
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
 */  
  display.display();
  delay(100);
 
}//End of void loop() 
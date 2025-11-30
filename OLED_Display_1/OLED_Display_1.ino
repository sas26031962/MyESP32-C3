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

void setup() 
{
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
  display.setTextSize(1);//TEXT_SIZE);
  display.setTextColor(SSD1306_WHITE);
  
  // Вывод приветственного сообщения
  display.setCursor(INITIAL_X_SHIFT, 0);
  //display.drawPixel(INITIAL_X_SHIFT, 0, 1);
  display.drawRect(INITIAL_X_SHIFT, 0, RECT_WIDTH, RECT_HEIGHT, 1);//44 = правая граница области
  //display.println("0123456");//text size 1
  //display.println("       ");//text size 2
  //display.println("123");//text size 2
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

  display.display();
  delay(100);
  */
}//End of void loop() 
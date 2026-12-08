# Here's how to debug the god damn magnet hall sensor

We do this because the analog value it returns is different when you plug in ur laptop to 
look at the serial monitor. So here ya go:

```cpp
LiquidCrystal_I2C lcd(0x27,20,4);  // set the LCD address to 0x27 for a 16 chars and 2 line display

void setup(){
    lcd.init();
}

void loop(){
    lcd.backlight();
    lcd.println(sensors.update());
}
```
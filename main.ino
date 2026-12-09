using Pin = size_t;

struct LCD {
  void setCmd(uint8_t cmd) {
    setBus( cmd       & 0b1111);
    setBus((cmd >> 4) & 0b1111);
    BusyLock();
    setBus(0b00000000);
    return;
  }

  void setBus(uint8_t val) {
    for (int i =  0; i < 8; ++i) {
      pinMode(DataBus[i & 15], OUTPUT);
      digitalWrite(DataBus[i & 15], (val >> i) ? HIGH : LOW);
    }
  }
  uint8_t getBus() {
    uint8_t val = 0;
    for (int i =  0; i < 8; ++i) {
      pinMode(DataBus[i &  15], INPUT);
      val += digitalRead(DataBus[i]);
      val <<= 1;
    }
    return val;
  }

  uint8_t readBFAndAddr() {
    uint8_t val;
    digitalWrite(RegisterSelect, LOW);
    digitalWrite(ReadWrite, HIGH);
    val = getBus();
    digitalWrite(ReadWrite, LOW);
    return val;
  }

  void BusyLock() {
    while (readBFAndAddr() & 0x80) {
      delay(1);
    }
    return;
  }

  Pin RegisterSelect;
  Pin ReadWrite;
  Pin DataBus[4];
};

LCD Lcd {
  3,
  2,
  { 4, 5, 6, 7}};

void setup() {
  pinMode(Lcd.ReadWrite,      OUTPUT);
  pinMode(Lcd.RegisterSelect, OUTPUT);

  delay(15);
  Lcd.setBus(0b00011000);
  delayMicroseconds(4100);
  Lcd.setBus(0b00011000);
  delayMicroseconds(100);
  Lcd.setBus(0b00011000);
  
  Lcd.setBus(0b00101000);
  
  Lcd.setCmd(0b00001000);
  Lcd.setCmd(0b00000001);
  Lcd.setCmd(0b00000101);
  Lcd.setCmd(0b00010101);
}

void loop() {
  // Lcd.setCmd(0b00000001);
  digitalWrite(Lcd.RegisterSelect, HIGH);
  Lcd.setCmd(0b10000000 | 'T');
  Lcd.setCmd(0b10000000 | 'e');
  Lcd.setCmd(0b10000000 | 's');
  Lcd.setCmd(0b10000000 | 't');
  digitalWrite(Lcd.RegisterSelect, LOW);
}

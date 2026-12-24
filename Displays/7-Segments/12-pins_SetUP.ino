// 4-digit common-anode 7-segment counter, 0001 to 9999
// Segments a-g: pins 2-8 (LOW = segment ON)
// Decimal point: pin 9 (unused)
// Digit anodes 1-4: pins 10-13 via PNP transistors (LOW = digit ON)

const uint8_t SEG_PINS[7]    = {2, 3, 4, 5, 6, 7, 8};   // a..g
const uint8_t DIGIT_PINS[4]  = {10, 11, 12, 13};        // leftmost..rightmost
const uint8_t DIGIT_PATTERNS[10] = {
  0x3F, 0x06, 0x5B, 0x4F, 0x66,
  0x6D, 0x7D, 0x07, 0x7F, 0x6F
};

const uint8_t  DIGIT_ON_MS      = 2;   // multiplex on-time per digit
const uint8_t  FRAMES_PER_COUNT = 50;  // 50 x 8 ms = 400 ms per number

uint16_t count = 1;

uint8_t digitAt(uint16_t n, uint8_t pos) {
  const uint16_t divisor[4] = {1000, 100, 10, 1};
  return (n / divisor[pos]) % 10;
}

void showDigit(uint8_t pos, uint8_t value) {
  // Turn all digits off
  for (uint8_t i = 0; i < 4; i++) {
    digitalWrite(DIGIT_PINS[i], HIGH);
  }

  // Set segments (common anode: bit set = segment ON = LOW)
  uint8_t pattern = DIGIT_PATTERNS[value];
  for (uint8_t i = 0; i < 7; i++) {
    digitalWrite(SEG_PINS[i], (pattern >> i) & 1 ? LOW : HIGH);
  }

  // Enable this digit
  digitalWrite(DIGIT_PINS[pos], LOW);
  delay(DIGIT_ON_MS);
  digitalWrite(DIGIT_PINS[pos], HIGH);
}

void setup() {
  for (uint8_t i = 0; i < 7; i++) {
    pinMode(SEG_PINS[i], OUTPUT);
    digitalWrite(SEG_PINS[i], HIGH);
  }
  pinMode(9, OUTPUT);
  digitalWrite(9, HIGH);   // decimal point off
  for (uint8_t i = 0; i < 4; i++) {
    pinMode(DIGIT_PINS[i], OUTPUT);
    digitalWrite(DIGIT_PINS[i], HIGH);
  }
}

void loop() {
  for (uint8_t f = 0; f < FRAMES_PER_COUNT; f++) {
    for (uint8_t pos = 0; pos < 4; pos++) {
      showDigit(pos, digitAt(count, pos));
    }
  }

  count++;
  if (count > 9999) {
    count = 1;
  }
}

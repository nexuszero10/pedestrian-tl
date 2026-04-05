// Definisi Pin
const int btnPin = 2; // Pin Interrupt

// Pin LED Kendaraan
const int vRed = 4;
const int vYel = 5;
const int vGrn = 6;

// Pin LED Pedestrian 1
const int p1Red = 7;
const int p1Grn = 8;

// Pin LED Pedestrian 2
const int p2Red = 9;
const int p2Grn = 10;

volatile bool request = false; // Variabel flag interupsi

void setup() {
  // Set semua pin LED sebagai OUTPUT
  for (int i = 4; i <= 10; i++) {
    pinMode(i, OUTPUT);
  }

  // Menggunakan internal pull-up resistor untuk tombol
  pinMode(btnPin, INPUT_PULLUP);

  // Interrupt saat tombol ditekan (HIGH → LOW)
  attachInterrupt(digitalPinToInterrupt(btnPin), callCross, FALLING);

  // Kondisi awal
  digitalWrite(vGrn, HIGH);
  digitalWrite(p1Red, HIGH);
  digitalWrite(p2Red, HIGH);
}

void loop() {
  // Cek apakah ada request dari tombol
  if (request) {

    delay(500); // Jeda respon

    // 1. Kendaraan: hijau → kuning kedip → merah
    digitalWrite(vGrn, LOW);

    for (int i = 0; i < 3; i++) {
      digitalWrite(vYel, HIGH);
      delay(300);

      digitalWrite(vYel, LOW);
      delay(300);
    }

    digitalWrite(vRed, HIGH);

    // 2. Pedestrian hijau (5 detik)
    digitalWrite(p1Red, LOW);
    digitalWrite(p2Red, LOW);

    digitalWrite(p1Grn, HIGH);
    digitalWrite(p2Grn, HIGH);

    delay(5000);

    // 3. Pedestrian kembali merah
    digitalWrite(p1Grn, LOW);
    digitalWrite(p2Grn, LOW);

    digitalWrite(p1Red, HIGH);
    digitalWrite(p2Red, HIGH);

    // 4. Kendaraan kembali ke hijau
    digitalWrite(vRed, LOW);

    digitalWrite(vYel, HIGH);
    delay(2000);

    digitalWrite(vYel, LOW);
    digitalWrite(vGrn, HIGH);

    // Reset flag
    request = false;
  }
}

// Interrupt Service Routine (ISR)
void callCross() {
  request = true;
}
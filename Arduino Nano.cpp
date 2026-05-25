const byte PIN_LEFT  = A4;
const byte PIN_PLUS  = A5;
const byte PIN_START = 11;
const byte PIN_PAUSE = 10;

// Piny segmentów: A, B, C, D, E, F, G, KROPKA(DP)
const byte segPins[8] = {2, 3, 4, 5, 6, 7, 8, 9};

// Piny cyfr w poprawnej kolejności dla Twojego układu
const byte digPins[4] = {A0, A2, A1, A3};

// --- WIZUALNE MAPOWANIE CYFR ---
// 1 = segment włączony, 0 = wyłączony (Kolejność: A, B, C, D, E, F, G)
const byte cyfry[10][7] = {
  {1, 1, 1, 1, 1, 1, 0}, // 0
  {0, 1, 1, 0, 0, 0, 0}, // 1
  {1, 1, 0, 1, 1, 0, 1}, // 2
  {1, 1, 1, 1, 0, 0, 1}, // 3
  {0, 1, 1, 0, 0, 1, 1}, // 4
  {1, 0, 1, 1, 0, 1, 1}, // 5
  {1, 0, 1, 1, 1, 1, 1}, // 6
  {1, 1, 1, 0, 0, 0, 0}, // 7
  {1, 1, 1, 1, 1, 1, 1}, // 8
  {1, 1, 1, 1, 0, 1, 1}  // 9
};

// --- ZMIENNE PROGRAMU ---
byte wartosci[4] = {0, 0, 0, 0}; // [M, M, S, S]
int edytowanaPozycja = 3;        // Miga od prawej
bool odliczanieTrwa = false;     
long totalSeconds = 0;           // Czas odliczania w sekundach
unsigned long ostatniTick = 0;   // Do mierzenia 1 sekundy

// Zmienne do przycisków
bool lastLeft = HIGH, lastPlus = HIGH, lastStart = HIGH, lastPause = HIGH;

void setup() {
  for (int i = 0; i < 8; i++) {
    pinMode(segPins[i], OUTPUT);
  }
  for (int i = 0; i < 4; i++) {
    pinMode(digPins[i], OUTPUT);
    digitalWrite(digPins[i], LOW); 
  }
  
  pinMode(PIN_LEFT, INPUT_PULLUP);
  pinMode(PIN_PLUS, INPUT_PULLUP);
  pinMode(PIN_START, INPUT_PULLUP);
  pinMode(PIN_PAUSE, INPUT_PULLUP);
}

void loop() {
  // === 1. ODLICZANIE CZASU (CO 1 SEKUNDĘ) ===
  if (odliczanieTrwa) {
    if (millis() - ostatniTick >= 1000) { 
      ostatniTick += 1000;
      totalSeconds--;

      // Rozbij pozostały czas z powrotem na minuty i sekundy
      int minutyZostalo = totalSeconds / 60;
      int sekundyZostalo = totalSeconds % 60;

      wartosci[0] = minutyZostalo / 10;
      wartosci[1] = minutyZostalo % 10;
      wartosci[2] = sekundyZostalo / 10;
      wartosci[3] = sekundyZostalo % 10;

      // Koniec czasu
      if (totalSeconds <= 0) {
        odliczanieTrwa = false;
        edytowanaPozycja = 3;
      }
    }
  }

  // === 2. OBSŁUGA PRZYCISKÓW ===
  bool currentLeft = digitalRead(PIN_LEFT);
  if (currentLeft == LOW && lastLeft == HIGH) {
    if (!odliczanieTrwa) {
      edytowanaPozycja--; 
      if (edytowanaPozycja < 0) edytowanaPozycja = 3;
    } else {
      odliczanieTrwa = false; // "Stop i Reset" podczas działania
    }
    delay(50); 
  }
  lastLeft = currentLeft;

  bool currentPlus = digitalRead(PIN_PLUS);
  if (currentPlus == LOW && lastPlus == HIGH) {
    if (!odliczanieTrwa) {
      wartosci[edytowanaPozycja]++;
      
      // Zabezpieczenie dla dziesiątek sekund (max to 5, czyli 59 sekund)
      if (edytowanaPozycja == 2) {
        if (wartosci[edytowanaPozycja] > 5) wartosci[edytowanaPozycja] = 0;
      } else {
        // Dla pozostałych cyfr max to 9
        if (wartosci[edytowanaPozycja] > 9) wartosci[edytowanaPozycja] = 0;
      }
    }
    delay(50);
  }
  lastPlus = currentPlus;

  bool currentStart = digitalRead(PIN_START);
  if (currentStart == LOW && lastStart == HIGH) {
    if (!odliczanieTrwa) {
      // Oblicz całkowity czas w sekundach
      int minutyStart = wartosci[0] * 10 + wartosci[1];
      int sekundyStart = wartosci[2] * 10 + wartosci[3];
      totalSeconds = (minutyStart * 60) + sekundyStart;
      
      if (totalSeconds > 0) {
        odliczanieTrwa = true;
        ostatniTick = millis();
      }
    }
    delay(50);
  }
  lastStart = currentStart;

  bool currentPause = digitalRead(PIN_PAUSE);
  if (currentPause == LOW && lastPause == HIGH) {
    odliczanieTrwa = false; 
    delay(50);
  }
  lastPause = currentPause;

  // === 3. WYŚWIETLANIE ===
  for (int i = 0; i < 4; i++) {
    // Miganie podczas edycji
    if (!odliczanieTrwa && edytowanaPozycja == i) {
      if ((millis() / 250) % 2 == 0) continue; 
    }

    wyswietlCyfre(i, wartosci[i]);
  }
}
// --- FUNKCJA RYSUJĄCA CYFRĘ ---
void wyswietlCyfre(int pozycja, int wartosc) {
  // Wyłącz cyfry
  for (int j = 0; j < 4; j++) digitalWrite(digPins[j], LOW);

  // Ustaw segmenty 
  for (int s = 0; s < 7; s++) {
    digitalWrite(segPins[s], cyfry[wartosc][s]);
  }
  
  // WŁĄCZ KROPKĘ PO MINUTACH (pozycja nr 1 to druga cyfra od lewej)
  if (pozycja == 1) {
    digitalWrite(segPins[7], HIGH); 
  } else {
    digitalWrite(segPins[7], LOW);
  }

  // Włącz wybraną cyfrę
  digitalWrite(digPins[pozycja], HIGH);
  delay(2);
  digitalWrite(digPins[pozycja], LOW);
}

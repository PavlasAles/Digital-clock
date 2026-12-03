
#include <ThreeWire.h>
#include <RtcDS1302.h>

// ======================================
// 1. NASTAVENI PINU - MENIT PODLE POTREBY
// ======================================

// BCD - spolecne pro vsech 6 displeju
#define BCD_A 2
#define BCD_B 3
#define BCD_C 4
#define BCD_D 5

// LE - kazdy CD4511 ma vlastni pin
// Poradi displeju zleva doprava: HH:MM:SS
#define LE_HODINY_DESITKY  6
#define LE_HODINY_JEDNOTKY 7
#define LE_MINUTY_DESITKY  8
#define LE_MINUTY_JEDNOTKY 9
#define LE_SEKUNDY_DESITKY 10
#define LE_SEKUNDY_JEDNOTKY 11

// RTC DS1302
#define RTC_CE   A0
#define RTC_IO   A1
#define RTC_SCLK A2

// ======================================
// 2. NASTAVENI RTC
// ======================================

// Pri prvnim nahrani 1.
// Po nastaveni casu zmen na 0 a znovu nahraj.
#define NASTAVIT_CAS_Z_POCITACE 0
ThreeWire myWire(RTC_IO, RTC_SCLK, RTC_CE);
RtcDS1302<ThreeWire> Rtc(myWire);

// ======================================
// 3. SEZNAM VSECH LE PINU
// ======================================

const byte LE_PINS[] = {
  LE_HODINY_DESITKY,
  LE_HODINY_JEDNOTKY,
  LE_MINUTY_DESITKY,
  LE_MINUTY_JEDNOTKY,
  LE_SEKUNDY_DESITKY,
  LE_SEKUNDY_JEDNOTKY
};

// ======================================
// 4. NASTAVENI BCD
// ======================================

void nastavBCD(byte cislo)
{
  digitalWrite(BCD_A, (cislo >> 0) & 1);
  digitalWrite(BCD_B, (cislo >> 1) & 1);
  digitalWrite(BCD_C, (cislo >> 2) & 1);
  digitalWrite(BCD_D, (cislo >> 3) & 1);
}

// ======================================
// 5. ZAPIS JEDNE CISLICE
// ======================================

void zapisCislici(byte lePin, byte cislo)
{
  // Vsechny displeje nejprve podrzi svou hodnotu
  for (byte i = 0; i < 6; i++)
  {
    digitalWrite(LE_PINS[i], HIGH);
  }

  // Nastaveni BCD hodnoty
  nastavBCD(cislo);

  // Vybereme pouze jeden displej
  digitalWrite(lePin, LOW);
  delayMicroseconds(5);

  // Ulozime hodnotu do jeho pameti
  digitalWrite(lePin, HIGH);
}

// ======================================
// 6. ZOBRAZENI CELEHO CASU
// ======================================

void zobrazCas(byte hodiny, byte minuty, byte sekundy)
{
  zapisCislici(LE_HODINY_DESITKY, hodiny / 10);
  zapisCislici(LE_HODINY_JEDNOTKY, hodiny % 10);

  zapisCislici(LE_MINUTY_DESITKY, minuty / 10);
  zapisCislici(LE_MINUTY_JEDNOTKY, minuty % 10);

  zapisCislici(LE_SEKUNDY_DESITKY, sekundy / 10);
  zapisCislici(LE_SEKUNDY_JEDNOTKY, sekundy % 10);
}

// ======================================
// 7. SETUP
// ======================================

void setup()
{
  Serial.begin(9600);

  // BCD vystupy
  pinMode(BCD_A, OUTPUT);
  pinMode(BCD_B, OUTPUT);
  pinMode(BCD_C, OUTPUT);
  pinMode(BCD_D, OUTPUT);

  // LE vystupy
  for (byte i = 0; i < 6; i++)
  {
    pinMode(LE_PINS[i], OUTPUT);
    digitalWrite(LE_PINS[i], HIGH);
  }

  // Inicializace RTC
  Rtc.Begin();

  Rtc.SetIsWriteProtected(false);
  Rtc.SetIsRunning(true);

  RtcDateTime casZPocitace(__DATE__, __TIME__);

  if (NASTAVIT_CAS_Z_POCITACE || !Rtc.IsDateTimeValid())
  {
    Rtc.SetDateTime(casZPocitace);
  }

  Serial.println("DIGITALNI HODINY SPUSTENY");
}

// ======================================
// 8. HLAVNI PROGRAM
// ======================================

byte posledniSekunda = 255;

void loop()
{
  RtcDateTime ted = Rtc.GetDateTime();

  if (!ted.IsValid())
  {
    Serial.println("CHYBA RTC!");
    delay(500);
    return;
  }

  // Aktualizace displeju pouze pri zmene sekundy
  if (ted.Second() != posledniSekunda)
  {
    posledniSekunda = ted.Second();

    zobrazCas(
      ted.Hour(),
      ted.Minute(),
      ted.Second()
    );

    // Vypis do serioveho monitoru
    if (ted.Hour() < 10) Serial.print("0");
    Serial.print(ted.Hour());
    Serial.print(":");

    if (ted.Minute() < 10) Serial.print("0");
    Serial.print(ted.Minute());
    Serial.print(":");

    if (ted.Second() < 10) Serial.print("0");
    Serial.println(ted.Second());
  }

  delay(50);
}

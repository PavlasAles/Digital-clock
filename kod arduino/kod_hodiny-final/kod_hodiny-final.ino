#include <ThreeWire.h>
#include <RtcDS1302.h>

// ======================================================
// DIGITALNI HODINY - Arduino Nano Every + DS1302 + 6x 4511
// ======================================================
// Tlacitka (NC, stisknuto = HIGH):
//   MODE  - spusti nastaveni, dalsim stiskem prepina hodiny -> minuty -> sekundy -> ulozit
//   PLUS  - zvysi hodnotu, pri podrzeni se opakuje a zrychluje
//   MINUS - snizi hodnotu, pri podrzeni se opakuje a zrychluje
//
// DULEZITE (hardware): vyvod 4 (GND) obvodu DS1302 musi byt spojen
// s GND cele desky. Bez toho RTC bezi chaoticky.
// ======================================================

// ---------- 1. PINY ----------
// BCD - spolecne pro vsech 6 displeju
#define BCD_A 2
#define BCD_B 3
#define BCD_C 4
#define BCD_D 5

// LE - kazdy displej vlastni pin
#define LE_HODINY_DESITKY   6
#define LE_HODINY_JEDNOTKY  7
#define LE_MINUTY_DESITKY   8
#define LE_MINUTY_JEDNOTKY  9
#define LE_SEKUNDY_DESITKY  10
#define LE_SEKUNDY_JEDNOTKY 11

// RTC DS1302
#define RTC_CE   A0
#define RTC_IO   A1
#define RTC_SCLK A2

// NC tlacitka
#define BTN_MODE  A3
#define BTN_PLUS  A4
#define BTN_MINUS A5

// ---------- 2. RTC ----------
// 1 = pri nahrani kodu nastavit cas podle pocitace (kompilace)
// 0 = bezne spusteni
#define NASTAVIT_CAS_Z_POCITACE 0

// Kontrolni bajt v pameti DS1302 (zalohovane baterii).
// Pokud po zapnuti chybi, RTC prisel o napajeni (vybita baterie, vadna baterie,
// spatne zapojeni) a cas se musi znovu nastavit.
const byte RTC_MAGIC = 0xA5;
const byte RTC_MAGIC_ADRESA = 0;

ThreeWire myWire(RTC_IO, RTC_SCLK, RTC_CE);
RtcDS1302<ThreeWire> Rtc(myWire);

const unsigned long INTERVAL_CTENI_RTC = 100;   // jak casto se cte RTC (ms)
unsigned long posledniCteniRtc = 0;
byte posledniSekunda = 255;

// ---------- 3. LE PINY ----------
const byte LE_PINS[] = {
  LE_HODINY_DESITKY,
  LE_HODINY_JEDNOTKY,
  LE_MINUTY_DESITKY,
  LE_MINUTY_JEDNOTKY,
  LE_SEKUNDY_DESITKY,
  LE_SEKUNDY_JEDNOTKY
};

// ---------- 4. TLACITKA ----------
struct Tlacitko {
  byte pin;
  bool surovyStav;
  bool stabilniStav;
  unsigned long casZmeny;
  unsigned long casStisku;
  unsigned long casDalsihoOpakovani;
};

Tlacitko modeBtn  = {BTN_MODE,  LOW, LOW, 0, 0, 0};
Tlacitko plusBtn  = {BTN_PLUS,  LOW, LOW, 0, 0, 0};
Tlacitko minusBtn = {BTN_MINUS, LOW, LOW, 0, 0, 0};

const unsigned long DEBOUNCE_CAS      = 30;    // ms
const unsigned long OPAKOVANI_PRVNI   = 400;   // ms do prvniho opakovani pri podrzeni
const unsigned long OPAKOVANI_POMALE  = 180;   // ms mezi kroky (prvni faze)
const unsigned long PRECHOD_RYCHLE    = 1500;  // ms podrzeni, po kterem se zrychli
const unsigned long OPAKOVANI_RYCHLE  = 50;    // ms mezi kroky (rychla faze)

const byte UDALOST_ZADNA     = 0;
const byte UDALOST_STISK     = 1;
const byte UDALOST_OPAKOVANI = 2;

// ---------- 5. NASTAVENI CASU ----------
// 0 = normalni provoz, 1 = hodiny, 2 = minuty, 3 = sekundy
byte rezimNastaveni = 0;

byte nastavHodiny  = 0;
byte nastavMinuty  = 0;
byte nastavSekundy = 0;

// ---------- 6. BLIKANI ----------
unsigned long posledniBliknuti = 0;
bool blikStav = true;
const unsigned long INTERVAL_BLIKANI = 400;

// ======================================================
// TLACITKA
// ======================================================
// NC tlacitko: nestisknuto = LOW, stisknuto = HIGH.
// Vraci UDALOST_STISK pri stisku a (je-li povoleno) UDALOST_OPAKOVANI pri podrzeni.
byte cteniTlacitka(Tlacitko &b, bool opakovat)
{
  unsigned long ted = millis();
  bool cteni = digitalRead(b.pin);

  if (cteni != b.surovyStav)
  {
    b.surovyStav = cteni;
    b.casZmeny = ted;
  }

  if ((ted - b.casZmeny >= DEBOUNCE_CAS) && (cteni != b.stabilniStav))
  {
    b.stabilniStav = cteni;

    if (b.stabilniStav == HIGH)
    {
      b.casStisku = ted;
      b.casDalsihoOpakovani = ted + OPAKOVANI_PRVNI;
      return UDALOST_STISK;
    }
  }

  if (opakovat && b.stabilniStav == HIGH &&
      (long)(ted - b.casDalsihoOpakovani) >= 0)
  {
    unsigned long drzeno = ted - b.casStisku;
    b.casDalsihoOpakovani = ted + ((drzeno >= PRECHOD_RYCHLE) ? OPAKOVANI_RYCHLE : OPAKOVANI_POMALE);
    return UDALOST_OPAKOVANI;
  }

  return UDALOST_ZADNA;
}

// ======================================================
// DISPLEJE
// ======================================================
void nastavBCD(byte cislo)
{
  digitalWrite(BCD_A, (cislo >> 0) & 1);
  digitalWrite(BCD_B, (cislo >> 1) & 1);
  digitalWrite(BCD_C, (cislo >> 2) & 1);
  digitalWrite(BCD_D, (cislo >> 3) & 1);
}

void zapisCislici(byte lePin, byte cislo)
{
  for (byte i = 0; i < 6; i++)
  {
    digitalWrite(LE_PINS[i], HIGH);
  }

  nastavBCD(cislo);

  digitalWrite(lePin, LOW);
  delayMicroseconds(5);
  digitalWrite(lePin, HIGH);
}

void zobrazCas(byte hodiny, byte minuty, byte sekundy)
{
  zapisCislici(LE_HODINY_DESITKY,   hodiny / 10);
  zapisCislici(LE_HODINY_JEDNOTKY,  hodiny % 10);

  zapisCislici(LE_MINUTY_DESITKY,   minuty / 10);
  zapisCislici(LE_MINUTY_JEDNOTKY,  minuty % 10);

  zapisCislici(LE_SEKUNDY_DESITKY,  sekundy / 10);
  zapisCislici(LE_SEKUNDY_JEDNOTKY, sekundy % 10);
}

// Cislo 10 = prazdny displej (4511 zhasne)
void zobrazCasNastaveni()
{
  bool zhasniHodiny  = (rezimNastaveni == 1) && !blikStav;
  bool zhasniMinuty  = (rezimNastaveni == 2) && !blikStav;
  bool zhasniSekundy = (rezimNastaveni == 3) && !blikStav;

  zapisCislici(LE_HODINY_DESITKY,   zhasniHodiny  ? 10 : nastavHodiny  / 10);
  zapisCislici(LE_HODINY_JEDNOTKY,  zhasniHodiny  ? 10 : nastavHodiny  % 10);

  zapisCislici(LE_MINUTY_DESITKY,   zhasniMinuty  ? 10 : nastavMinuty  / 10);
  zapisCislici(LE_MINUTY_JEDNOTKY,  zhasniMinuty  ? 10 : nastavMinuty  % 10);

  zapisCislici(LE_SEKUNDY_DESITKY,  zhasniSekundy ? 10 : nastavSekundy / 10);
  zapisCislici(LE_SEKUNDY_JEDNOTKY, zhasniSekundy ? 10 : nastavSekundy % 10);
}

// ======================================================
// RTC
// ======================================================
bool casJePlatny(const RtcDateTime &t)
{
  return t.IsValid() && t.Hour() < 24 && t.Minute() < 60 && t.Second() < 60;
}

void zapisCasDoRtc(const RtcDateTime &t)
{
  Rtc.SetIsWriteProtected(false);
  Rtc.SetIsRunning(true);
  Rtc.SetDateTime(t);
  Rtc.SetMemory(RTC_MAGIC_ADRESA, RTC_MAGIC);
}

void zahajNastaveni()
{
  RtcDateTime ted = Rtc.GetDateTime();

  nastavHodiny  = (ted.Hour()   < 24) ? ted.Hour()   : 0;
  nastavMinuty  = (ted.Minute() < 60) ? ted.Minute() : 0;
  nastavSekundy = (ted.Second() < 60) ? ted.Second() : 0;

  rezimNastaveni = 1;

  blikStav = true;
  posledniBliknuti = millis();

  Serial.println("NASTAVENI CASU");
  Serial.println("Nastavujes hodiny.");
}

void ulozCas()
{
  RtcDateTime ted = Rtc.GetDateTime();
  RtcDateTime zaklad = casJePlatny(ted) ? ted : RtcDateTime(__DATE__, __TIME__);

  RtcDateTime novyCas(
    zaklad.Year(),
    zaklad.Month(),
    zaklad.Day(),
    nastavHodiny,
    nastavMinuty,
    nastavSekundy
  );

  zapisCasDoRtc(novyCas);

  rezimNastaveni = 0;
  blikStav = true;
  posledniSekunda = 255;

  Serial.println("CAS ULOZEN DO RTC!");
}

void zmenHodnotu(int smer)
{
  if (rezimNastaveni == 1)
  {
    int hodnota = nastavHodiny + smer;
    if (hodnota > 23) hodnota = 0;
    if (hodnota < 0)  hodnota = 23;
    nastavHodiny = hodnota;
  }
  else if (rezimNastaveni == 2)
  {
    int hodnota = nastavMinuty + smer;
    if (hodnota > 59) hodnota = 0;
    if (hodnota < 0)  hodnota = 59;
    nastavMinuty = hodnota;
  }
  else if (rezimNastaveni == 3)
  {
    int hodnota = nastavSekundy + smer;
    if (hodnota > 59) hodnota = 0;
    if (hodnota < 0)  hodnota = 59;
    nastavSekundy = hodnota;
  }
}

// ======================================================
// SETUP
// ======================================================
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

  // NC tlacitka
  pinMode(BTN_MODE,  INPUT_PULLUP);
  pinMode(BTN_PLUS,  INPUT_PULLUP);
  pinMode(BTN_MINUS, INPUT_PULLUP);

  // vychozi stav tlacitek podle skutecneho stavu pinu
  modeBtn.surovyStav  = modeBtn.stabilniStav  = digitalRead(BTN_MODE);
  plusBtn.surovyStav  = plusBtn.stabilniStav  = digitalRead(BTN_PLUS);
  minusBtn.surovyStav = minusBtn.stabilniStav = digitalRead(BTN_MINUS);

  // RTC
  Rtc.Begin();
  Rtc.SetIsWriteProtected(false);

  if (!Rtc.GetIsRunning())
  {
    Rtc.SetIsRunning(true);
  }

  bool zalohaOk = (Rtc.GetMemory(RTC_MAGIC_ADRESA) == RTC_MAGIC);
  bool potrebaNastavit = false;
  RtcDateTime kompilace(__DATE__, __TIME__);

  if (NASTAVIT_CAS_Z_POCITACE)
  {
    zapisCasDoRtc(kompilace);
    Serial.println("CAS NASTAVEN Z POCITACE");
  }
  else if (!zalohaOk || !casJePlatny(Rtc.GetDateTime()))
  {
    // RTC prisel o napajeni nebo vraci nesmysly -> zacni od casu kompilace
    // a rovnou nech uzivatele cas nastavit.
    zapisCasDoRtc(kompilace);
    potrebaNastavit = true;
    Serial.println("RTC BEZ ZALOHY (baterie / GND?) - NASTAV CAS");
  }

  Serial.println("DIGITALNI HODINY SPUSTENY");

  if (potrebaNastavit)
  {
    zahajNastaveni();
  }
}

// ======================================================
// LOOP
// ======================================================
void loop()
{
  byte eMode  = cteniTlacitka(modeBtn,  false);
  byte ePlus  = cteniTlacitka(plusBtn,  rezimNastaveni != 0);
  byte eMinus = cteniTlacitka(minusBtn, rezimNastaveni != 0);

  // ---------- MODE ----------
  if (eMode == UDALOST_STISK)
  {
    if (rezimNastaveni == 0)
    {
      zahajNastaveni();
    }
    else if (rezimNastaveni < 3)
    {
      rezimNastaveni++;
      blikStav = true;
      posledniBliknuti = millis();

      if (rezimNastaveni == 2) Serial.println("Nastavujes minuty.");
      if (rezimNastaveni == 3) Serial.println("Nastavujes sekundy.");
    }
    else
    {
      ulozCas();
    }

    posledniSekunda = 255;
  }

  // ---------- PLUS / MINUS (stisk i podrzeni) ----------
  if (rezimNastaveni != 0)
  {
    if (ePlus != UDALOST_ZADNA)
    {
      zmenHodnotu(1);
      blikStav = true;
      posledniBliknuti = millis();
    }

    if (eMinus != UDALOST_ZADNA)
    {
      zmenHodnotu(-1);
      blikStav = true;
      posledniBliknuti = millis();
    }
  }

  // ---------- NORMALNI PROVOZ ----------
  if (rezimNastaveni == 0)
  {
    if (millis() - posledniCteniRtc >= INTERVAL_CTENI_RTC)
    {
      posledniCteniRtc = millis();

      RtcDateTime ted = Rtc.GetDateTime();

      if (!casJePlatny(ted))
      {
        Serial.println("CHYBA RTC!");
        return;
      }

      if (ted.Second() != posledniSekunda)
      {
        posledniSekunda = ted.Second();

        zobrazCas(ted.Hour(), ted.Minute(), ted.Second());

        if (ted.Hour()   < 10) Serial.print("0");
        Serial.print(ted.Hour());
        Serial.print(":");
        if (ted.Minute() < 10) Serial.print("0");
        Serial.print(ted.Minute());
        Serial.print(":");
        if (ted.Second() < 10) Serial.print("0");
        Serial.println(ted.Second());
      }
    }
  }

  // ---------- NASTAVOVANI CASU ----------
  else
  {
    if (millis() - posledniBliknuti >= INTERVAL_BLIKANI)
    {
      posledniBliknuti = millis();
      blikStav = !blikStav;
    }

    zobrazCasNastaveni();
    delay(5);
  }
}

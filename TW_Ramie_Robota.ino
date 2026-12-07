#include <VarSpeedServo.h>

VarSpeedServo serwo01; // Podstawa - Pin 3
VarSpeedServo serwo02; // Ramię - Pin 4
VarSpeedServo serwo03; // Łokieć - Pin 5
VarSpeedServo serwo04; // Nadgarstek - Pin 8
VarSpeedServo serwo05; // Pochył nadgarstka - Pin 9
VarSpeedServo serwo06; // Chwytak - Pin 6

// --- USTAWIENIA CHWYTAKA ---
const int KAT_OTWARTY = 110;   
const int KAT_ZAMKNIETY = 180;  

// --- ZMIENNE DO PAMIĘCI RUCHÓW ---
const int MAX_KROKOW = 50;                  
int zapisanePozycje[MAX_KROKOW][6];         
int iloscKrokow = 0;                        
bool trybOdtwarzania = false;               
int predkoscOdtwarzania = 700;              


int predkoscRuchu = 40; 


int aktualnePozycje[6] = {90, 180, 50, 150, 50, KAT_OTWARTY}; 

void setup() {
  serwo01.write(90, predkoscRuchu, false);   
  serwo02.write(180, predkoscRuchu, false);  
  serwo03.write(50, predkoscRuchu, false);   
  serwo04.write(150, predkoscRuchu, false);  
  serwo05.write(50, predkoscRuchu, false);   
  
  serwo06.write(KAT_OTWARTY, 180, false);  

  serwo01.attach(3);
  serwo02.attach(4);
  serwo03.attach(5);
  serwo04.attach(8);
  serwo05.attach(9);
  serwo06.attach(6);

  Serial.begin(9600);
 
  Serial.setTimeout(20); 
}

void loop() {
  // --- 1. ODBIÓR DANYCH Z BLUETOOTH ---
  if (Serial.available() > 0) {
    String dane = Serial.readString();
    dane.trim(); 

    if (dane.length() > 0) {
      
      if (dane.startsWith("ss")) {
        predkoscOdtwarzania = dane.substring(2).toInt(); 
      }
      else if (dane.startsWith("s1")) {
        aktualnePozycje[0] = constrain(dane.substring(2).toInt(), 0, 180);
        if (!trybOdtwarzania) serwo01.write(aktualnePozycje[0], predkoscRuchu, false);
      }
      else if (dane.startsWith("s2")) {
        aktualnePozycje[1] = constrain(dane.substring(2).toInt(), 0, 180);
        if (!trybOdtwarzania) serwo02.write(aktualnePozycje[1], predkoscRuchu, false);
      }
      else if (dane.startsWith("s3")) {
        aktualnePozycje[2] = constrain(dane.substring(2).toInt(), 0, 180);
        if (!trybOdtwarzania) serwo03.write(aktualnePozycje[2], predkoscRuchu, false);
      }
      else if (dane.startsWith("s4")) {
        aktualnePozycje[3] = constrain(dane.substring(2).toInt(), 0, 180);
        if (!trybOdtwarzania) serwo04.write(aktualnePozycje[3], predkoscRuchu, false);
      }
      else if (dane.startsWith("s5")) {
        aktualnePozycje[4] = constrain(dane.substring(2).toInt(), 0, 180);
        if (!trybOdtwarzania) serwo05.write(aktualnePozycje[4], predkoscRuchu, false);
      }
      else if (dane.startsWith("s6")) {
        int wartoscSuwaka = constrain(dane.substring(2).toInt(), 0, 100);
        
       
        if (wartoscSuwaka > 97) wartoscSuwaka = 100; 
        if (wartoscSuwaka < 3)  wartoscSuwaka = 0;   
        
        aktualnePozycje[5] = map(wartoscSuwaka, 0, 100, KAT_OTWARTY, KAT_ZAMKNIETY);
        
        if (!trybOdtwarzania) serwo06.write(aktualnePozycje[5], 180, false);
      }

      // --- OBSŁUGA PRZYCISKÓW PAMIĘCI ---
      else if (dane == "ZAPISZ") {
        if (iloscKrokow < MAX_KROKOW) {
          for (int i = 0; i < 6; i++) {
            zapisanePozycje[iloscKrokow][i] = aktualnePozycje[i];
          }
          iloscKrokow++;
        }
      } 
      else if (dane == "RESET") {
        iloscKrokow = 0;          
        trybOdtwarzania = false;  
      } 
      else if (dane == "URUCHOM") {
        trybOdtwarzania = true;   
      } 
      else if (dane == "PAUZA") {
        trybOdtwarzania = false;  
      } 
    }
  }

  // --- 2. TRYB ODTWARZANIA W PĘTLI ---
  if (trybOdtwarzania && iloscKrokow > 0) {
    for (int i = 0; i < iloscKrokow; i++) {
      
      if (Serial.available() > 0) {
        String komenda = Serial.readString();
        komenda.trim();
        
        if (komenda == "PAUZA") { 
          trybOdtwarzania = false; 
          break; 
        }
        else if (komenda == "RESET") { 
          trybOdtwarzania = false; 
          iloscKrokow = 0; 
          break; 
        }
        else if (komenda.startsWith("ss")) {
          predkoscOdtwarzania = komenda.substring(2).toInt();
        }
      }

      serwo01.write(zapisanePozycje[i][0], predkoscRuchu, false);
      serwo02.write(zapisanePozycje[i][1], predkoscRuchu, false);
      serwo03.write(zapisanePozycje[i][2], predkoscRuchu, false);
      serwo04.write(zapisanePozycje[i][3], predkoscRuchu, false);
      serwo05.write(zapisanePozycje[i][4], predkoscRuchu, false);
      
      serwo06.write(zapisanePozycje[i][5], 180, false);
      
      delay(predkoscOdtwarzania);
      
      if (!trybOdtwarzania) break; 
    }
  }
}
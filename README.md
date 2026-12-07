# Ramie_Robota
Aplikacja MIT App Inventor oraz kod do obsługi stanowiska - ramię robota.
1. Przygotowanie stanowiska i zasady bezpieczeństwa 
•	Przed podłączeniem zasilania należy upewnić się, że manipulator jest stabilnie osadzony na stalowej płycie bazowej, a przewody zasilające i sygnałowe są prawidłowo wpięte. 
•	Z obszaru roboczego (strefy zasięgu ramienia) należy usunąć wszelkie zbędne przedmioty, które mogą spowodować kolizję podczas ruchu. 
2. Uruchomienie układu i połączenie z aplikacją mobilną 
•	Podłączyć wtyczkę zewnętrznego zasilacza sieciowego do gniazdka elektrycznego. 
•	Odczekać kilka sekund na inicjalizację mikrokontrolera Arduino Uno. Wszystkie sześć osi manipulatora ustawi się wtedy samoczynnie w zaprogramowanej pozycji bazowej. 
•	Na urządzeniu mobilnym z systemem Android zainstalować wyeksportowany plik instalacyjny aplikacji sterującej (.apk), uruchomić aplikację oraz upewnić się, że moduł Bluetooth w telefonie jest włączony. 
•	Na ekranie głównym aplikacji nacisnąć przycisk Szukaj, a następnie Połącz i z listy dostępnych urządzeń wybrać moduł komunikacyjny manipulatora (HM-01). 
•	Poprawne nawiązanie łączności zostanie potwierdzone zmianą statusu w aplikacji na podświetlony na zielono komunikat „Połączono”. Od tego momentu układ jest gotowy do pracy. 
3. Sterowanie ręczne
•	W trybie manualnym operator steruje każdym z sześciu stopni swobody niezależnie za pomocą suwaków opisanych nazwami poszczególnych osi (podstawa, ramię, łokieć, obrót nadgarstka, pochył nadgarstka oraz chwytak). 
•	Przesunięcie wybranego suwaka powoduje płynny ruch odpowiadającego mu serwomechanizmu do zadanej pozycji kątowej. 
•	W razie potrzeby za pomocą dodatkowego suwaka prędkości można na bieżąco regulować dynamikę przemieszczania się ramienia.
4. Programowanie i odtwarzanie sekwencji ruchów 
Tryb uczenia pozwala na zapisanie w pamięci układu złożonej trajektorii i jej cykliczne powtarzanie, np. w celu symulacji zautomatyzowanego przenoszenia detali z taśmy produkcyjnej do pojemnika zbiorczego: 
•	Za pomocą suwaków sterowania ręcznego ustawić manipulator w pierwszym punkcie docelowym (np. nad obiektem do pobrania). 
•	Nacisnąć przycisk ZAPISZ. Aktualne położenia wszystkich osi zostaną zapisane jako pierwszy krok programu, co zostanie potwierdzone aktualizacją licznika zapisanych pozycji na ekranie aplikacji. 
•	Przestawić osie manipulatora do kolejnego punktu trajektorii (np. zaciśnięcie szczęk chwytaka, uniesienie ramienia, obrót nad pojemnik, otwarcie chwytaka) i po każdym ruchu nacisnąć przycisk ZAPISZ. Po zaprogramowaniu całej sekwencji nacisnąć przycisk URUCHOM. Robot rozpocznie wtedy automatyczne, cykliczne odtwarzanie zapisanych ruchów w pętli. 
•	Aby wstrzymać wykonywanie cyklu w dowolnym momencie, należy użyć przycisku PAUZA. Ponowne naciśnięcie URUCHOM wznawia pracę. 
•	Aby zakończyć pracę w trybie automatycznym oraz wyczyścić zapisaną w pamięci sekwencję kroków, należy nacisnąć przycisk RESET.
5. Zakończenie pracy 
•	Zatrzymać wykonywanie sekwencji przyciskiem RESET i za pomocą suwaków sprowadzić ramię manipulatora do bezpiecznej pozycji spoczynkowej. 
•	Rozłączyć połączenie Bluetooth i zamknąć aplikację mobilną. 
•	Odłączyć zasilacz sieciowy od gniazdka elektrycznego. 

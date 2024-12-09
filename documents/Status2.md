# Statusrapport 2024-12-09

## Förra Veckan:
Under förra veckan började arbetet med koden, och vi skapade den underliggande strukturen med en finite statemachine, som kan köra olika script beroende vilket stadie som spelet befinner sig i. Vi har även gjort en inputManager-klass som hanterar vilket tangenter som spelaren trycker på. En enkel spelarkaraktär är skapad i form av en cirkel som kan röra sig över skärmen. En första spelplan är skapad som använder sprites för att rita upp vad som är mark (gräs) och vad som är hinder (väggar). Kollisionshantering med hindren är ännu ej implementerat.

## Backlog:

Projektet ligger i bra fas efter förra veckans arbete och har bara ett fåtal mindre saker som vi inte hann med.

+ Spelarkaraktärens attack
+ Kravspecifikation, komplettera för VG
+ Designdokument, komplettering

## Denna Vecka:

Under den här veckan kan vi dela upp arbetet mer mellan oss och fokusera mer på individuella delar, vilket innebär att projektet kommer kunna röra sig framåt i en snabbare takt. Målet är att de flesta ska-kraven från designdokumentet ska vara uppfyllda till slutet av den här arbetsveckan.

*Krav:*

(Alve)
1. Spelarkaraktären ska implementeras enligt tidigare ställda krav.
3. Om spelarkaraktären kolliderar med fiender ska spelaren ta skada och förlora HP.

(Jocke)
2. Fiender ska implementeras
6. Antalet fiender som skapas och kan vistas på skärmen ska öka ju längre spelomgången håller på. +1 fiende var 5:e sekund.
7. Fiender ska röra sig mot spelarkaraktären.

(Mattias)
4. När spelarens HP når noll ska spelomgången vara över och en slutskärm ska visas med spelarens poäng och val för omstart eller avslut.

(Gemensam:)
9. När en fiendes HP når noll ska fienden försvinna och spelarens XP ska öka med +1XP.

(Casper)
10. När spelaren samlat en viss mängd XP ska spelaren få möjlighet att uppgradera sin karaktär. Detta sker genom en meny som visas på skärmen, spelet pausas och spelaren får välja mellan minst två power-ups. Dessa power-ups ökar antingen spelarens maximala hälsopoäng med +5HP eller ökar spelarens hastighet med 5%.

Utöver de ställda kraven så ska även enklare GUI implementeras som visar spelarens hälsopoäng.
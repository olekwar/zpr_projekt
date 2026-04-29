# Narzędzie do synchronizacji katalogów

## Opis projektu

Projekt to aplikacja napisana w C++, która służy do synchronizacji katalogów między komputerem lokalnym a serwerem zdalnym przez SSH. Program działa podobnie do narzędzia Unison – wykrywa zmiany po obu stronach (dodanie, usunięcie, modyfikacja plików) i doprowadza do tego, żeby oba katalogi miały taką samą zawartość.

Synchronizacja jest dwukierunkowa, czyli zmiany mogą być przenoszone zarówno z lokalnego systemu na serwer, jak i odwrotnie. Program potrafi też wykrywać konflikty (np. gdy ten sam plik został zmieniony w obu miejscach).

---

## Główne funkcjonalności

- łączenie się z serwerem przez SSH,
- skanowanie katalogów lokalnych i zdalnych,
- wykrywanie zmian na podstawie sum kontrolnych,
- kopiowanie nowych i zmienionych plików,
- usuwanie plików, które zostały skasowane po jednej ze stron,
- wykrywanie konfliktów i informowanie użytkownika,
- komunikaty w języku polskim,
- dostęp do GUI (Qt).

---

## Wymagania

Projekt był tworzony i testowany na:

- Ubuntu 24.04 LTS

Wymagane pakiety:

    build-essential
    cmake
    libssh-dev
    libssl-dev
    libgtest-dev
    qt6-base-dev
    qt6-base-private-dev

---

## Instalacja zależności

    sudo apt install -y build-essential cmake libssh-dev libssl-dev libgtest-dev qt6-base-dev qt6-base-private-dev

---

## Budowanie projektu

W katalogu z repozytorium:

    mkdir build
    cd build
    cmake ..
    make -j$(nproc)

---

## Uruchomienie

Po zbudowaniu programu:

    ./zpr_sync

---

## Autorzy

- Mateusz Kowalczuk  
- Aleksander Tytus
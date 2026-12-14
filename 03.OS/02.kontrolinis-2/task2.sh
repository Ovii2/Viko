#!/bin/bash

file1=""
file2=""
result=""

read_file() {
  local file=""

  while true; do
    read -r -p "Įveskite failo kelią: " file
    if [ -f "$file" ]; then
      echo "$file"
      return 0
    fi
    echo "Tai ne failas, bandykite dar kartą." >&2
  done
}

compare_files() {
  local count1
  local count2

  if [ -z "$file1" ] || [ -z "$file2" ]; then
    echo "Pirmiausia įveskite abu failus." >&2
    return 1
  fi

  count1=$(wc -m <"$file1")
  count2=$(wc -m <"$file2")

  if [ "$count1" -gt "$count2" ]; then
    result="Daugiau simbolių turi $file1 ($count1 > $count2)"
  elif [ "$count2" -gt "$count1" ]; then
    result="Daugiau simbolių turi $file2 ($count2 > $count1)"
  else
    result="Abu failai turi po $count1 simbolių"
  fi

  echo "Apskaičiuota."
}

show_result() {
  if [ -z "$result" ]; then
    echo "Rezultato dar nėra. Pirmiausia pasirinkite 3 punktą." >&2
    return 1
  fi

  echo "$result"
}

while true; do
  echo
  echo "1. Failo 1 įvedimas"
  echo "2. Failo 2 įvedimas"
  echo "3. Apskaičiuoti kuris failas turi daugiau simbolių"
  echo "4. Rezultato parodymas"
  echo "5. Išeiti"
  read -r -p "Pasirinkite: " choice

  if [ "$choice" = "1" ]; then
    file1=$(read_file)
    result=""
  elif [ "$choice" = "2" ]; then
    file2=$(read_file)
    result=""
  elif [ "$choice" = "3" ]; then
    compare_files
  elif [ "$choice" = "4" ]; then
    show_result
  elif [ "$choice" = "5" ]; then
    echo "Viso gero!"
    break
  else
    echo "Neteisingas pasirinkimas." >&2
  fi
done

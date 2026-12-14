#!/bin/bash

rows=6
max_count=10
min_count=1

for ((i = 1; i <= rows; i++)); do
  count=$((max_count - 2 * (i - 1)))

  if [ "$count" -lt "$min_count" ]; then
    count=$min_count
  fi

  spaces=$((2 * (max_count - count)))

  for ((s = 0; s < spaces; s++)); do
    echo -n " "
  done

  for ((j = 0; j < count; j++)); do
    echo -n "$i "
  done

  echo
done

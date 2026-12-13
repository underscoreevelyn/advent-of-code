# evelyn's aoc 2026

wait a second, i can just branch off my last year's repo and not have to fuck around with copying anything. this is great!

time: (i'm uploading this to github i think, someone tell me if it shows up as a table)
|day   |runtime|
|------|-------|
|day 1 |2.6 ms |
|day 2 |2.3 ms |
|day 3 |62.6 ms|
|day 4 |3.4 ms |
|day 5 |5.6 s  |
|day 6 |2.3 ms |
|day 7 |80.1 ms|
|day 8 |1.6 ms |
|day 9 |5.7 s  |
|day 10|790 ms |
|day 11|19.3 s (oof) |
|day 12|357 ms |
|total |31.9 s (ok admittedly this is mostly just the three slow days :/) |

memory leaked:
|day   |leakage|
|------|-------|
|day 1 |0 (yay)|
|day 2 |0 (yay)|
|day 3 |4 KB   |
|day 4 |0 (yay)|
|day 5 |0 (yay)|
|day 6 |0 (yay)|
|day 7 |19.3 MB|
|day 8 |80 B   |
|day 9 |0 (yay)|
|day 10|9.5 MB |
|day 11|4.2 MB |
|day 12|0 (yay)|
|total |33,036,938 bytes|

SOOOOOOOO close to doubling my score from last year. i unfortunately completely forgot i had heap arrays at my disposal for the first half and so i didn't leak a bunch of memory that i 100% could have. i also had to free a bunch of memory so that the astar searches wouldn't crash my computer, which makes me unbelievably sad. my new year's resolution is to leak 1 terrabyte over the course of next year

consider this repo public domain

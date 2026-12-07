# couldn't get the fancy makefile to work so i just gave up and generated it with javascript smfh

CC=clang
CFLAGS=-Wall -g

all: day1 day2 day3 day4 day5 day6 day7 day8 day9 day10 day11 day12

day1: day1.c common.c
	$(CC) $(CFLAGS) day1.c -o day1

day2: day2.c common.c
	$(CC) $(CFLAGS) day2.c -o day2

day3: day3.c common.c
	$(CC) $(CFLAGS) day3.c -o day3

day4: day4.c common.c
	$(CC) $(CFLAGS) day4.c -o day4

day5: day5.c common.c
	$(CC) $(CFLAGS) day5.c -o day5

day6: day6.c common.c
	$(CC) $(CFLAGS) day6.c -o day6

day7: day7.c common.c
	$(CC) $(CFLAGS) -lz3 day7.c -o day7

day8: day8.c common.c
	$(CC) $(CFLAGS) day8.c -o day8

day9: day9.c common.c
	$(CC) $(CFLAGS) day9.c -o day9

day10: day10.c common.c
	$(CC) $(CFLAGS) day10.c -o day10

day11: day11.c common.c
	$(CC) $(CFLAGS) day11.c -o day11

day12: day12.c common.c
	$(CC) $(CFLAGS) day12.c -o day12


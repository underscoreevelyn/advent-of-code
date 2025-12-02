#include "common.c"

void part1(char* input) {
	StringSlice slice = slice_from_cstr(input);

	char buf[1024] = {0};
	int64_t sum = 0;

	for (StringSlice line = split_by_delimiter(&slice, ','); line.length != -1; line = split_by_delimiter(&slice, ',')) {
		char* data = line.data;
		int64_t first = strtol(data, &data, 10);
		int64_t last = strtol(data + 1, NULL, 10);
		println("%.*s\n%ld,%ld", line.length, line.data, first, last);
		for (int64_t i = first; i <= last; i++) {
			int bytes_written = snprintf(buf, 1023, "%ld", i);
			if (bytes_written == 1023) eprintln("ran out of space in buf");
			int len = strlen(buf);
			if (len % 2 == 1) continue;
			len = len / 2;
			if (strncmp(buf, buf + len, len) == 0) {
				println("%s", buf);
				sum += i;
			}
		}
	}

	answer("%ld", sum);
}

void part2(char* input) {
	StringSlice slice = slice_from_cstr(input);

	char buf[1024] = {0};
	int64_t sum = 0;

	for (StringSlice line = split_by_delimiter(&slice, ','); line.length != -1; line = split_by_delimiter(&slice, ',')) {
		char* data = line.data;
		int64_t first = strtol(data, &data, 10);
		int64_t last = strtol(data + 1, NULL, 10);
		println("%ld,%ld", first, last);
		for (int64_t i = first; i <= last; i++) {
			int bytes_written = snprintf(buf, 1023, "%ld", i);
			if (bytes_written == 1023) eprintln("ran out of space in buf");
			int len = strlen(buf);
			// stupid way works! yay
			for (int repeats = 2; repeats <= len; repeats++) {
				if (len % repeats != 0) continue;
				int repeat_size = len / repeats;
				for (int j = 1; j < repeats; j++) {
					println("comparing %.*s to %.*s", repeat_size, buf, repeat_size, buf + (j * repeat_size));
					if (strncmp(buf, buf + (j * repeat_size), repeat_size) != 0) {
						goto fail;
					}
				}
				println("%s", buf);
				sum += i;
				break;
			fail:
				(void)0; // linter complains if i don't put anything here 👍
			}
		}
	}

	answer("%ld", sum);
}

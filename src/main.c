#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Macros for colors
#define RED "\033[31m"
#define GREEN "\033[32m"
#define YELLOW "\033[33m"
#define BLUE "\033[34m"
#define RESET "\033[0m"

// Buffer size to store file content
#define BUFFER_SIZE 1024

static void print_usage()
{
	puts("catatonic filename 1 [filename2 filename 3 ... filenameN]\n");
	puts("Prints content of files.");
}

static void print_filename(const char *path)
{
	char separator[1024] = {'\0'};
	int len = (int)strlen(path);
	for (int i = 0; i < len; i++) {
		separator[i] = '=';
	}
	printf(BLUE);
	puts(separator);
	puts(path);
	puts(separator);
	printf(RESET);
}
int main(int argc, char *argv[])
{
	if (argc <= 1) {
		// no arguments given (the first argument is the name of the
		// program being executed)
		print_usage();
		return EXIT_FAILURE;
	}

	//skip the program name in `argc`
	for (int i = 1; i < argc; i++) {
		const char *path = argv[i];

		FILE *fp = fopen(path, "r");
		if (fp == nullptr) {
			perror(path);
			// we try to continue with the other files
			continue;
		}
		// print the filename with its full path as seen in the command
		// line argument.
		// TODO: print only the filename with its extension.
		print_filename(path);
		// try reading the contents of the file and printing it to stdout
		char chunk[BUFFER_SIZE] = {'\0'};
		size_t read_items;
		while ((read_items = fread(chunk, 1, BUFFER_SIZE, fp))) {
			fwrite(chunk, 1, BUFFER_SIZE, stdout);
		}

		if (fclose(fp) == EOF) {
			perror(path);
			return EXIT_FAILURE;
		}
	}

	return EXIT_SUCCESS;
}

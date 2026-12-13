#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static void print_usage()
{
	puts("catatonic filename 1 [filename2 filename 3 ... filenameN]\n");
	puts("Prints content of files.");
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
		puts(path);
		int len = (int) strlen(path);
		for (int i = 0; i < len; i++) {
			putchar('=');
		}
		puts("");
		// try reading the contents of the file and printing it to stdout
		int c;

		while ((c = fgetc(fp)) != EOF) {
			putchar(c);
		}
		if (fclose(fp) == EOF) {
			perror(path);
			return EXIT_FAILURE;
		}
	}

	return EXIT_SUCCESS;
}

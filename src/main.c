#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <dirent.h>

// Macros for colors
#define RED "\033[31m"
#define GREEN "\033[32m"
#define YELLOW "\033[33m"
#define BLUE "\033[34m"
#define RESET "\033[0m"

// Buffer size to store file content
#define BUFFER_SIZE 1024

bool is_directory(const char *path)
{
	struct stat buf;

	if (stat(path, &buf) == 0) {
		if (S_ISDIR(buf.st_mode)) {
			return true;
		}
	}
	return false;
}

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
	puts("\n");
	printf(GREEN);
	puts(separator);
	puts(path);
	puts(separator);
	printf(RESET);
}

static int cat(const char *path)
{
	FILE *fp = fopen(path, "r");
	if (fp == nullptr) {
		perror(path);
		// we try to continue with the other files
		return EXIT_FAILURE;
	}
	// print the filename with its full path as seen in the command
	// line argument.
	// TODO: print only the filename with its extension.
	print_filename(path);
	// try reading the contents of the file and printing it to stdout
	char chunk[BUFFER_SIZE] = {'\0'};
	size_t read_items;
	while ((read_items = fread(chunk, 1, BUFFER_SIZE, fp))) {
		fwrite(chunk, 1, read_items, stdout);
	}

	if (fclose(fp) == EOF) {
		perror(path);
		return EXIT_FAILURE;
	}
	return EXIT_SUCCESS;
}

// Function to ignore any files or directory names that starts with a dot (`.`)
// character.
bool ignore (const char *path)
{
	char *fragment = strrchr(path, '/');
	if (fragment == nullptr) {
		return false;
	}
	if (*(fragment + 1) == '.') {
		puts(path);
		return true;
	}
	return false;
}

int walkdir(const char *path)
{
	DIR *directory = opendir(path);
	if (directory == nullptr) {
		perror(path);
		return EXIT_FAILURE;
	}
	struct dirent *entry;

	while ((entry = readdir(directory)) != nullptr) {
		char *current_entry = entry->d_name;
		char *comb_path = (char *)malloc(1024);
		if (comb_path) {
			strcpy(comb_path, path);
			comb_path[1023] = '\0';
		}
		strcat(comb_path, "/");
		strcat(comb_path, entry->d_name);
		current_entry = comb_path;
		// Check here if it's a dot directory
		if (ignore(current_entry)) {
			continue;
		}
		if (is_directory(current_entry)) {
			walkdir(current_entry);
		} else {
			// check for errors while reading file
			if (cat(current_entry) == EXIT_FAILURE) {
				continue;
			}
		}
		
		free(comb_path);
	}

	if (closedir(directory) != 0) {
		perror("failed to close directory");
		return EXIT_FAILURE;
	};

	return EXIT_SUCCESS;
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

		if (is_directory(path)) {
			int dir_status = walkdir(path);
			if (dir_status == EXIT_FAILURE) {
				perror(path);
				return dir_status;
			}
			continue;
		}

		// check for errors while reading file
		if (cat(path) == EXIT_FAILURE) {
			continue;
		}
	}

	return EXIT_SUCCESS;
}

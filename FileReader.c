#include <stdio.h>
#include <stdlib.h>
#include "FileReader.h"

char* read_file_from(char* file_path, size_t *len) {

	FILE* fd = NULL;
	char* buffer = NULL;

	if (fopen_s(&fd, file_path, "rb") != 0) {
		fprintf_s(stderr, "Error while opening file: %s\n", file_path);
		return NULL;
	}
	
	if (fseek(fd, 0L, SEEK_END) != 0) {
		fprintf_s(stderr, "Error while seeking file: %s\n", file_path);
		goto error;
	}

	long size = ftell(fd);

	if (size < 0) {
		fprintf_s(stderr, "Error while telling file: %s\n", file_path);
		goto error;
	}

	buffer = malloc((size_t)size + 1);
	if (buffer == NULL) {
		fprintf_s(stderr, "Buy more ram LMAO\n");
		goto error;
	}

	if (fseek(fd, 0L, SEEK_SET) != 0) {		
		fprintf_s(stderr, "Error while seeking file: %s\n", file_path);
		goto error;
	}

	size_t bytes_read = fread(buffer, sizeof(char), (size_t)size, fd);
	
	if (bytes_read != (size_t)size) {
		if (ferror(fd) != 0)
			fprintf_s(stderr, "Error reading file: %s\n", file_path);
		else
			fprintf_s(stderr, "Unexpected end of file: %s\n", file_path);

		goto error;
	}

	buffer[bytes_read] = '\0';
	*len = (rsize_t)size;
	fclose(fd);
	return buffer;

error:
	if (buffer != NULL) free(buffer);
	fclose(fd);
	return NULL;

}
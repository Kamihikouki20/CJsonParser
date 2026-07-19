#include <ctype.h>
#include <stdbool.h>
#include <stdlib.h>
#include <string.h>
#include "Array.h"
#include "Tokenize.h"

Lexer lexer_new(char* buffer, size_t content_len) {
	Lexer l = { 0 };
	l.file = buffer;
	l.content_len = content_len;
	l.cursor = 0;
	return l;
}


void chop_char(Lexer* l) {
	if(l->cursor < l->content_len)
		l->cursor += 1;
}

void lexer_trim_left(Lexer* l)
{
	while (l->cursor < l->content_len && isspace(l->file[l->cursor])) {
		chop_char(l, 1);
	}
}

bool is_symbol_start(char x)
{
	return isalpha(x) || x == '_';
}

bool is_symbol(char x)
{
	return isalnum(x) || x == '_';
}

char current(Lexer* l) {
	if (l->cursor < l->content_len) {
		return l->file[l->cursor];
	}
	return '\0';
}
char peek(Lexer* l) {
	if (l->cursor + 1 < l->content_len) {
		return l->file[l->cursor + 1];
	}
	return '\0';
}

Token next(Lexer* l) {
	Token t = { 0 };
	lexer_trim_left(l);

	if (l->cursor >= l->content_len) return t;

	switch (current(l)) {
		
		case ',': t.type = TT_COMMA;         chop_char(l); return t;
		case '{': t.type = TT_OPEN_BRACE;    chop_char(l); return t;
		case '}': t.type = TT_CLOSE_BRACE;   chop_char(l); return t;
		case ':': t.type = TT_COLON;         chop_char(l); return t;
		case '[': t.type = TT_OPEN_BRACKET;  chop_char(l); return t;
		case ']': t.type = TT_CLOSE_BRACKET; chop_char(l); return t;

	}

	if (isdigit(current(l))) {
		t.type = TT_NUMBER;
		size_t start = l->cursor;
		size_t end = start;		
		while (l->cursor < l->content_len && isdigit(current(l))) {
			chop_char(l);
			end += 1;
		}
		size_t len = end - start;
		char* buffer = malloc(len + 1);
		memcpy(buffer, l->file + start, len);
		buffer[len] = '\0';

		t.content = buffer;
		t.content_len = len;
		return t;
	}

	if (is_symbol_start(current(l))) {
		
		size_t start = l->cursor;
		size_t end = start;
		while (l->cursor < l->content_len && is_symbol_start(current(l))) {
			chop_char(l);
			end += 1;
		}
		//chop_char(l);
		size_t len = end - start;

		char* buffer = malloc(len + 1);
		if (buffer == NULL) {
			exit(1);
		}

		memcpy(buffer, l->file + start, len);
		buffer[len] = '\0';

		if (strcmp(buffer, "null") == 0) {
			t.type = TT_NULL;			
		}
		if (strcmp(buffer, "true") == 0) {
			t.type = TT_TRUE;			
		}
		if (strcmp(buffer, "false") == 0) {
			t.type = TT_FALSE;			
		}
		free(buffer);
		return t;
		
	}

	if (current(l) == '"') {
		t.type = TT_LITERAL;
		chop_char(l);
		size_t start = l->cursor;
		size_t end = start;
		while (l->cursor < l->content_len && current(l) != '"') {
			chop_char(l);
			end += 1;
		}
		chop_char(l);
		size_t len = end - start;

		char* buffer = malloc(len + 1);
		if (buffer == NULL) {			
			exit(1);
		}

		memcpy(buffer, l->file + start, len);
		buffer[len] = '\0';

		

		t.content = buffer;
		t.content_len = len;
		return t;

	}
	chop_char(l);
	return t;
}

Tokens create_tokens(Lexer* l) {

	Tokens tokens = { 0 };
	Token t = next(l);
	while (t.type != TT_END) {
		da_append(tokens, t);
		t = next(l);
	}
	da_append(tokens, next(l));
	return tokens;
}
#pragma once
#include <stddef.h>

typedef enum {
	
	TT_END = 0,
	TT_COMMA,
	TT_OPEN_BRACE,
	TT_CLOSE_BRACE,
	TT_LITERAL,
	TT_COLON,
	TT_NUMBER,
	TT_TRUE,
	TT_FALSE,
	TT_NULL,
	TT_OPEN_BRACKET,
	TT_CLOSE_BRACKET

}TokenType;

typedef struct {

	TokenType type;
	char* content;
	size_t content_len;

}Token;

typedef struct {

	size_t count;
	size_t capacity;
	Token* items;

}Tokens;

typedef struct {

	char* file;
	size_t cursor;
	size_t content_len;

} Lexer;

Lexer lexer_new(char* buffer, size_t content_len);
Tokens create_tokens(Lexer* l);
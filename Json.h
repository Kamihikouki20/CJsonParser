#pragma once
#include <stdbool.h>
#include "Tokenize.h"

typedef enum {
	Node_Literal = 0,
	Node_Int,
	Node_Float,
	Node_True,
	Node_False,
	Node_Null,
	Node_Array,
	Node_Json,
} NodeType;

typedef struct _NodeArray NodeArray;
typedef struct _Node JsonItem;

typedef struct _NodeArray{
	size_t count;
	size_t capacity;
	JsonItem* items;
} NodeArray;

typedef struct _Node {
	
	NodeType type;
	char* key;
	union {

		char* literal;
		int int_number;
		float float_number;
		bool boolean;
		NodeArray array;		

	} value;

} JsonItem;


JsonItem parse(Tokens* token_list );
NodeArray get_array(JsonItem* json, char* key);
JsonItem get_json(JsonItem* json, char* key);
char* get_string(JsonItem* json, char* key);
int get_int(JsonItem* json, char* key);

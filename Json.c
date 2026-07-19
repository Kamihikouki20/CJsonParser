#include <assert.h>
#include <stdlib.h>
#include <string.h>
#include "Json.h"
#include "Array.h"

JsonItem parse_key_value(size_t* index, Token* token_list);
NodeArray parse_array(size_t* index, Token* token_list);
JsonItem parse_json(size_t* index, Token* token_list);

Token consume(size_t* index, Tokens* token_list) {
	if (*index >= token_list->count) {
		return token_list->items[token_list->count - 1];
	}
	return token_list->items[(*index)++];
}

JsonItem parse_json(size_t* index, Token* token_list) {
	JsonItem ret = { 0 };
	ret.type = Node_Json;

	Token t = consume(index, token_list); //We take the first {

	assert(t.type == TT_OPEN_BRACE);

	NodeArray arr = { 0 };
	while (t.type != TT_CLOSE_BRACE) {

		JsonItem item = parse_key_value(index, token_list);
		da_append(arr, item);


		t = consume(index, token_list);
		if (t.type == TT_COMMA)
			t = consume(index, token_list);
		(*index)--;
	}
	ret.value.array = arr;
	return ret;
}

NodeArray parse_array(size_t* index, Token* token_list) {
	NodeArray arr = { 0 };
	Token t = consume(index, token_list);
	while (t.type != TT_CLOSE_BRACKET) {
		
		JsonItem item = { 0 };
		switch (t.type)
		{
		case TT_NUMBER:
			item.type = Node_Int;
			item.value.int_number = atoi(t.content);
			break;

		case TT_LITERAL:
			item.type = Node_Literal;
			item.value.literal = t.content;
			break;
		case TT_FALSE:
			item.type = Node_False;			
			break;
		case TT_TRUE:
			item.type = Node_True;
			break;

		case TT_NULL:
			item.type = Node_Null;			
			break;

		case TT_OPEN_BRACKET:

			NodeArray arr = parse_array(index, token_list);
			item.type = Node_Array;
			item.value.array = arr;

			break;

		case TT_OPEN_BRACE:
			(*index)--;
			JsonItem inner = parse_json(index, token_list);
			item.type = Node_Json;
			item.value.array.capacity = inner.value.array.capacity;
			item.value.array.count = inner.value.array.count;
			item.value.array.items = inner.value.array.items;

			break;
		}
		da_append(arr, item);

		
		t = consume(index, token_list);
		if (t.type == TT_COMMA)
			t = consume(index, token_list);
	}
	return arr;
}

JsonItem parse_key_value(size_t* index, Token* token_list) {

	JsonItem item = { 0 };

	Token t = consume(index, token_list);
	char* key = t.content;
	item.key = key;

	t = consume(index, token_list);
	assert(t.type == TT_COLON);

	t = consume(index, token_list);
	switch (t.type)
	{
	case TT_NUMBER:
		item.type = Node_Int;
		item.value.int_number = atoi(t.content);
		break;
		
	case TT_LITERAL:
		item.type = Node_Literal;
		item.value.literal = t.content;
		break;
	case TT_FALSE:
		item.type = Node_False;
		break;
	case TT_TRUE:
		item.type = Node_True;
		break;
	case TT_NULL:		
		item.type = Node_Null;		
		break;

	case TT_OPEN_BRACKET:
		
		NodeArray arr = parse_array(index, token_list);
		item.type = Node_Array;
		item.value.array = arr;

		break;

	case TT_OPEN_BRACE:
		(*index)--;
		JsonItem inner = parse_json(index, token_list);
		consume(index, token_list);
		item.type = Node_Json;		
		item.value.array.capacity = inner.value.array.capacity;
		item.value.array.count = inner.value.array.count;
		item.value.array.items = inner.value.array.items;
		
		break;
	}
	
	return item;
}



JsonItem parse(Tokens* token_list) {
	size_t index = 0;
	return parse_json(&index, token_list);	
}

int get_key_index(JsonItem* json, char* key) {
	for (size_t i = 0;i < json->value.array.count;i++) {

		char* k = json->value.array.items[i].key;
		if (strcmp(k, key) == 0) {
			return (int)i;
		}
	}
	return -1;
}

char* get_string(JsonItem* json, char* key) {

	assert(json->type == Node_Json);
	int index = get_key_index(json, key);
	assert(index > -1);
	return json->value.array.items[index].value.literal;

}
int get_int(JsonItem* json, char* key) {
	assert(json->type == Node_Json);
	int index = get_key_index(json, key);
	assert(index > -1);
	return json->value.array.items[index].value.int_number;
}

NodeArray get_array(JsonItem* json, char* key) {
	assert(json->type == Node_Json);
	int index = get_key_index(json, key);
	return json->value.array.items[index].value.array;
}

JsonItem get_json(JsonItem* json, char* key) {
	assert(json->type == Node_Json);
	int index = get_key_index(json, key);
	assert(index > -1);
	JsonItem item;

	item.type = Node_Json;
	item.key = key;
	item.value.array.capacity = json->value.array.items[index].value.array.capacity;
	item.value.array.count = json->value.array.items[index].value.array.count;
	item.value.array.items = json->value.array.items[index].value.array.items;

	return item;
	
}
#include <stdio.h>
#include <stdlib.h>
#include "FileReader.h"
#include "Tokenize.h"
#include "Json.h"

void print_token(Token t) {
	switch (t.type) {
		case TT_END:
			printf("TT_END");
			break;
		case TT_COMMA:
			printf("TT_COMMA");
			break;
		case TT_OPEN_BRACE:
			printf("TT_OPEN_BRACE");
			break;
		case TT_CLOSE_BRACE:
			printf("TT_CLOSE_BRACE");
			break;
		case TT_LITERAL:
			printf("TT_LITERAL:%s %zu", t.content, t.content_len);
			break;
		case TT_COLON:
			printf("TT_COLON");
			break;
		case TT_NUMBER:
			printf("TT_NUMBER:%s %zu", t.content, t.content_len);
			break;
		case TT_FALSE:
			printf("TT_FALSE");
			break;
		case TT_TRUE:
			printf("TT_TRUE");
			break;
		case TT_NULL:
			printf("TT_NULL");
			break;
		case TT_OPEN_BRACKET:
			printf("TT_OPEN_BRACKET");
			break;
		case TT_CLOSE_BRACKET:
			printf("TT_CLOSE_BRACKE");
			break;
	}
}



int main(void) {
	size_t len = 0;
	char* file_buffer = read_file_from("./test.json", &len);
	if (file_buffer == NULL) {
		return EXIT_FAILURE;
	}
	
	Lexer l = lexer_new(file_buffer, len);
	Tokens token_list = create_tokens(&l);

	free(file_buffer);
	JsonItem json = parse(&token_list);

	printf("id: %d\n", get_int(&json, "id"));

	printf("isActive: %s\n",
		get_json(&json, "isActive").type == Node_True ? "true" : "false");

	printf("username: %s\n", get_string(&json, "username"));
	printf("email: %s\n", get_string(&json, "email"));

	// Profile object
	JsonItem profile = get_json(&json, "profile");

	printf("\nProfile:\n");
	printf("  firstName: %s\n", get_string(&profile, "firstName"));
	printf("  lastName: %s\n", get_string(&profile, "lastName"));
	printf("  age: %d\n", get_int(&profile, "age"));

	JsonItem phone = get_json(&profile, "phoneNumber");
	printf("  phoneNumber: ");
	if (phone.type == Node_Null)
		printf("null\n");
	else
		printf("%s\n", phone.value.literal);

	// Roles array
	NodeArray roles = get_array(&json, "roles");

	printf("\nRoles:\n");
	for (size_t i = 0; i < roles.count; i++)
	{
		printf("  [%zu] %s\n", i, roles.items[i].value.literal);
	}

	// Preferences object
	JsonItem preferences = get_json(&json, "preferences");

	printf("\nPreferences:\n");
	printf("  theme: %s\n", get_string(&preferences, "theme"));

	JsonItem notifications = get_json(&preferences, "notifications");

	printf("  notifications:\n");
	printf("    email: %s\n",
		get_json(&notifications, "email").type == Node_True ? "true" : "false");

	printf("    sms: %s\n",
		get_json(&notifications, "sms").type == Node_True ? "true" : "false");

	return 0;
}
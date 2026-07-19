#pragma once

#define da_append(arr, item)\
do {\
	if (arr.count >= arr.capacity) {\
		if (arr.capacity == 0) arr.capacity = 256;\
		else arr.capacity *= 2;\
		arr.items = realloc(arr.items, arr.capacity * sizeof(*arr.items));\
	}\
	arr.items[arr.count++] = item;\
} while (0)
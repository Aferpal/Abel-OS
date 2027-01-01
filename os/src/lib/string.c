#include "string.h"

uint32_t
strlen(const char *str)
{
	if (str == (void*)0) {
		return -1;
	}
	uint32_t res = 0;
	while (str[res] != 0) {
		res++;
	}
	return res;
}

uint32_t
strcmp(const char* str1, const char* str2)
{
	if (!str1 || !str2) {
		return 1;
	}

	if (strlen(str1) != strlen(str2)) {
		return 1;
	}

	while((*str1) && (*str2)) {
		if ((*str1) != (*str2)) {
			return 1;
		}
		str1++;
		str2++;
	}

	return 0;
}
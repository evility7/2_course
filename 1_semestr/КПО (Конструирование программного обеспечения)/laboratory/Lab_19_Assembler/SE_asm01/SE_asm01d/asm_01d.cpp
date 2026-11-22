#include "asm_01d.h"

int __stdcall getmin(int* arr, int len_arr) {
	int result = arr[0];

	for (int i = 0; i < len_arr; i++) {
		if (arr[i] < result) {
			result = arr[i];
		}
	}

	return result;
}

int __stdcall getmax(int* arr, int len_arr) {
	int result = arr[0];

	for (int i = 0; i < len_arr; i++) {
		if (arr[i] > result) {
			result = arr[i];
		}
	}

	return result;
}
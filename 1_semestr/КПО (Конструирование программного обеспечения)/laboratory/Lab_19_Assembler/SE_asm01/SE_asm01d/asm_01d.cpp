#include "asm_01d.h"

int getmin(int* arr, int len_arr) {
	int result = arr[0];

	for (int i = 0; i < len_arr; i++) {
		if (arr[i] < result) {
			result = arr[i];
		}
	}

	return result;
}

int getmax(int* arr, int len_arr) {
	int result = arr[0];

	for (int i = 0; i < len_arr; i++) {
		if (arr[i] > result) {
			result = arr[i];
		}
	}

	return result;
}
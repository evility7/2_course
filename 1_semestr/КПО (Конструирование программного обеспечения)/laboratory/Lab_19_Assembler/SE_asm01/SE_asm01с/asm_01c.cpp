#include <iostream>

extern "C" {
	int __stdcall getmin(int* pArr, int count);
	int __stdcall getmax(int* pArr, int count);
}

int main() {

	int arr[] = { 1, 2, -10, 7, 9 , -1, 7, 23, 4, -8 };
	int arr_len = sizeof(arr) / sizeof(arr[0]);
	int min_val = getmin(arr, arr_len);
	int max_val = getmax(arr, arr_len);

	std::cout << "getmax + getmin = " << max_val + min_val << "\n";

	return 0;
}
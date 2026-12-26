// Merge sort: unlike the one of the engine it does not change the order of equal elements

namespace GOTHIC_ENGINE {



	
	void merge(void* arr, size_t left, size_t mid, size_t right, size_t size, int(*compare)(const void*, const void*)) {
		char* left_arr = (char*)arr + left * size;
		char* right_arr = (char*)arr + mid * size;
		char* temp = new char[(right - left) * size];

		size_t i = 0, j = 0, k = 0;
		while (i < mid - left && j < right - mid) {
			if (compare(left_arr + i * size, right_arr + j * size) < 0) {
				memcpy(temp + k * size, left_arr + i * size, size);
				i++;
			}
			else {
				memcpy(temp + k * size, right_arr + j * size, size);
				j++;
			}
			k++;
		}

		while (i < mid - left) {
			memcpy(temp + k * size, left_arr + i * size, size);
			i++;
			k++;
		}

		while (j < right - mid) {
			memcpy(temp + k * size, right_arr + j * size, size);
			j++;
			k++;
		}

		memcpy((char*)arr + left * size, temp, (right - left) * size);
		delete[] temp;
	}

	void merge_sort(void* arr, size_t left, size_t right, size_t size, int(*compare)(const void*, const void*)) {
		if (left + 1 < right) {
			size_t mid = (left + right) / 2;
			merge_sort(arr, left, mid, size, compare);
			merge_sort(arr, mid, right, size, compare);
			merge(arr, left, mid, right, size, compare);
		}
	}

	void sortData(void* data, size_t num, size_t size, int(*compare)(const void*, const void*)) {
		merge_sort(data, 0, num, size, compare);
	}
}

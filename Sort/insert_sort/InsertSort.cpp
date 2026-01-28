#include <iostream>

void InsertSort(int arr[], int len){
    for(int  i = 1; i < len; ++i){
        int temp = arr[i];
        int j;
        for(j = i - 1; j >= 0 && arr[j] > temp; --j){
            arr[j + 1] = arr[j];
        }
        arr[j + 1] = temp;
    }
}
void GapInsertSort(int arr[], int len, int startIndex, int gap){
    for(int  i = startIndex + gap; i < len; i += gap){
        int temp = arr[i];
        int j;
        for(j = i - gap; j >= 0 && arr[j] > temp; j -= gap){
            arr[j + gap] = arr[j];
        }
        arr[j + gap] = temp;
    }
}

void ShellSort(int arr[], int len){
    for(int gap = len / 2; gap > 0; gap /= 2){
        for(int i = 0; i < gap; ++i)
            GapInsertSort(arr, len, i, gap);
    }
}

int main(){
    int nums[16] = {
        1, 3, 4, 10, 5, 6, 7, 9,
        0, 11, 12, 5, 3, 4, 5, 6
    };
    int len = 16;
    ShellSort(nums, len);
    for(int i = 0; i < len; ++i)
        std::cout<< nums[i] << " \n"[i == len - 1];

    return 0;
}
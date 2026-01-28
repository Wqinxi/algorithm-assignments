#include <iostream>

void swap(int &a, int &b){
    int temp = a;
    a = b;
    b = temp;
}
void SelectSort(int arr[], int len){
    for(int i = 0; i < len; ++i){
        int min = arr[i], minIndex = i;
        for(int j = i + 1; j < len; ++j){
            if(arr[j] < min){
                min = arr[j];
                minIndex = j;
            }
        }
        swap(arr[i], arr[minIndex]);
    }
}

int main(){
    int nums[16] = {
        1, 3, 4, 10, 5, 6, 7, 9,
        0, 11, 12, 5, 3, 4, 5, 6
    };
    int len = 16;
    SelectSort(nums, len);
    for(int i = 0; i < len; ++i)
        std::cout<< nums[i] << " \n"[i == len - 1];

    return 0;
}
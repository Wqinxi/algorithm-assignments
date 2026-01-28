#include <iostream>

void swap(int &a, int &b){
    int temp = a;
    a = b;
    b = temp;
}
void BubbleSort(int arr[], int len){
    for(int i = 0; i < len - 1; ++i){
        for(int j = 0; j < len - 1 - i; ++j){
            if(arr[j] > arr[j + 1])
                swap(arr[j], arr[j + 1]);
        }
    }
}

int main(){
    int nums[16] = {
        1, 3, 4, 10, 5, 6, 7, 9,
        0, 11, 12, 5, 3, 4, 5, 6
    };
    int len = 16;
    BubbleSort(nums, len);
    for(int i = 0; i < len; ++i)
        std::cout<< nums[i] << " \n"[i == len - 1];

    return 0;
}
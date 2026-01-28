#include<iostream>

int Partition(int arr[], int left, int right){
    int base = arr[left];
    while(left < right){
        while(left < right && arr[right] >= base)
            right--;
        arr[left] = arr[right];
        while(left < right && arr[left] <= base)
            left++;
        arr[right] = arr[left];
    }
    arr[left] = base;

    return left;
}


void QuickSort(int arr[], int left, int right){
    if(left < right){
        int pos = Partition(arr, left, right);
        QuickSort(arr, left, pos - 1);
        QuickSort(arr, pos + 1, right);
    }
}

int main(){
    int nums[16] = {
        1, 3, 4, 10, 5, 6, 7, 9,
        0, 11, 12, 5, 3, 4, 5, 6
    };
    int len = 16;
    QuickSort(nums, 0, len - 1);
    for(int i = 0; i < len; ++i)
        std::cout<< nums[i] << " \n"[i == len - 1];

    return 0;
}
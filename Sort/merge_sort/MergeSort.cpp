#include<iostream>



void Merge(int arr[], int left, int mid, int right){
    int len = right - left + 1;
    int *temp = new int[len];

    int l = left, r = mid + 1, k = 0;
    while(l <= mid && r <= right)
        temp[k++] = (arr[l] < arr[r])? arr[l++]: arr[r++];
    
    while(l <= mid)
        temp[k++] = arr[l++];
    while(r <= right)
        temp[k++] = arr[r++];

    for(int i = 0; i < len; ++i)
        arr[left + i] = temp[i];

    delete []temp;
}

// 0 ~ len - 1
void MergeSort(int arr[], int left, int right){
    if(left >= right)
        return;
    int mid = (left + right) >> 1;
    MergeSort(arr, left, mid);
    MergeSort(arr, mid + 1, right);
    Merge(arr, left, mid, right);
}

int main(){
    int nums[16] = {
        1, 3, 4, 10, 5, 6, 7, 9,
        0, 11, 12, 5, 3, 4, 5, 6
    };
    int len = 16;
    MergeSort(nums, 0, len - 1);
    for(int i = 0; i < len; ++i)
        std::cout<< nums[i] << " \n"[i == len - 1];

    return 0;
}
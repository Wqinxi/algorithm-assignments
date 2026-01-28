#include <vector>

using namespace std;

// 交换两个元素的值
void swap(int &a, int &b){
    int temp = a;
    a = b;
    b = temp;
}

// 选择排序
// 原理：每次找到未排序部分的最小元素，放到已排序部分的末尾
void SelectSort(vector<int>& arr){
    int len = arr.size();
    for(int i = 0; i < len-1; ++i){
        int min = arr[i], minIndex = i;
        for(int j = i + 1; j < len; ++j){
            if(arr[j] < min){
                min = arr[j];
                minIndex = j;
            }
        }
        swap(arr[i], arr[minIndex]); // 交换找到的最小值到当前排序位置
    }
}

// 冒泡排序
// 原理：相邻元素两两比较，每轮将最大的元素“冒泡”到最后
void BubbleSort(vector<int>& arr){
    int len = arr.size();
    for(int i = 0; i < len - 1; ++i){
        for(int j = 0; j < len - 1 - i; ++j){
            if(arr[j] > arr[j + 1]){
                swap(arr[j], arr[j + 1]); // 交换相邻两个顺序错误的元素
            }
        }
    }
}

// 插入排序
// 原理：将元素逐个插入到已排序部分的正确位置
void InsertSort(vector<int>& arr){
    int len = arr.size();
    for(int i = 1; i < len; ++i){
        int temp = arr[i]; // 记录当前待插入的元素
        int j;
        for(j = i - 1; j >= 0 && arr[j] > temp; --j){
            arr[j + 1] = arr[j]; // 向右移动元素，为插入腾出位置
        }
        arr[j + 1] = temp; // 插入到正确位置
    }
}

// 归并排序的合并过程
// 原理：合并两个有序子数组
void Merge(vector<int>& arr, int left, int mid, int right){
    int len = right - left + 1;
    int *temp = new int[len]; // 临时数组存放合并结果

    int l = left, r = mid + 1, k = 0;
    while(l <= mid && r <= right)
        temp[k++] = (arr[l] > arr[r]) ? arr[l++] : arr[r++];

    while(l <= mid)
        temp[k++] = arr[l++];
    while(r <= right)
        temp[k++] = arr[r++];

    for(int i = 0; i < len; ++i)
        arr[left + i] = temp[i]; // 拷贝回原数组

    delete []temp; 
}

// 归并排序的递归实现
void MergeSort(vector<int>& arr, int left, int right){
    if(left < right){
        int mid = (left + right) >> 1; // 取中点
        MergeSort(arr, left, mid); // 递归排序左半部分
        MergeSort(arr, mid + 1, right); // 递归排序右半部分
        Merge(arr, left, mid, right); // 合并两个有序部分
    }
}

// 归并排序封装接口
void MergeSortOverload(vector<int>& arr) {
    int len = arr.size();
    MergeSort(arr, 0, len - 1);
}

// 快速排序的分区函数
// 原理：选择一个基准值，使其左侧都小于它，右侧都大于它
int Partition(vector<int>& arr, int left, int right){
    int base = arr[left]; // 选择第一个元素作为基准值
    while(left < right){
        while(left < right && arr[right] >= base)
            right--;
        arr[left] = arr[right]; // 右侧找到小于基准的值，放到左侧
        while(left < right && arr[left] <= base)
            left++;
        arr[right] = arr[left]; // 左侧找到大于基准的值，放到右侧
    }
    arr[left] = base; // 放置基准值到最终位置
    return left; // 返回基准值位置
}

// 快速排序的递归实现
void QuickSort(vector<int>& arr, int left, int right){
    if(left < right){
        int pos = Partition(arr, left, right); // 划分区间
        QuickSort(arr, left, pos - 1); // 递归排序左半部分
        QuickSort(arr, pos + 1, right); // 递归排序右半部分
    }
}

// 快速排序封装接口
void QuickSortOverload(vector<int>& arr){
    int len = arr.size();
    QuickSort(arr, 0, len - 1);
}

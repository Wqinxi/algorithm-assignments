#include <iostream>
#include <vector>
#include <queue>
#include <ctime>
#include <cstdlib>
#include <fstream>

using namespace std;

vector<int> generateRandomArray(int n) {
    vector<int> arr(n);
    for (int i = 0; i < n; i++) {
        arr[i] = rand() % n; // 生成 [0, n) 的随机数
    }
    return arr;
}

// 使用选择排序找出前 10 大的元素
vector<int> partialSelectionSort(vector<int> arr) {
    vector<int> res;
    int maxIndex;
    for (int i = 0; i < 10; i++) { // 选择前 10 个最大值
        maxIndex = i;
        for (int j = i + 1; j < arr.size(); j++) {
            if (arr[j] > arr[maxIndex]) { // 找到当前未排序部分的最大值
                maxIndex = j;
            }
        }
        swap(arr[i], arr[maxIndex]); // 交换最大值到当前排序位置
        res.push_back(arr[i]);
    }
    return res;
}

// 使用小顶堆求解前 10 大元素
vector<int> heapBasedSort(vector<int> arr) {
    priority_queue<int, vector<int>, greater<int>> heap; // 最小堆
    for (int i = 0; i < 10; ++i) { // 先加入前 10 个元素
        heap.push(arr[i]);
    }
    for (int i = 10; i < arr.size(); ++i) {
        if (arr[i] > heap.top()) { // 只有当新元素比堆顶（最小值）大时才加入
            heap.pop(); // 弹出最小值
            heap.push(arr[i]);
        }
    }
    vector<int> res;
    for (int i = 0; i < 10; ++i) {
        res.push_back(heap.top()); // 提取堆中的 10 个最大元素
        heap.pop();
    }
    return res;
}


template <typename SortFunction>
double measureSortTime(SortFunction sortFunc, vector<vector<int>> &testSamples) {
    clock_t start, end;
    double totalTime = 0.0;
    
    for (auto &sample : testSamples) {
        vector<int> arr = sample; // 复制数据，避免修改原始样本
        start = clock();
        vector<int> res = sortFunc(arr);
        for (int i = 0; i < 10; ++i) cout << res[i] << " \n"[i == 9]; 
        end = clock();
        totalTime += double(end - start) / CLOCKS_PER_SEC; // 计算执行时间
    }
    
    return totalTime / testSamples.size(); // 计算平均时间
}


void writeIntoCsv(vector<double> result) {
    ofstream dataFile;
    dataFile.open("result.csv", ios::app); 
    int size = result.size();
    for (int i = 0; i < size; ++i)
        dataFile << result[i] << ",\n"[i == size - 1];
    dataFile.close();              
}


void testSort(int n) {
    const int testCases = 1; 
    srand(time(0)); 
    vector<vector<int>> testSamples(testCases);
    for (int i = 0; i < testCases; i++) {
        testSamples[i] = generateRandomArray(n); 
    }
    vector<double> result;
    result.push_back(n);
    result.push_back(measureSortTime(partialSelectionSort, testSamples)); // 记录选择排序时间
    result.push_back(measureSortTime(heapBasedSort, testSamples)); // 记录堆排序时间
    writeIntoCsv(result); 
}

int main() {
    int n = 10000 * 10000 * 10; // 设置测试数据规模
    testSort(n); 
    return 0;
}

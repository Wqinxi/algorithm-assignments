#include <iostream>
#include <vector>
#include <ctime>
#include <cstdlib> 
#include <fstream>
#include "sort.cpp"
using namespace std;

vector<int> generateRandomArray(int n) {
    vector<int> arr(n);
    for (int i = 0; i < n; i++) {
        arr[i] = rand() % n; // 生成 [0, n) 的随机数
    }
    return arr;
}

template <typename SortFunction>
double measureSortTime(SortFunction sortFunc, vector<vector<int>> &testSamples) {
    clock_t start, end;
    double totalTime = 0.0;
    
    for (auto &sample : testSamples) {
        vector<int> arr = sample; // 复制一份数据，避免修改原始数据
        start = clock();
        sortFunc(arr); // 执行排序
        end = clock();
        totalTime += double(end - start) / CLOCKS_PER_SEC; // 计算时间（秒）
    }
    
    return totalTime / testSamples.size(); // 返回平均时间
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
    const int testCases = 20; // 生成 20 组测试数据

    srand(time(0)); // 设置随机种子
    vector<vector<int>> testSamples(testCases);

    // 生成 20 组随机数组
    for (int i = 0; i < testCases; i++) {
        testSamples[i] = generateRandomArray(n);
    }

    vector<double> result;
    result.push_back(n);
    result.push_back(measureSortTime(SelectSort, testSamples));
    result.push_back(measureSortTime(BubbleSort, testSamples));
    result.push_back(measureSortTime(InsertSort, testSamples));
    result.push_back(measureSortTime(MergeSortOverload, testSamples));
    result.push_back(measureSortTime(QuickSortOverload, testSamples));
    writeIntoCsv(result);

}
int main() {
    int n = 10;
    while (n <= 50) {
        testSort(n*10000);
        n += 10;
    }
        
    return 0;
}
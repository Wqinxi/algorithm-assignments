#include <iostream>
#include <vector>
#include <algorithm>
#include<cmath>
#include <ctime>
#include <cstdlib>
#include <climits>
#include <chrono>

using namespace std;
using namespace std::chrono;

/*

任务:

Task1、给出解决问题的动态规划方程；

Task2、随机产生f，e的值，对小数据模型利用蛮力法测试算法的正确性, 其中f是楼层数，e是鸡蛋个数；

Task3、随机产生f，e的值，对不同数据规模测试算法效率，并与理论效率进行比对，请提供能处理的数据最大规模，注意要在有限时间内处理完；

Task4、该算法是否有效率提高的空间？包括空间效率和时间效率。

*/



// 蛮力法函数实现
int EggDrop_brute_force(int e, int f) {
    if (f == 0 || f == 1 || e == 1)
        return f;
    
    int min_trials = INT_MAX;
    for (int x = 1; x <= f; ++x) {
        int temp = max(EggDrop_brute_force(e - 1, x - 1), EggDrop_brute_force(e, f - x)) + 1;
        min_trials = min(min_trials, temp);
    }
    return min_trials;
}



// 动态规划算法实现
int EggDrop_dp(int e, int f) {
    vector<vector<int>> dp(e + 1, vector<int>(f + 1, 0));
    for (int i = 1; i <= e; ++i) {
        dp[i][0] = 0;
        dp[i][1] = 1;
    }
    for (int j = 1; j <= f; ++j)
        dp[1][j] = j;

    for (int i = 2; i <= e; ++i) {  
        for (int j = 2; j <= f; ++j) {  
            dp[i][j] = INT_MAX;  
            for (int x = 1; x <= j; ++x) {  
                // 状态转移方程
                int temp = max(dp[i-1][x-1], dp[i][j-x]) + 1;  // 找到两种情况的最坏结果
                dp[i][j] = min(dp[i][j], temp);  // 找到使尝试次数最少的x（最优解） // 更新最小尝试次数
            }
        }
    }
    return dp[e][f];
}



// 动态规划+二分查找算法实现
// 空间优化
int EggDrop_dp_binary_search(int e, int f) {
    vector<int> dp1(f + 1, 0);
    vector<int> dp2(f + 1, 0);

    for (int j = 1; j <= f; ++j) {
        dp1[j] = j;
    }

    for (int i = 2; i <= e; ++i) {
        dp2[0] = 0;
        dp2[1] = 1;
        for (int j = 2; j <= f; ++j) {
            int low = 1, high = j, best = j;
            while (low <= high) {
                int mid = (low + high) / 2;
                int break_count = dp1[mid - 1];  // dp[i-1][x-1]
                int not_break_count = dp2[j - mid];  // dp[i][j-x]
                // dp1和dp2分别是横坐标i-1和i对应的数组
                if (break_count > not_break_count) {
                    high = mid - 1;
                    best = min(best, break_count + 1);
                } else {
                    low = mid + 1;
                    best = min(best, not_break_count + 1);
                }
            }
            dp2[j] = best;
        }
        swap(dp1, dp2);
    }

    return dp1[f];
}



// 动态规划+决策单调性算法实现
int EggDrop_dp_monotonicity(int e, int f) {
    int *dp = new int [f + 1];
    for (int i = 0; i <= f; ++i) {
        dp[i] = i;
    }
    for (int i = 2; i <= e; ++i) {
        int *dp2 = new int[f + 1];
        int x = 1; 
        dp2[0] = 0;
        for (int j = 1; j <= f; ++j) {
            while (x < j && max(dp[x - 1], dp2[j - x]) >= max(dp[x], dp2[j - x - 1])) {
                // 如果x+1处的最大dp值更小，说明还没有找到最优点，x++
                // 当j增加的时候，x只会增大不会减小
                x++;
            }
            dp2[j] = 1 + max(dp[x - 1], dp2[j - x]);
        }
        for (int j = 1; j <= f; ++j) {
            dp[j] = dp2[j];
        }
    }
        return dp[f];
}



// 逆向思维法
int EggDrop_calculus(int e, int f) {
    if (f == 1) {  // 如果只有1层楼，直接返回1
        return 1;
    }

    // 初始化动态规划表，dp[i][j]表示最多i次尝试和最多j个鸡蛋的情况下能确定的最大楼层数
    vector<vector<int>> dp(f + 1, vector<int>(e + 1));
    
    // 初始化，1次尝试能确定的最大楼层数为1
    for (int j = 1; j <= e; ++j) {
        dp[1][j] = 1;
    }

    int ans = -1; 
    for (int i = 2; i <= f; ++i) {  
        for (int j = 1; j <= e; ++j) {  // 遍历每一个鸡蛋数量
            dp[i][j] = 1 + dp[i - 1][j - 1] + dp[i - 1][j];  // 递推公式
        }
        if (dp[i][e] >= f) {  // 如果能确定的楼层数大于等于总楼层数
            ans = i; 
            break;  // 跳出循环
        }
    }
    return ans;  // 返回答案
}



// 结果一致性测试
void Test() {
    int size = 30;
    // 随机产生f ，e的值，都为1到size的随机数
    int e = rand() % size + 1;
    int f = rand() % size + 1;
    // 重复测试50次
    for (int i = 0; i < 50; ++i) {
        int res1 = EggDrop_brute_force(e, f);
        int res2 = EggDrop_dp(e, f);
        int res3 = EggDrop_dp_binary_search(e, f);
        int res4 = EggDrop_dp_monotonicity(e, f);
        int res5 = EggDrop_calculus(e, f);
        if (res1 != res2 || res1 != res3 || res1 != res4 || res1 != res5) {
            // 若出现不同则终止
            cout << "Test failed!" << endl;
            return;
        }    
    }
    // 若均相同，则表示通过
    cout << "Test passed!" << endl;
}


// 蛮力法时间效率
// 蛮力法 & 动态规划
void Task1() {
    
    int e = 2;
    int fs[10] = {19, 20, 21, 22, 23, 24, 25, 26, 27, 28};

    //int es[10] = {2,3,4,5,6,7,8,9,10,11};
    //int f = 20;


    for(int i = 0; i < 10; i++){
        int f = fs[i];
        long long total_duration = 0;
        auto start_time = high_resolution_clock::now();
        int res1 = EggDrop_brute_force(e, f);
        //int res1 = EggDrop_dp(e, f);
        auto end_time = high_resolution_clock::now();
        auto duration = duration_cast<milliseconds>(end_time - start_time).count();
        total_duration += duration;

        printf("When f = %d and e = %d, the time taken: %lld ms\n", f, e, total_duration);
    }

}


// 动态规划算法时间效率
// 动态规划 & 动态规划加二分法
void Task2() {


    int e = 100;
    int fs[10] = {1000,2000,3000,4000,5000,6000,7000,8000,9000,10000};

    //int es[10] = {100,200,300,400,500,600,700,800,900,1000};
    //int f = 2000;


    for(int i = 0; i < 10; i++){
            int f = fs[i];
            long long total_duration = 0;
            auto start_time = high_resolution_clock::now();
            int res1 = EggDrop_dp(e, f);
            //int res1 = EggDrop_dp_binary_search(e, f);  // 加二分法
            auto end_time = high_resolution_clock::now();
            auto duration = duration_cast<milliseconds>(end_time - start_time).count();
            total_duration += duration;

            printf("When f = %d and e = %d, the time taken: %lld ms\n", f, e, total_duration);
    }

}


// 比较三种最优方法的时间效率
void Task3() {


    int f = 5000;
    int es[5] = {1000,2000,3000,4000,5000};

    //int fs[5] = {1000,2000,3000,4000,5000};
    //int e = 5000;

    for (int i = 0; i < 5; i++) {
        int e = es[i];
        long long total_duration = 0;
        auto start_time = high_resolution_clock::now();
        int res1 = EggDrop_dp_binary_search(e, f);
        //int res1 = EggDrop_dp_monotonicity(e, f);
        //int res1 = EggDrop_calculus(e, f);

        auto end_time = high_resolution_clock::now();
        auto duration = duration_cast<milliseconds>(end_time - start_time).count();
        total_duration += duration;

        printf("f = %d and e = %d, time = %lld ms\n", f, e, total_duration);

    }

}



int main() {

    Test();

    //Task1();
    //Task2();
    //Task3();

    return 0;
}
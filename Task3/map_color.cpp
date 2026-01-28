#include <iostream>
#include <fstream>
#include <ctime>
#include <iomanip>
#include <vector>
#include <chrono>
using namespace std;

#define VERTEX_NUM 450   // 结点数
#define COLOR_NUM 5    // 可选颜色总数
#define SECOND_PREC 6  // 精度

const string BASE_PATH = "C:\\Users\\Jennifer\\source\\codes\\algorithm\\Task3\\data\\";
const long MAX_HALT_COUNT = 100000000;  // 中止时最大递归次数

struct Vertex {
    int color; // 该点所选的颜色
    int colorState[COLOR_NUM + 1];  // 所有颜色的可选状态，1为可选，非1为不可选
    int colorNum;  // 当前结点可选颜色的数量，即state中1的数量
    int degree;    // 结点的度
    Vertex() : color(0), colorNum(COLOR_NUM), degree(0) {
        for (int i = 1; i <= COLOR_NUM; ++i) colorState[i] = 1; 
    }
};

Vertex vList[VERTEX_NUM + 1];   // 结点列表
int adjList[VERTEX_NUM + 1][VERTEX_NUM + 1];  // 邻接表，二维里的位置0用作相邻结点计数
long long haltCount = 0;   // 递归计数
chrono::steady_clock::time_point startTime, endTime; // 程序计时
chrono::duration<double> elapsed;

// 检查填色是否正确
void checkFilling() {
    bool isCorrect = true;

    for (int i = 1; i <= VERTEX_NUM; i++) {
        for (int j = 1; j <= adjList[i][0]; j++) {
            if (vList[i].color == vList[j].color) {
                isCorrect = false;
                break;
            }
        }
    }

    if (isCorrect) {
        printf("Correct!");
    } else {
        //printf("Error!");
    }
}

// 递归次数太多判断，用于时间太长中止程序
void haltCheck() {
    haltCount++;
    if (haltCount > MAX_HALT_COUNT) { // 设置早停
        endTime = chrono::steady_clock::now();
        elapsed = endTime - startTime;
        printf("递归太多，大于%lld，提前停止；总运行时间为：", MAX_HALT_COUNT);
        cout << elapsed.count() << "s" << endl;
        exit(1);
    }
}

// 查找所有结点中度最高的
int findHighestDegreeNode(Vertex* vList) { 
    int maxDegree = -1;
    int highestNode = 1;
    for (int i = 1; i <= VERTEX_NUM; i++) {
        if (vList[i].degree > maxDegree) {
            maxDegree = vList[i].degree;
            highestNode = i;
        }
    }
    return highestNode;
}

// 查找当前已染色结点的未着色相邻结点中可选颜色最少且颜色度最高的
int findNextUnfilledNode(Vertex* vList) { 
    int minColorNum = COLOR_NUM+1;
    int nextNode = -1;

    for (int i = 1; i <= VERTEX_NUM; i++) {
        if (vList[i].color == 0) {
            if (vList[i].colorNum < minColorNum) {
                minColorNum = vList[i].colorNum;
                nextNode = i;
                continue;
            }
            if (vList[i].colorNum == minColorNum && vList[i].degree > vList[nextNode].degree) {
                nextNode = i;    
            }
        }
    }
    return nextNode;
}

// 检查并更新相邻结点中的颜色和颜色度，普通方法
bool checkAdjColorNormal(Vertex* vList, int cur, int color) {
    for (int k = 1; k <= adjList[cur][0]; k++) {
        int adj = adjList[cur][k];
        if (vList[adj].color == color) {  // 相邻结点已着色，且颜色冲突
            return false;
        }
        if (vList[adj].color == 0 && vList[adj].colorState[color] == 1) {
            vList[adj].colorState[color] = -cur; // 标记此颜色已被当前结点使用
            vList[adj].colorNum--;
        }
    }
    return true;
}

// 检查并更新相邻结点中的颜色和颜色度，向前探测方法
bool checkAdjColorForward(Vertex* vList, int cur, int color) {
    for (int k = 1; k <= adjList[cur][0]; k++) {
        int adj = adjList[cur][k];
        if (vList[adj].color == color) {  // 相邻结点已着色，且颜色冲突
            return false;
        }
        if (vList[adj].color == 0 && vList[adj].colorState[color] == 1) {
            vList[adj].colorState[color] = -cur; // 标记此颜色已被当前结点使用
            vList[adj].colorNum--;

            // 向前探测一步，如果相邻结点没有可用颜色，返回 false
            if (vList[adj].colorNum == 0) {  
                return false;
            }
            // 向前探测两步，如果adj的相邻结点唯一可用颜色和adj的唯一可用颜色相同，返回false        
            else if (vList[adj].colorNum == 1) {  
                for (int j = 1; j <= adjList[adj][0]; j++) {
                    int adj2 = adjList[adj][j];
                    if (vList[adj2].color == 0 && vList[adj2].colorNum == 1) {
                        int tc = 0;
                        for (int c = 1; c <= COLOR_NUM; c++) {
                            if (vList[adj2].colorState[c] == 1) {
                                tc = c;
                                break;
                            }
                        }
                        if (tc == vList[adj].color) {
                            return false;
                        }
                    }
                }            
            } /*
            // 向前探测两步，如果adj的相邻结点没有可用颜色，返回false        
            else {
                for (int j = 1; j <= adjList[adj][0]; j++) {
                    int adj2 = adjList[adj][j];
                    if (vList[adj2].color == 0 && vList[adj2].colorNum == 0) {
                        return false;
                    }
                }            
            } */
        }
    }
    return true;
}

// 恢复相邻结点之前因尝试着色而更改的状态
void restoreAdjColor(Vertex* vList, int cur, int color) {   
    for (int k = 1; k <= adjList[cur][0]; k++) {
        int adj = adjList[cur][k]; // 获取邻接顶点的索引
        // 检查邻接顶点j的状态是否因为顶点current尝试着色color而被更改
        if (vList[adj].colorState[color] == -cur) { // 若该状态被当前节点的颜色选择所更改
            vList[adj].colorState[color] = 1; // 恢复状态为可选
            vList[adj].colorNum++; // 增加可选颜色计数
        }
    }
}

// DFS_opt1 (只用了最小剩余值和度数作为启发式值优化的回溯函数)
// count 代表当前已经着色的顶点数量（包括正在着色的结点）， current 代表当前要着色的顶点索引
int DFSWithoutPruning(Vertex* vList, int current, int count) {    
    int sum = 0;

    if (count == VERTEX_NUM) { // 终止条件判断
        sum = vList[current].colorNum;  // 将当前顶点的可选颜色数量加到总解数
        // checkFilling();
        return sum;
    }

    for (int c = 1; c <= COLOR_NUM; c++) { // 遍历每种颜色
        int nextSum = 0;
        if (vList[current].colorState[c] == 1) { // 检查颜色c是否可用
            vList[current].color = c; // 给当前顶点着色为 c
            vList[current].colorState[c] = 0;
            vList[current].colorNum--;

            if (checkAdjColorNormal(vList, current, c)) { // 检查这种着色是否与已着色的邻接顶点冲突
                int next = findNextUnfilledNode(vList);
                if (next > 0) {
                    nextSum = DFSWithoutPruning(vList, next, count + 1); // 若不冲突，则递归到下一个顶点
                    sum += nextSum;
                }
            }

            restoreAdjColor(vList, current, c);  // 重置状态
            vList[current].color = 0; // 回溯：清除当前顶点的颜色
            vList[current].colorState[c] = 1;
            vList[current].colorNum++;
        }
    }
    
    haltCheck();
    return sum;
}

// DFS_opt2 (四重优化的DFS回溯函数)
// count 代表当前已经着色的顶点数量（包括正在着色的结点）， current 代表当前要着色的顶点索引
int DFSWithPruning(Vertex* vList, int current, int count) {    
    int sum = 0;

    if (count == VERTEX_NUM) { // 终止条件判断
        sum = vList[current].colorNum;  // 将当前顶点的可选颜色数量加到总解数
        // checkFilling();
        return sum;
    }

    for (int c = 1; c <= COLOR_NUM; c++) { // 遍历每种颜色
        int nextSum = 0;
        if (vList[current].colorState[c] == 1) { // 检查颜色c是否可用

            vList[current].color = c; // 给当前顶点着色为 c
            vList[current].colorState[c] = 0;
            vList[current].colorNum--;

            if (checkAdjColorForward(vList, current, c)) { // 检查这种着色是否与已着色的邻接顶点冲突
                int next = findNextUnfilledNode(vList);
                if (next > 0) {
                    nextSum = DFSWithPruning(vList, next, count + 1); // 若不冲突，则递归到下一个顶点
                    sum += nextSum;
                }
            }

            restoreAdjColor(vList, current, c);  // 重置状态
            vList[current].color = 0; // 回溯：清除当前顶点的颜色
            vList[current].colorState[c] = 1;
            vList[current].colorNum++;
        }
    }
    
    haltCheck();
    return sum;
}

// DFS_opt3 (四重优化的DFS回溯函数)，等效替换颜色
// count 代表当前已经着色的顶点数量（包括正在着色的结点）， current 代表当前要着色的顶点索引
int DFS(Vertex* vList, int current, int count, int used) {    
    int sum = 0;

    if (count == VERTEX_NUM || sum > MAX_HALT_COUNT) { // 终止条件判断
        sum = vList[current].colorNum;  // 最后一个顶点的可选颜色数就是方法数
        // checkFilling();
        return sum;
    }

    for (int c = 1; c <= COLOR_NUM; c++) { // 遍历每种颜色
        int nextSum = 0;
        if (vList[current].colorState[c] == 1) { // 检查颜色i是否可用
            vList[current].color = c; // 给当前顶点着色为 c
            vList[current].colorState[c] = 0;
            vList[current].colorNum--;

            if (checkAdjColorForward(vList, current, c)) { // 检查这种着色是否与已着色的邻接顶点冲突
                int next = findNextUnfilledNode(vList);
                if (next > 0) {
                    if (c > used) {   // 如果color未使用，则可等效替换
                        nextSum = DFS(vList, next, count + 1, used+1); // 若不冲突，则递归到下一个顶点        
                        sum += nextSum * (COLOR_NUM - used);
                        restoreAdjColor(vList, current, c);  // 重置状态
                        vList[current].color = 0; // 回溯：清除当前顶点的颜色
                        vList[current].colorState[c] = 1;
                        vList[current].colorNum++;
                        break;
                    } else {
                        nextSum = DFS(vList, next, count + 1, used); // 若不冲突，则递归到下一个顶点
                        sum += nextSum;
                    }
                }
            }

            restoreAdjColor(vList, current, c);  // 重置状态
            vList[current].color = 0; // 回溯：清除当前顶点的颜色
            vList[current].colorState[c] = 1;
            vList[current].colorNum++;
        }
    }
    
    haltCheck();
    return sum;
}

int main() {  
    ifstream file(BASE_PATH + "a5714_450_5.col"); // 打开文件
    if (!file) {
        cout << "未能找到文件" << endl;
        return 0;
    }

    string line;
    int u, v;
    while (file >> line >> u >> v) {    // 读取文件到邻接表adjList
        adjList[u][0]++;
        adjList[u][adjList[u][0]] = v;
        adjList[v][0]++;
        adjList[v][adjList[v][0]] = u;
        vList[u].degree++;
        vList[v].degree++;
    }

    file.close();

    int highestDegreeNode = findHighestDegreeNode(vList);
    
    int sum = 0;
    startTime = chrono::steady_clock::now();    
    sum = DFSWithoutPruning(vList, 1, 1); 
    endTime = chrono::steady_clock::now();
    elapsed = endTime - startTime;
    cout << fixed << setprecision(SECOND_PREC);
    cout << "不剪枝运行时间为: " << elapsed.count() << "s" << endl;
    printf("解的个数:%lld\n", sum);

    startTime = chrono::steady_clock::now();    
    sum = DFSWithPruning(vList, 1, 1); 
    endTime = chrono::steady_clock::now();
    elapsed = endTime - startTime;
    cout << fixed << setprecision(SECOND_PREC);
    cout << "剪枝时运行时间为: " << elapsed.count() << "s" << endl;
    printf("解的个数:%lld\n", sum);
    
    sum = 0;
    startTime = chrono::steady_clock::now();    
    sum = DFS(vList, 1, 1, 1); 
    endTime = chrono::steady_clock::now();
    elapsed = endTime - startTime;
    cout << fixed << setprecision(SECOND_PREC);
    cout << "颜色轮换时运行时间为: " << elapsed.count() << "s" << endl;
    printf("解的个数:%lld\n", sum);

    return 0;
}

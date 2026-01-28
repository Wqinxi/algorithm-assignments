#include <bits/stdc++.h>
#include <unordered_set>
using namespace std;

// 用元组定义邻接表
typedef std::map<int, vector<int>> AdjacencyList;

// 并查集树结构
struct DisjointSetNode {
    int parent; // 父节点
    int depth;  // 深度
    int head;   // 本节点
    int subtreeSize;  // 其子节点数
};
// 边结构

class Edge {
public:
    int u;  // 关联的节点1
    int v;  // 关联的节点2

    // 重载比较运算符, 用于判断两个边是否相等
    bool operator==(const Edge &e) const {
        return u == e.u && v == e.v;
    }
};

// 自定义哈希函数
struct EdgeHash {
    size_t operator()(const Edge& e) const {
        return hash<int>()(e.u) ^ hash<int>()(e.v);
    }
};

// 用于排序边，使得边按照从小到大的顺序排列
bool compareEdge(const Edge &e1, const Edge &e2) {
    if (e1.u < e2.u) {
        return true;
    }
    if (e1.u == e2.u && e1.v < e2.v)  {
        return true;        
    }
    return false;
}

// 图结构
class Graph {
    int vertexCount; // 顶点数
    DisjointSetNode *nodes; // 并查集树
    
    Edge *edges;   // 边集
    int edgeCount;    // 边数

    // 邻接表
    AdjacencyList adjacencyList;   

    // 桥的标志位，用于记录桥    
    unordered_set<Edge, EdgeHash> bridges; 
    // 生成树的边 
    vector<Edge> treeEdges;  
    // 用于记录环的边
    vector<Edge> cycleEdges;   

    // 在集合set中删除边e
    void eraseEdge(unordered_set<Edge, EdgeHash> &set, Edge &e) {
        set.erase(e); 
    }
    
    // 在向量vec中删除边e
    void eraseElement(vector<int> &vec, int &e) {  // 在某边集合中删除某边
        vec.erase(remove(vec.begin(), vec.end(), e), vec.end());
    }

    // 显示树的信息，用于调试    
    void showTree() {   
        cout << "showTree" << endl;
        for (int i = 0; i < vertexCount; i++) {
            cout << i << " " << nodes[i].parent << " " << nodes[i].head
                 << " " << nodes[i].depth << " " << nodes[i].subtreeSize << endl;
        }
        cout << endl;
    }

public:

    // 从文件中读取边
    void get_Edges_from_File() {

        // 打开文件输入流接口
        fstream inFile; 
        inFile.open("mediumG.txt", ios::in);

        char buffer[100];   // 缓冲区
        string line;
        string subStr1, subStr2;
        
        inFile.getline(buffer, 100, '\n');
        line = buffer;  // 读取点数
        
        vertexCount = std::stoi(line);
        cout << vertexCount << endl;
        
        inFile.getline(buffer, 100, '\n');
        line = buffer;  // 读取边数
        
        edgeCount = std::stoi(line);
        cout << edgeCount << endl;

        edges = new Edge[edgeCount]; // 初始化边的空间

        // 开始读取边
        for (int i = 0; i < edgeCount; i++) {
            inFile.getline(buffer, 100, '\n');
            line = buffer;
            if (line[0] == ' ') line.erase(0, 1);
            subStr1 = line;
            subStr2 = subStr1.substr(subStr1.find(' ') + 1);
            subStr1 = subStr1.erase(subStr1.find(' '), subStr1.length());
            edges[i].u = std::stoi(subStr1);
            edges[i].v = std::stoi(subStr2);
            adjacencyList[edges[i].u].push_back(edges[i].v);
            adjacencyList[edges[i].v].push_back(edges[i].u);
        }
        cout << "All data was already loaded!" << endl;
    }

    void displayBridges() {
        cout << "\nBridges:" << endl;
        int t = 0;
        for (const auto& e : bridges) {
            cout << e.u << " " << e.v << endl;
            t++;
        }
        cout << "Num of bridges is "<< t << endl;
    }

    // 初始化图结构
    Graph() {
        get_Edges_from_File();
        nodes = new DisjointSetNode[vertexCount];
        // 初始化并查集树
        for (int i = 0; i < vertexCount; i++) {
            nodes[i].parent = -1; 
            nodes[i].depth = 0; 
            nodes[i].head = i; 
            nodes[i].subtreeSize = 1;  
        }
    }

    void Enclose_Trial(Edge &e) {
        int v_low_depth = e.u;
        int v_high_depth = e.v;
        if (nodes[v_low_depth].depth < nodes[v_high_depth].depth) 
            swap(v_low_depth, v_high_depth);    // 确保有序

        int last = v_low_depth; // 用于合并

        // 用于记载遍历了那些点，便于后续进行路径缩短
        vector<int> visitedNodes; 

        int i, j;   // 索引

        // 一直向上找，直到找到一个共同的父节点
        for (i = v_low_depth, j = v_high_depth; nodes[i].depth != nodes[j].depth; i = nodes[i].parent) {
            
            Edge e_cur; //当前边
            e_cur.u = i;
            e_cur.v = nodes[i].parent;  // 连接两个点
            
            if (e_cur.u > e_cur.v)
                swap(e_cur.u, e_cur.v);   // 确保有序
            
            eraseEdge(bridges, e_cur);  // 删除边
            
            cycleEdges.push_back(e_cur);    // 添加到环中
            visitedNodes.push_back(i);  // 记录访问过的点

            if (nodes[i].depth < nodes[j].depth) {
                swap(i, j); // 确保有序
            }
        }

        // 如果两个点的深度相同，就一直向上找，直到找到一个共同的父节点
        for (int j = v_high_depth; i != j; i = nodes[i].parent, j = nodes[j].parent) {

            // 连接两个点
            Edge e_cur; 
            e_cur.u = i;    
            e_cur.v = nodes[i].parent;  
            // 确保有序
            if (e_cur.u > e_cur.v) swap(e_cur.u, e_cur.v);
            // 从桥集移到环集
            eraseEdge(bridges, e_cur);
            cycleEdges.push_back(e_cur);
            
            // 标记边对应的点
            e_cur.u = j;
            e_cur.v = nodes[j].parent;
            // 确保有序
            if (e_cur.u > e_cur.v) swap(e_cur.u, e_cur.v);
            // 从桥点集移到环集
            eraseEdge(bridges, e_cur);
            cycleEdges.push_back(e_cur);

            // 记录访问过的点
            visitedNodes.push_back(i);
            visitedNodes.push_back(j);
        }

        // 路径压缩，将一条路径上的点的头节点都指向最后一个点
        for (int index = 0; index < visitedNodes.size(); index++) {
            int j = visitedNodes[index];
            if (nodes[j].parent != i) {
                nodes[j].parent = i;
                nodes[j].depth = nodes[i].depth + 1;
            }
        }
    }

    // 合并边所连接的两个点
    void unionEdges(Edge &e) {   
        if (e.u == e.v) return;
        if (nodes[e.u].head == nodes[e.v].head) {
            Enclose_Trial(e);   // 画圈测试
        } else {
            int l = e.u;
            int h = e.v;
            if (nodes[nodes[l].head].subtreeSize > nodes[nodes[h].head].subtreeSize) swap(l, h);
            mergeTrees(l, h);
            bridges.insert(e);
        }
    }

    // 按照节点的深度合并两个树，使得树的深度尽量小
    void mergeTrees(int l, int h) {
        int last = h;
        int level = nodes[h].depth + 1;
        int head = nodes[l].head;
        nodes[nodes[h].head].subtreeSize += nodes[nodes[l].head].subtreeSize;
        int lastParent;
        for (int i = l; i != -1; i = lastParent) {
            lastParent = nodes[i].parent;
            nodes[i].parent = last;
            last = i;
            if (lastParent == -1) {
                break;
            }
        }
        // 更新树的深度
        updateTreeDepth(l, level, nodes[h].head);
    }

    // 更新树的深度
    void updateTreeDepth(int index, int depth, int head) {
        nodes[index].head = head;
        nodes[index].depth = depth;
    }

    // 通过并查集和最近公共祖先算法找到桥
    double getBridgesByUFS_LCA() {

        // 先对边进行排序
        cout << "Sort..." << endl;
        sort(edges, edges + edgeCount, compareEdge);
        cout << "Sort complete" << endl;


        // 用DFS遍历图，生成树
        clock_t begin = clock();
        buildTree_by_DFS();
        cout << "In delete" << endl;
        clock_t end = clock();


        int j = 0;
        // 遍历所有边，对于所有不是生成树的边，进行去除测试
        for (int i = 0; i < edgeCount; i++) {
            // 如果是生成树的边，就跳过，同时纳入到edges的桥中
            if (j < treeEdges.size() && edges[i] == treeEdges[j]) {
                j++;
            }   // 先把生成树的边加入到桥中，加速查找速率，后面就都是桥了
            else if (edges[i].u != edges[i].v) {    // 确保不是自环
                Enclose_Trial(edges[i]); // 排除自环的情况下，对边进行画圈测试
            }
        }

        double duration = end - begin;
        return duration;
    }

    // 用DFS遍历图，生成树
    void buildTree_by_DFS() {
        // 访问数组
        bool *visited = new bool[vertexCount]();

        int head = -1;
        for (int i = 0; i < vertexCount; i++) {
            if (!visited[i]) {
                DFS(visited, i, head, i, 0);
            }
        }
        
        cout << "DFS complete" << endl;

        // 维护有序
        sort(treeEdges.begin(), treeEdges.end(), compareEdge);

        delete[] visited;
    }

    // 深搜； 参数：访问数组，当前节点，该节点的父节点，头节点，深度
    void DFS(bool *visited, int &index, int &parent, int &head, int depth) {
        // 对每个未访问的节点
        if (!visited[index]) {
            visited[index] = true;  // 标记为已访问
            nodes[index].parent = parent;  
            nodes[index].head = head; 
            nodes[index].depth = depth; 

            // 对该节点的所有未探索过的邻接点进行深搜
            for (int i = 0; i < adjacencyList[index].size(); i++) {
                if (!visited[adjacencyList[index][i]]) {

                    Edge e; //添加生成树的边
                    e.u = index, e.v = adjacencyList[index][i];   // 连接两个点
                    if (e.u > e.v) swap(e.u, e.v);  // 确保有序
                    bridges.insert(e);  // 插入边，按照哈希函数的方式插入，便于加速查找速率
                    treeEdges.push_back(e); // 添加到生成树的边集合中
                    // 继续深搜
                    DFS(visited, adjacencyList[index][i], index, head, depth + 1);
                }
            }
        }
    }
    friend class Edge;
};

int main() {
    Graph g;
    double duration = g.getBridgesByUFS_LCA();
    cout << duration * 1000 / CLOCKS_PER_SEC  << "ms" << endl;
    g.displayBridges();
}

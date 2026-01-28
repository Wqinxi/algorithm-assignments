#include <bits/stdc++.h>
#include <chrono>
using namespace std;
using namespace std::chrono;

const string BASE_PATH = "C:\\Users\\Jennifer\\source\\codes\\algorithm\\Task5\\";

struct Edge {
    public:
        int u;  // 关联的结点1
        int v;  // 关联的结点2
        
        Edge(): u(0), v(0){}
        Edge(int v1, int v2):u(v1),v(v2) {}

        // 重载比较运算符, 用于判断两个边是否相等
        bool operator==(const Edge &e) const {
            return u == e.u && v == e.v;
        }
};

// 并查集结点
struct DisjointSetNode {
    int parent; // 父结点
    int depth;  // 深度
};

// 并查集
struct UnionFindSets{
    int vNum;
    vector<DisjointSetNode> djsNodes;

    void init() {
        for (int i=0; i < vNum; i++) {
            djsNodes[i].parent = i;
            djsNodes[i].depth = 1;
        }
    }

    void init(int n) {
        vNum = n;
        djsNodes.resize(vNum);
        init();
    }

    int countSets() {
        int count = 0;
        for (int i=0; i < vNum; i++) {
            if (djsNodes[i].parent == i) {
                count++;
            }
        }
        return count;
    }

    void unionSets(int u, int v) {
        int ru = find(u);
        int rv = find(v);
        if (ru != rv) {
            if (djsNodes[ru].depth > djsNodes[rv].depth) {
                djsNodes[rv].parent = ru;
            } else if (djsNodes[ru].depth < djsNodes[rv].depth) {
                djsNodes[ru].parent = rv;
            } else {
                djsNodes[rv].parent = ru;
                djsNodes[ru].depth++;
            }
        }
    }

    int find(int x) {
        if (x != djsNodes[x].parent) {
            djsNodes[x].parent = find(djsNodes[x].parent);
        }
        return djsNodes[x].parent;
    }

    bool isSame(int u, int v) {
        return find(u) == find(v);
    }
};

class Graph {
    int vNum;
    vector<vector<int>> adjList;					// 邻接表
    int eNum;   // 边数
    vector<Edge> edges;                              // 边集
    UnionFindSets ufs;                          // 并查集

    // 深度优先标记访问结点
    void DFSMark(int v, bool visited[]) {
        visited[v] = true; // 标记节点为已访问

        // 遍历当前节点的邻接点
        for (const auto& ele: adjList[v]) {
            if (!visited[ele]) {
                DFSMark(ele, visited); 
            }
        }
    }

    // DFS计算连通数
    int coutComponentsDFS() {
        bool* visited = new bool[vNum];
        memset(visited, false, vNum * sizeof(bool));
        int components = 0;
        for (int i = 0; i < vNum; i++) {
            if (!visited[i]) {
                DFSMark(i, visited);
                components++;
            }
        }
        delete[] visited;
        return components;
    }

    void DFSTree(int v, bool visited[], vector<Edge> &edges) {
        visited[v] = true; // 标记节点为已访问

        for (const auto& ele: adjList[v]) {
            if (!visited[ele]) {
                if (v > ele) {   // 确保有序
                    edges.push_back({ele, v});
                } else {
                    edges.push_back({v, ele});
                }
                DFSTree(ele, visited,edges); 
            }
        }
    }

    // 获得生成树的边集合
    vector<Edge> getEdgesFromTree() {
        vector<Edge> edges;
        bool* visited = new bool[vNum];
        memset(visited, false, vNum * sizeof(bool)); 
        for (int i = 0; i < vNum; i++) {
            if (!visited[i]) {
                DFSTree(i, visited, edges);
            }
        }
        delete[] visited;
        return edges;
    }

    // 并查集计算连通数
    int coutComponentsUFS(int u, int v) {
        ufs.init();

        for (auto e:edges) {
            if (!(e.u==u && e.v==v)) {
                ufs.unionSets(e.u, e.v);
            }
        }        
        int components = ufs.countSets();

        return components;
    }

    vector<pair<int, int>> getBridgesFromEdgesByDFS(vector<Edge> es);
    vector<pair<int, int>> getBridgesFromEdgesByUFS(vector<Edge> es);

public:
    Graph(int v, int e) : vNum(v), eNum(e) {

    }   

    void initFromFile(const string &path_name, int v, int e);
    
    // 基准算法求桥
    void getBridges();
    
    // 生成树求桥
    void getBridgesByTree();
    
    // 生成树+并查集求桥
    void getBridgesByTreeUFS();
};

// 从文件中读取图数据
void Graph::initFromFile(const string &path_name, int v, int e) {
    vNum = v;
    eNum = e;

    ifstream infile(path_name);
    if (!infile) {
        cerr << "Unable to open file: " << path_name << endl;
        exit(1); // 或者处理错误
    }
    string line;

    edges.resize(eNum);
    adjList.resize(vNum);
    ufs.init(vNum);

    for (int i = 0; i < eNum; i++) {
        if (getline(infile, line)) {
            stringstream ss(line);
            int u, v;
            ss >> u >> v;
            if (u > v) {   // 确保有序
                swap(u, v);
            }
            edges[i].u = u;
            edges[i].v = v;
            adjList[u].push_back(v);
            adjList[v].push_back(u);
        }
    }

    infile.close();
    cout << "Bridges in the graph:\n";
}

vector<pair<int, int>> Graph::getBridgesFromEdgesByDFS(vector<Edge> es) {
    // 存储桥的起点和终点
    vector<pair<int, int>> bridges;

    // 计算原始的连通分量数量
    int components = coutComponentsDFS();

    // 遍历每条边
    for (int i = 0; i < es.size(); ++i) {
        // 保存当前边的起点和终点
        int u = es[i].u;
        int v = es[i].v;

        // 从邻接表中删除当前边
        adjList[u].erase(std::remove(adjList[u].begin(), adjList[u].end(), v), adjList[u].end());
        adjList[v].erase(std::remove(adjList[v].begin(), adjList[v].end(), u), adjList[v].end());

        // 重新计算连通分量数量
        int new_components = coutComponentsDFS();

        // 如果连通分量数量增加，说明该边是桥
        if (new_components > components) {
            bridges.push_back({u, v});
        }

        // 将边加回邻接表中
        adjList[u].push_back(v);
        adjList[v].push_back(u);
    }

    // 对桥进行排序
    sort(bridges.begin(), bridges.end());
    return bridges;
}

vector<pair<int, int>> Graph::getBridgesFromEdgesByUFS(vector<Edge> es) {
    // 存储桥的起点和终点
    vector<pair<int, int>> bridges;

    // 计算原始的连通分量数量
    int components = coutComponentsUFS(0, 0);  

    // 遍历每条边
    for (int i = 0; i < es.size(); ++i) {
        // 保存当前边的起点和终点
        int u = es[i].u;
        int v = es[i].v;

        // 重新计算连通分量数量
        int new_components = coutComponentsUFS(u, v);

        // 如果连通分量数量增加，说明该边是桥
        if (new_components > components) {
            bridges.push_back({u, v});
        }
    }

    // 对桥进行排序
    sort(bridges.begin(), bridges.end());
    return bridges;
}



// 基准算法
void Graph::getBridges() {

    vector<pair<int, int>> bridges = getBridgesFromEdgesByDFS(edges);

    cout << "\nBasic:\n" << endl;

    // 输出桥的信息
    for (const auto& bridge : bridges) {
        cout << bridge.first << " - " << bridge.second << " is a bridge" << endl;
    }
    cout << "Number of bridges: " << bridges.size() << endl;
}



// 基准算法+DFS生成树
void Graph::getBridgesByTree() {
    vector<Edge> tes = getEdgesFromTree();
    vector<pair<int, int>> bridges = getBridgesFromEdgesByDFS(tes);
    
    cout << "\nTree:\n" << endl;

    // 输出桥的信息
    for (const auto& bridge : bridges) {
        cout << bridge.first << " - " << bridge.second << " is a bridge" << endl;
    }
    cout << "Number of bridges: " << bridges.size() << endl;
}



// 基准算法+DFS生成树+UFS
void Graph::getBridgesByTreeUFS() {
    vector<Edge> tes = getEdgesFromTree();
    vector<pair<int, int>> bridges = getBridgesFromEdgesByUFS(tes);
    
    cout << "\nTree:\n" << endl;

    // 输出桥的信息
    for (const auto& bridge : bridges) {
        cout << bridge.first << " - " << bridge.second << " is a bridge" << endl;
    }
    cout << "Number of bridges: " << bridges.size() << endl;
}



// 测试数据
void mainTestMedium() {
    Graph g(0,0);
    //g.initFromFile(BASE_PATH+"miniG.txt", 16, 15);
    g.initFromFile(BASE_PATH+"mediumG_.txt", 50, 147);

    // 记录时间
    int T = 1;
    float a = T;
    auto start = high_resolution_clock::now();
    while (T--) {
        //g.getBridges();
        //g.getBridgesByTree();
        g.getBridgesByTreeUFS();
    }
    auto end = high_resolution_clock::now();
    auto duration = duration_cast<milliseconds>(end - start).count();
    cout << "Time: " << duration / a << " ms" << endl;
}


main() {
    mainTestMedium();
}
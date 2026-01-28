#include <bits/stdc++.h>
#include <iostream>
#include <chrono>

using namespace std;
const long long INFINITE = numeric_limits<long long>::max() / 2; 


// 流网络
class FlowNetwork {
public:
    int totalNodes;         
    int source;         
    int sink;               
    int teamNodeStart;      // 队伍节点起始编号
    int remainingMatches;     // 剩余比赛数量
    vector<vector<long long>> edgeCapacity;    // 边的容量
    vector<vector<long long>> edgeFlow;     // 边的流量
    vector<vector<int>> adjacentList;      

    FlowNetwork(int nodeCount)
        : totalNodes(nodeCount), adjacentList(nodeCount), remainingMatches(0),
          edgeCapacity(nodeCount, vector<long long>(nodeCount, 0)),
          edgeFlow(nodeCount, vector<long long>(nodeCount, 0)) {}

    // 添加边
    void addEdge(int fromNode, int toNode, long long cap) {
        // 正向边
        adjacentList[fromNode].push_back(toNode);
        edgeCapacity[fromNode][toNode] = cap;
        edgeFlow[fromNode][toNode] = 0;
        // 反向边
        adjacentList[toNode].push_back(fromNode);
        edgeCapacity[toNode][fromNode] = 0;
        edgeFlow[toNode][fromNode] = 0;
    }

    // 从输入流创建流网络
    static FlowNetwork create(istream& input) {
        int nodeNum, edgeNum, start, end;
        long long capacity;
        input >> nodeNum;
        FlowNetwork network(nodeNum);
        input >> edgeNum;
        input >> network.source >> network.sink;
        network.source--;
        network.sink--;
        while (edgeNum--) {
            input >> start >> end >> capacity;
            network.addEdge(start - 1, end - 1, capacity);
        }
        return network;
    }
};


class Solver {
public:
    string methodName;
    Solver(string name) : methodName(name) {}
    virtual long long calculateMaxFlow(FlowNetwork& network) = 0;
};


// 棒球比赛
class BaseballCompetition {
public:
    int teamCount;               
    vector<string> teamNames;      
    vector<int> wins;            
    vector<int> losses;         
    vector<int> remainingMatches;     // 剩余比赛次数
    vector<vector<int>> matchMatrix;     // 比赛矩阵

    BaseballCompetition() : teamCount(0) {}

    // 重载输入运算符
    friend istream& operator>>(istream& input, BaseballCompetition& competition) {
        int num;
        input >> num;
        competition.teamCount = num;
        competition.teamNames.resize(num);
        competition.wins.resize(num);
        competition.losses.resize(num);
        competition.remainingMatches.resize(num);
        competition.matchMatrix.resize(num, vector<int>(num));
        for (int i = 0; i < num; i++) {
            input >> competition.teamNames[i] >> competition.wins[i] >> competition.losses[i] >> competition.remainingMatches[i];
            for (int j = 0; j < num; j++) {
                input >> competition.matchMatrix[i][j];
            }
        }
        return input;
    }

    // 构建流网络
    FlowNetwork constructFlowNetwork(int targetTeam) {
        // 计算总节点数
        int nodeCount = teamCount + (teamCount - 1) * (teamCount - 2) / 2 + 2;
        FlowNetwork network(nodeCount);

        int source = network.source = 0;
        int sink = network.sink = nodeCount - 1;
        int teamStart = network.teamNodeStart = 1;
        int matchNode = teamCount + 1;

        long long capacity;
        // 构建比赛网络
        for (int i = 0; i < teamCount; i++) {
            if (i == targetTeam) continue;
            for (int j = i + 1; j < teamCount; j++) {
                if (j == targetTeam) continue;
                capacity = matchMatrix[i][j];
                if (capacity != 0) {
                    network.addEdge(source, matchNode, capacity);
                    network.addEdge(matchNode, teamStart + i, INFINITE);
                    network.addEdge(matchNode, teamStart + j, INFINITE);
                    network.remainingMatches += capacity;
                }
                matchNode++;
            }
        }

        // 构建限制网络
        for (int i = 0; i < teamCount; i++) {
            if (i == targetTeam) continue;
            network.addEdge(teamStart + i, sink, wins[targetTeam] + remainingMatches[targetTeam] - wins[i]);
        }
        return network;
    }

    // 棒球比赛淘汰计算
    void eliminationCalculation(Solver* solver, bool printResult) {
        int maxWins = 0;
        for (int i = 0; i < teamCount; i++) {
            if (wins[i] > maxWins) {
                maxWins = wins[i];
            }
        }

        for (int i = 0; i < teamCount; i++) {
            if (wins[i] + remainingMatches[i] < maxWins && printResult) {
                cout << teamNames[i] << " must be lose\n";
                continue;
            }

            FlowNetwork network = constructFlowNetwork(i);
            long long maxFlow = solver->calculateMaxFlow(network);

            if (!printResult) continue;

            cout << "Maxflow:" << maxFlow << ";  ";
            if (maxFlow != network.remainingMatches) {
                cout << teamNames[i] << " will lose even if it win a maximum of "
                     << wins[i] + remainingMatches[i] << " wins\n";
            } else {
                cout << teamNames[i] << " will win by a maximum of " << wins[i] + remainingMatches[i]
                     << " wins\n";
            }
        }
    }
};

// 节点结构体
struct NodeInfo {
    int nodeId;
    long long residualCapacity;
    friend bool operator<(NodeInfo n1, NodeInfo n2) {
        return n1.residualCapacity < n2.residualCapacity;
    }
};


static FlowNetwork emptyNetwork(0);

// Ford-Fulkerson算法
class FordFulkersonSolver : public Solver {
protected:
    vector<vector<long long>>& edgeCapacity;
    vector<vector<long long>>& edgeFlow;
    vector<vector<int>>& adjacentList;
    int source, sink;
    vector<bool> visitedNodes;

    // 使用深度优先搜索寻找增广路径
    long long findAugmentingPath(int currentNode, long long minResidual) {
        if (currentNode == sink) {
            return minResidual;
        }

        visitedNodes[currentNode] = true;
        long long cap, flow;
        int nextNode;
        for (auto& nextNode : adjacentList[currentNode]) {
            cap = edgeCapacity[currentNode][nextNode];
            flow = edgeFlow[currentNode][nextNode];
            if (!visitedNodes[nextNode] && cap > flow) {
                long long residual = findAugmentingPath(nextNode, min(minResidual, cap - flow));
                if (residual > 0) {
                    edgeFlow[currentNode][nextNode] += residual;
                    edgeFlow[nextNode][currentNode] -= residual;
                    return residual;
                }
            }
        }
        return 0;
    }

public:
    FordFulkersonSolver()
        : edgeCapacity(emptyNetwork.edgeCapacity), edgeFlow(emptyNetwork.edgeFlow),
          adjacentList(emptyNetwork.adjacentList), Solver("FordFulkerson") {}

    // 计算最大流
    long long calculateMaxFlow(FlowNetwork& network) override {
        source = network.source;
        sink = network.sink;
        edgeCapacity = network.edgeCapacity;
        edgeFlow = network.edgeFlow;
        adjacentList = network.adjacentList;
        visitedNodes.resize(network.totalNodes, false);
        long long maxFlow = 0;
        
        for (long long residual = findAugmentingPath(source, INFINITE); 
            residual > 0; 
            residual = findAugmentingPath(source, INFINITE)) {
            fill(visitedNodes.begin(), visitedNodes.end(), false);
            maxFlow += residual;
        }
        
        return maxFlow;
    }
};


// Edmonds-Karp算法
class EdmondsKarpSolver : public Solver {
    vector<vector<long long>>& edgeCapacity;
    vector<vector<long long>>& edgeFlow;
    vector<vector<int>>& adjacentList;
    int source, sink;
    vector<bool> visitedNodes;
    vector<int> parentNodes;

    // 使用广度优先搜索寻找增广路径
    bool findAugmentingPathBFS() {
        fill(visitedNodes.begin(), visitedNodes.end(), false);
        queue<int> nodeQueue;
        nodeQueue.push(source);
        parentNodes[source] = -1;
        long long cap, flow;
        while (!nodeQueue.empty()) {
            int currentNode = nodeQueue.front();
            nodeQueue.pop();
            visitedNodes[currentNode] = true;
            for (int nextNode : adjacentList[currentNode]) {
                cap = edgeCapacity[currentNode][nextNode];
                flow = edgeFlow[currentNode][nextNode];
                if (!visitedNodes[nextNode] && cap > flow) {
                    nodeQueue.push(nextNode);
                    parentNodes[nextNode] = currentNode;
                    if (nextNode == sink) {
                        return true;
                    }
                }
            }
        }
        return false;
    }

public:
    EdmondsKarpSolver()
        : edgeCapacity(emptyNetwork.edgeCapacity), edgeFlow(emptyNetwork.edgeFlow),
          adjacentList(emptyNetwork.adjacentList), Solver("EdmondsKarp") {}

    // 计算最大流
    long long calculateMaxFlow(FlowNetwork& network) override {
        source = network.source;
        sink = network.sink;
        edgeCapacity = network.edgeCapacity;
        edgeFlow = network.edgeFlow;
        adjacentList = network.adjacentList;
        visitedNodes.resize(network.totalNodes);
        parentNodes.resize(network.totalNodes);
        long long maxFlow = 0;
        long long residual;
        while (findAugmentingPathBFS()) {
            long long pathResidual = INFINITE;
            for (int v = sink; v != source; v = parentNodes[v]) {
                int u = parentNodes[v];
                for (int nextNode : adjacentList[u]) {
                    if (nextNode == v) {
                        pathResidual = min(pathResidual, edgeCapacity[u][nextNode] - edgeFlow[u][nextNode]);
                        break;
                    }
                }
            }
            for (int v = sink; v != source; v = parentNodes[v]) {
                int u = parentNodes[v];
                edgeFlow[u][v] += pathResidual;
                edgeFlow[v][u] -= pathResidual;
            }
            maxFlow += pathResidual;
        }
        return maxFlow;
    }
};


// Dinic算法
class DinicSolver : public Solver {
protected:
    vector<vector<long long>>& edgeCapacity;
    vector<vector<long long>>& edgeFlow;
    vector<vector<int>>& adjacentList;
    int source, sink;
    vector<int> nodeLevel;

    // 使用广度优先搜索构建层次图
    bool buildLevelGraph() {
        queue<int> nodeQueue;
        nodeQueue.push(source);
        fill(nodeLevel.begin(), nodeLevel.end(), -1);
        nodeLevel[source] = 0;

        while (!nodeQueue.empty()) {
            int currentNode = nodeQueue.front();
            nodeQueue.pop();
            for (int nextNode : adjacentList[currentNode]) {
                if (nodeLevel[nextNode] == -1 && edgeCapacity[currentNode][nextNode] > edgeFlow[currentNode][nextNode]) {
                    nodeLevel[nextNode] = nodeLevel[currentNode] + 1;
                    nodeQueue.push(nextNode);
                }
            }
        }
        return nodeLevel[sink] != -1;
    }

    // 使用深度优先搜索寻找增广路径
    long long findAugmentingPathDinic(int currentNode, long long minResidual) {
        if (currentNode == sink) {
            return minResidual;
        }
        long long cap, flow, residual;
        for (int nextNode : adjacentList[currentNode]) {
            cap = edgeCapacity[currentNode][nextNode];
            flow = edgeFlow[currentNode][nextNode];
            if (nodeLevel[currentNode] + 1 == nodeLevel[nextNode] && cap > flow) {
                residual = findAugmentingPathDinic(nextNode, min(minResidual, cap - flow));
                if (residual > 0) {
                    edgeFlow[currentNode][nextNode] += residual;
                    edgeFlow[nextNode][currentNode] -= residual;
                    return residual;
                }
            }
        }
        return 0;
    }

public:
    DinicSolver()
        : edgeCapacity(emptyNetwork.edgeCapacity), edgeFlow(emptyNetwork.edgeFlow),
          adjacentList(emptyNetwork.adjacentList), Solver("Dinic") {}

    // 计算最大流
    long long calculateMaxFlow(FlowNetwork& network) override {
        source = network.source;
        sink = network.sink;
        edgeCapacity = network.edgeCapacity;
        edgeFlow = network.edgeFlow;
        adjacentList = network.adjacentList;
        nodeLevel.resize(network.totalNodes, -1);
        long long maxFlow = 0;
        
        for (bool hasLevelGraph = buildLevelGraph(); 
            hasLevelGraph; 
            hasLevelGraph = buildLevelGraph()) {
            for (long long residual = findAugmentingPathDinic(source, INFINITE); 
                residual > 0; 
                residual = findAugmentingPathDinic(source, INFINITE)) {
                maxFlow += residual;
            }
        }
        
        return maxFlow;
    }
};


// Dinic（弧优化）
class DinicCurrentArcSolver : public DinicSolver {
    vector<int> currentArc;

    // 使用深度优先搜索寻找增广路径
    long long findAugmentingPathArc(int currentNode, long long minResidual) {
        if (currentNode == sink) {
            return minResidual;
        }
        long long cap, flow, residual;
        int adjSize = adjacentList[currentNode].size();
        int nextNode;
        for (int& i = currentArc[currentNode]; i < adjSize; i++) {
            nextNode = adjacentList[currentNode][i];
            cap = edgeCapacity[currentNode][nextNode];
            flow = edgeFlow[currentNode][nextNode];
            if (nodeLevel[currentNode] + 1 == nodeLevel[nextNode] && cap > flow) {
                residual = findAugmentingPathArc(nextNode, min(minResidual, cap - flow));
                if (residual > 0) {
                    edgeFlow[currentNode][nextNode] += residual;
                    edgeFlow[nextNode][currentNode] -= residual;
                    return residual;
                }
            }
        }
        return 0;
    }

public:
    DinicCurrentArcSolver() : DinicSolver() {
        methodName = "Dinic_Current_Arc";
    }

    // 计算最大流
    long long calculateMaxFlow(FlowNetwork& network) override {
        source = network.source;
        sink = network.sink;
        edgeCapacity = network.edgeCapacity;
        edgeFlow = network.edgeFlow;
        adjacentList = network.adjacentList;
        nodeLevel.resize(network.totalNodes, -1);
        currentArc.resize(network.totalNodes, 0);

        long long maxFlow = 0;
        long long residual;
        while (buildLevelGraph()) {
            fill(currentArc.begin(), currentArc.end(), 0);
            while ((residual = findAugmentingPathArc(source, INFINITE)) > 0) {
                maxFlow += residual;
            }
        }
        return maxFlow;
    }
};


// 测试函数
void performTest(BaseballCompetition& competition, Solver* solvers[], int solverCount, int repeatCount, bool printResult) {
    for (int i = 0; i < solverCount; i++) {
        bool shouldPrint = printResult;
        cout << '\n' << solvers[i]->methodName << '\n';
        double totalTime = 0;
        for (int j = 0; j < repeatCount; j++) {
            auto startTime = chrono::steady_clock::now();
            competition.eliminationCalculation(solvers[i], shouldPrint);
            auto endTime = chrono::steady_clock::now();
            totalTime += chrono::duration<double, milli>(endTime - startTime).count();
            shouldPrint = false;
        }
        printf("avg times:%fms\n", totalTime / repeatCount);
    }
}


int main() {

    BaseballCompetition competition;

    FordFulkersonSolver ffSolver;
    EdmondsKarpSolver ekSolver;
    DinicSolver dinicSolver;
    DinicCurrentArcSolver dinicCASolver;

    ifstream inputFile;
    string fileName = "teams12.txt";
    inputFile.open(fileName, ios::in);
    inputFile >> competition;
    Solver* solvers[4] = {&ffSolver, &ekSolver, &dinicSolver, &dinicCASolver};
    performTest(competition, solvers, 4, 1, false);  // 最后一个参数，控制是否打印比赛结果
  
    return 0;

}


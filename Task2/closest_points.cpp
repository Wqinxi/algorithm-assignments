#include <iostream>
#include <cmath>
#include <cstdlib>
#include <ctime>
#include <algorithm>
using namespace std;

const int n = 1000*1000;

struct Point {
    double x;
    double y;
    Point() {}
    Point(double x, double y) :x(x), y(y) {}
};

struct Point_Y:Point
{
    int xIndex;
};


class ClosestPairPoints{
    double dis(const Point& a, const Point& b){
        return sqrt(pow(a.x - b.x, 2) + pow(a.y - b.y, 2));
    }
    static bool cmp_x(const Point& a, const Point& b){
        return a.x < b.x;
    }
    static bool cmp_y(const Point& a, const Point& b){
        return a.y < b.y;
    }
    const char FILE_PATH[64] = "C:/Users/Jennifer/source/codes/algorithm/Task2/output.xls";
    const int RANGE = 1000 * 1000 * 1000;
    const int INF = 0x7FFFFFFF;
    Point *arrX;
    int len;
public:
    ClosestPairPoints(){};
    ClosestPairPoints(int n){
        arrX = new Point[n];
        len = n;
    };
    ~ClosestPairPoints(){
        delete arrX;
    }

    void initArr() { 
        srand(time(0));
        for(int i = 0; i < len; ++i){
            arrX[i].x = (rand() % RANGE - RANGE / 2) * 1.0;
            arrX[i].y = (rand() % RANGE - RANGE / 2) * 1.0;
        }
    }

    double generalSolution(int data_size){
        double min = dis(arrX[0], arrX[1]);
        double temp;
        for(int i = 0; i < data_size; ++i){
            for(int j = i + 1; j < data_size; ++j){
                temp = dis(arrX[i], arrX[j]);
                min = (min < temp)? min: temp;
            }
        }
        return min;
    }

    inline double min(double a, double b){
        return (a < b)? a: b;
    }

    double merge(int l, int mid, int r, double d, Point_Y *arrY){
        int ip=0;
        Point_Y * arrYP = new Point_Y[r-l+1];
        for (int i = 0; i < r-l+1; i++) {
            if (abs(arrY[i].x-arrX[mid].x) <= d) {
                arrYP[ip++] = arrY[i];
            }
        }
        double d3;
        for(int i = 0; i < ip; ++i){
            for(int j = 0; j < 7 && j < ip; ++j){
                if((d3 = dis(arrYP[i], arrYP[i+j])) < d){
                    d = d3;
                }
            }
        }
        delete arrYP;
        return d;
    }

    double divideAndConquerSolution(int l, int r, Point_Y* arrY){
        // 点的数量小于等于3时直接求解
        if(l == r)
            return INF;
        if(l + 1 == r)
            return dis(arrX[l], arrX[r]);
        if(l + 2 == r)
            return min(dis(arrX[l], arrX[l + 1]),
                       min(dis(arrX[l], arrX[l + 2]),
                           dis(arrX[l + 1], arrX[l + 2])));
        // 分
        int mid = (l + r) >> 1;
        int il=0;
        int ir=0;
        Point_Y * arrYL = new Point_Y[mid-l+1];
        Point_Y * arrYR = new Point_Y[r-mid];
        for (int i = 0; i <= r-l+1; i++) {
            if (arrY[i].xIndex <= mid) {
                arrYL[il++] = arrY[i];
            } else {
                arrYR[ir++] = arrY[i];
            }
        }

        double d1 = divideAndConquerSolution(l, mid, arrYL);
        double d2 = divideAndConquerSolution(mid + 1, r, arrYR);
        delete arrYL;
        delete arrYR;
        double d = min(d1, d2);

        // 治
        return merge(l, mid, r, d, arrY);
    }

    void test(){
        FILE *fp = fopen(FILE_PATH, "w");
        fprintf(fp, "%s\t%s\t%s\n",
                "data size", "general solution", "divide and conquer solution");

        for(int data_size = len / 10; data_size <= len ; data_size += len / 10){
            printf("data size: %d\n", data_size);
            clock_t start, end;
            double time_used1, time_used2;
            initArr();

            // 蛮力
            start = clock();
            printf("result of general solution: %.2f\n", generalSolution(data_size));
            end = clock();
            time_used1 = ((double) (end - start)) / CLOCKS_PER_SEC;
            printf("time cost: %.6f\n", time_used1);

            // 分治
            start = clock();
            sort(arrX, arrX + data_size - 1, cmp_x);
            Point_Y *arrY = new Point_Y[data_size];
            for(int i = 0; i < data_size; ++i){
                arrY[i].x = arrX[i].x;
                arrY[i].y = arrX[i].y;
                arrY[i].xIndex = i;
            }
            sort(arrY, arrY + data_size - 1, cmp_y);
            printf("result of divide and conquer solution: %.2f\n",
                   divideAndConquerSolution(0, data_size - 1, arrY));
            delete arrY;
            end = clock();
            time_used2 = ((double) (end - start)) / CLOCKS_PER_SEC;
            printf("time cost: %.6f\n\n", time_used2);
            
            // 保存结果
            fprintf(fp, "%d\t%.6f\t%.6f\n",
                    data_size, time_used1, time_used2);
            // break;
        }
        fclose(fp);
    }
};

int main() {
    ClosestPairPoints *solution = new ClosestPairPoints(n);
    solution->test();
    return 0;
}

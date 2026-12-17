#include <stdio.h>
#include <stdlib.h>
#include <limits.h>

int minCost(int** grid, int gridSize, int* gridColSize) {
    int m = gridSize;
    int n = gridColSize[0];
    int total = m * n;

    // 1. 定義四個方向的位移：順序必須完全對應題目的 1(右), 2(左), 3(下), 4(上)
    int dr[4] = {0, 0, 1, -1};
    int dc[4] = {1, -1, 0, 0};

    // 2. 配置並初始化最小花費陣列 dist，全部設為最大值 INT_MAX
    int* dist = (int*)malloc(total * sizeof(int));
    for (int i = 0; i < total; i++) {
        dist[i] = INT_MAX;
    }

    // 3. 建立環狀雙端佇列 (Circular Deque)
    // 容量設為 total * 2 確保在極端情況下前端與後端推進不會覆蓋未處理的元素
    int cap = total * 2;
    int* deque = (int*)malloc(cap * sizeof(int));
    int front = 0, rear = 0;

    // 4. 起點 (0, 0) 的花費為 0，放入佇列
    dist[0] = 0;
    deque[rear] = 0;
    rear = (rear + 1) % cap;

    // 5. 開始執行 0-1 BFS
    while (front != rear) {
        // 從佇列前端取出目前花費最小的格子
        int curr = deque[front];
        front = (front + 1) % cap;

        int r = curr / n;
        int c = curr % n;

        // 如果已經走到終點 (m-1, n-1)，由於佇列按花費排序，此即最小花費
        if (r == m - 1 && c == n - 1) {
            int ans = dist[curr];
            free(dist);
            free(deque);
            return ans;
        }

        // 嘗試往四個方向移動
        for (int d = 0; d < 4; d++) {
            int nr = r + dr[d];
            int nc = c + dc[d];

            // 檢查是否超出網格邊界
            if (nr < 0 || nr >= m || nc < 0 || nc >= n) {
                continue;
            }

            // 判斷這一步需不需要花費：
            // 題目箭頭編號為 1~4，陣列索引 d 為 0~3，因此 d + 1 == grid[r][c] 代表順著走
            int cost = (d + 1 == grid[r][c]) ? 0 : 1;
            int next = nr * n + nc;
            int newDist = dist[curr] + cost;

            // 如果找到更省花費的路徑，就更新 dist 並加入雙端佇列
            if (newDist < dist[next]) {
                dist[next] = newDist;
                if (cost == 0) {
                    // 花費為 0：插隊放到佇列最前端 (Front)
                    front = (front - 1 + cap) % cap;
                    deque[front] = next;
                } else {
                    // 花費為 1：排隊放到佇列最後端 (Rear)
                    deque[rear] = next;
                    rear = (rear + 1) % cap;
                }
            }
        }
    }

    int ans = dist[total - 1];
    free(dist);
    free(deque);
    return ans;
}
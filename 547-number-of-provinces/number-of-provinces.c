#include <stdio.h>
#include <stdlib.h>

// 深度優先搜尋 (DFS) 輔助函式：把與 curr 相連的所有城市都標記為已拜訪
void dfs(int** isConnected, int n, int* visited, int curr) {
    // 1. 將當前城市標記為已拜訪
    visited[curr] = 1;

    // 2. 檢查所有其他城市 j，看看是否與 curr 相連
    for (int j = 0; j < n; j++) {
        // 如果 curr 與 j 相連，且 j 還沒被拜訪過，就繼續深入探索 j
        if (isConnected[curr][j] == 1 && visited[j] == 0) {
            dfs(isConnected, n, visited, j);
        }
    }
}

int findCircleNum(int** isConnected, int isConnectedSize, int* isConnectedColSize) {
    int n = isConnectedSize;

    // 使用 calloc 配置 visited 陣列，會自動將所有元素初始化為 0
    int* visited = (int*)calloc(n, sizeof(int));
    int provinces = 0; // 記錄省份總數

    // 依序檢查每一個城市
    for (int i = 0; i < n; i++) {
        // 如果這個城市還沒被拜訪過，代表找到一個新的省份
        if (visited[i] == 0) {
            provinces++;
            // 從城市 i 出發，把整個省份的所有城市都標記起來
            dfs(isConnected, n, visited, i);
        }
    }

    // 釋放動態配置的記憶體，避免記憶體洩漏 (Memory Leak)
    free(visited);

    return provinces;
}
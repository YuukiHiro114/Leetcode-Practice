#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// 動態陣列的擴容輔助函式：當存放答案的空間不夠時，將容量加倍
void ensureCapacity(int*** result, int** returnColumnSizes, int* capacity, int size) {
    if (size >= *capacity) {
        *capacity *= 2;
        *result = (int**)realloc(*result, (*capacity) * sizeof(int*));
        *returnColumnSizes = (int*)realloc(*returnColumnSizes, (*capacity) * sizeof(int));
    }
}

// 深度優先搜尋 (DFS) 與回溯輔助函式
void dfs(int** graph, int* graphColSize, int curr, int target,
         int* path, int pathLen,
         int*** result, int** returnColumnSizes, int* returnSize, int* capacity) {
    // 1. 將當前節點加入路徑中
    path[pathLen] = curr;
    pathLen++;

    // 2. 基礎條件：如果已經抵達終點 (n - 1)
    if (curr == target) {
        // 檢查答案陣列空間是否足夠
        ensureCapacity(result, returnColumnSizes, capacity, *returnSize);

        // 配置一塊新記憶體，把當前的 path 複製進去存檔
        int* copy = (int*)malloc(pathLen * sizeof(int));
        memcpy(copy, path, pathLen * sizeof(int));

        (*result)[*returnSize] = copy;
        (*returnColumnSizes)[*returnSize] = pathLen;
        (*returnSize)++;
        return; // 抵達終點後就不用再往下找了，直接返回上一層
    }

    // 3. 遞迴探索當前節點的所有鄰居（下一個可走的節點）
    for (int i = 0; i < graphColSize[curr]; i++) {
        int nextNode = graph[curr][i];
        dfs(graph, graphColSize, nextNode, target,
            path, pathLen,
            result, returnColumnSizes, returnSize, capacity);
    }
    // 註：因為 pathLen 是「傳值 (Pass by value)」，
    // 函式結束退回上一層時，上一層的 pathLen 會自動維持原本的長度，達到回溯效果。
}

/**
 * Return an array of arrays of size *returnSize.
 * The sizes of the arrays are returned as *returnColumnSizes array.
 * Note: Both returned array and *columnSizes array must be malloced, assume caller calls free().
 */
int** allPathsSourceTarget(int** graph, int graphSize, int* graphColSize,
                           int* returnSize, int** returnColumnSizes) {
    int capacity = 64; // 初始預設可存放 64 條路徑，不夠再自動擴容
    *returnSize = 0;   // 目前找到的路徑數量初始化為 0

    // 配置回傳用的二維陣列與每條路徑長度的陣列
    int** result = (int**)malloc(capacity * sizeof(int*));
    *returnColumnSizes = (int*)malloc(capacity * sizeof(int));

    // 用來暫存「目前正在走的這條路徑」，因為是 DAG，路徑最長只會包含所有節點 (graphSize)
    int* path = (int*)malloc(graphSize * sizeof(int));

    // 從起點 0 開始進行 DFS，目標終點是 graphSize - 1
    dfs(graph, graphColSize, 0, graphSize - 1,
        path, 0,
        &result, returnColumnSizes, returnSize, &capacity);

    // 釋放暫存路徑陣列的記憶體，避免記憶體洩漏 (Memory Leak)
    free(path);

    return result;
}
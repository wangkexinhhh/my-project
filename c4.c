// Question4 好朋友
#include <stdio.h>
#include <stdlib.h>

typedef struct
{
    int *parent; // 父节点
    int *size;   // 每个连通分量有多少个人
    int count;   // 有多少个连通分量
} UnionFind;

// 初始化并查集
UnionFind *initUF(int n)
{
    UnionFind *uf = (UnionFind *)malloc(sizeof(UnionFind));
    uf->parent = (int *)malloc((n + 1) * sizeof(int));
    uf->size = (int *)malloc((n + 1) * sizeof(int));
    uf->count = n; // 开始，每个人都不认识

    for (int i = 1; i <= n; i++)
    {
        uf->parent[i] = i;
        uf->size[i] = 1;
    }

    return uf;
}

// 查找根节点/路径压缩
int find(UnionFind *uf, int x)
{
    if (uf->parent[x] != x)
        uf->parent[x] = find(uf, uf->parent[x]);
    return uf->parent[x];
}

// 合并两个集合（小的合并入大的）
void unionSet(UnionFind *uf, int x, int y)
{
    int rootx = find(uf, x);
    int rooty = find(uf, y);

    // x,y已经在同一个集合了（x,y已经认识了）
    if (rootx == rooty)
        return;

    // x,y不认识,先让rootx恒为大的根
    if (uf->size[rootx] < uf->size[rooty])
    {
        int temp = rootx;
        rootx = rooty;
        rooty = temp;
    }
    // 连接x,y
    uf->parent[rooty] = rootx;
    uf->size[rootx] = uf->size[rootx] + uf->size[rooty];
    uf->count--;
}

int main()
{
    int n, m;
    scanf("%d %d", &n, &m); // n个小朋友，有m天。
    UnionFind *uf = initUF(n);

    for (int day = 1; day <= m; day++)
    {
        // 输入两个小朋友
        int a, b;
        scanf("%d %d", &a, &b);
        // 两个小朋友认识
        unionSet(uf, a, b);
        // 是否所有小朋友都认识了
        if (uf->count == 1)
        {
            printf("%d", day);
            free(uf->parent);
            free(uf->size);
            free(uf);
            return 0;
        }
    }

    // 如果还没认识完
    printf("-1\n");
    free(uf->parent);
    free(uf->size);
    free(uf);
    return 0;
}
// 问题5. 拿破仑蛋糕
//  问题5. 拿破仑蛋糕
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
int main()
{
    int t;
    scanf("%d", &t);

    char **results = (char **)malloc(t * sizeof(char *));
    int result_idx = 0;
    while (t--)
    {
        int n; // 层数
        scanf("%d", &n);

        // 创立数组，记录奶油添加情况
        int *a = (int *)malloc(n * sizeof(int));
        for (int m = 0; m < n; m++)
        {
            scanf("%d", &a[m]);
        }

        // 创立差分数组
        int *diff = (int *)calloc(n + 2, sizeof(int));

        // 外循环：遍历每层奶油
        for (int i = 0; i < n; i++)
        {
            int cur_floor = i + 1;             // 让当前层为1 - n+1层
            int bottom = cur_floor - a[i] + 1; // 奶油浸没范围（bottom——cur_floor）
            if (bottom < 1)
                bottom = 1;      // 奶油最多浸没到1层
            int top = cur_floor; // 当前层为最高层

            diff[bottom]++;
            if (top + 1 <= n)
            {
                diff[top + 1]--;
            }
        }

        char *result = (char *)malloc(n * 3 + 2);
        result[0] = '\0';
        char temp[10];
        // 计算前缀和
        int curr = 0;
        for (int i = 1; i <= n; i++)
        {
            curr += diff[i];
            sprintf(temp, "%d", curr > 0 ? 1 : 0);
            strcat(result, temp);
            if (i < n)
                strcat(result, " ");
        }
        strcat(result, "\n");
        results[result_idx++] = result;

        free(a);
        free(diff);
    }

    for (int i = 0; i < result_idx; i++)
    {
        printf("%s", results[i]);
        free(results[i]);
    }
    free(results);

    return 0;
}
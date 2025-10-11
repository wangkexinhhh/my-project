// Question 3 抛硬币
// 由分析可知，美观数符合斐波那契数列，且f(1)=2,f(2)=4
#include <stdio.h>
#define MOD 1000000007

// 计算美观数
long long fact(int n)
{
    if (n == 1)
        return 2 % MOD;
    else if (n == 2)
        return 4 % MOD;

    long long a = 2;
    long long b = 4; // f(1)=2,f(2)=4
    long long c;

    for (int i = 3; i <= n; i++)
    {
        c = (a + b) % MOD;
        a = b;
        b = c;
    }
    return b;
}
// 算总数
long long power(int n)
{
    long long result = 1;
    int i = 0;
    while (i < n)
    {
        result = (result * 2) % MOD;
        i++;
    }
    return result;
}

int main()
{
    long long N = 0, choulou = 0;
    printf("请输入一个正整数N(1≤N≤10000)，表示硬币的个数。", N);
    scanf("%d", &N);

    if (N < 3)
    {
        printf("0\n");
        return 0;
    }

    // 算美观
    long long meiguan = fact(N);

    // 算总数
    long long total = power(N);

    choulou = (total - meiguan) % MOD;

    printf("%lld", choulou);
    return 0;
}
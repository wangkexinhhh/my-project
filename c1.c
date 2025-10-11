// Question 1 加法
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

// 字符串逆序
void reverse(char *str)
{
    int len = strlen(str);
    int i = 0;
    for (; i < len / 2; i++)
    {
        char temp = str[i];
        str[i] = str[len - i - 1];
        str[len - i - 1] = temp;
    }
}

// 去除数字前的0
void remove_zero(char *str)
{
    int len = strlen(str);
    int n = 0;
    int start = 0;
    // 若有0，第一个数字后移
    while (start < len && str[start] == '0')
        start++;
    // 如果全是0
    if (start == len)
    {
        str[0] = '0';
        str[1] = '\0';
    }
    else
    {
        while (start < len)
        {
            str[n] = str[start];
            n++;
            start++;
        }
    }
}

// 比较a,b大小
int cmp_abso(char *a, char *b)
{
    int len_a = strlen(a);
    int len_b = strlen(b);
    if (len_a != len_b)
        return len_a > len_b ? 1 : -1;
    else
        return strcmp(a, b);
}

// 绝对值相加
char *add_abso(char *a_rev, char *b_rev)
{
    int max_len = strlen(a_rev) > strlen(b_rev) ? strlen(a_rev) : strlen(b_rev);
    char *res = malloc(max_len + 2);
    int temp = 0; // 判断是否进位
    int i = 0;
    // 开始相加
    while (i < max_len || temp != 0)
    {
        int ma = (i < strlen(a_rev)) ? (a_rev[i] - '0') : 0;
        int mb = (i < strlen(b_rev)) ? (b_rev[i] - '0') : 0;
        int sum = ma + mb + temp;
        res[i] = sum % 10 + '0';
        temp = sum / 10;
        i++;
    }
    res[i] = '\0';
    return res;
}

// 绝对值相减
char *sub_abso(char *a_rev, char *b_rev)
{
    int len_a = strlen(a_rev), len_b = strlen(b_rev);
    char *res = malloc(len_a + 1);
    int borrow = 0;
    int i = 0;

    while (i < strlen(a_rev))
    {
        int ma = a_rev[i] - '0' - borrow;
        int mb = (i < len_b) ? (b_rev[i] - '0') : 0;
        // 当前b的这一位，如果b没这位，就当0
        // 需要借位
        if (ma < mb)
        {
            ma = ma + 10;
            borrow = 1;
        }
        else
            borrow = 0;
        res[i] = (ma - mb) + '0';
        i++;
    }
    res[i] = '\0';

    // 去掉0
    reverse(res);
    remove_zero(res);
    return res;
}

int main()
{
    char a[100], b[100];
    printf("输入第一个数:");
    scanf("%s", a);
    printf("输入第二个数:");
    scanf("%s", b);

    // 看符号,取绝对值
    int sign_a = 1, sign_b = 1; // 1为正；-1为负
    char *abso_a = a;
    char *abso_b = b;
    if (a[0] == '-')
    {
        sign_a = -1;
        abso_a = a + 1; // 跳过-
    }
    if (b[0] == '-')
    {
        sign_b = -1;
        abso_b = b + 1; // 跳过-
    }

    // 绝对值去0，逆序
    remove_zero(abso_a);
    remove_zero(abso_b);
    reverse(abso_a);
    reverse(abso_b);

    char *result = NULL;

    // a,b同号
    if (sign_a == sign_b)
    {
        result = add_abso(abso_a, abso_b);
        reverse(result);
        // 输出结果
        if (sign_a == -1)
            printf("两数之和： -%s\n", result);
        else
            printf("两数之和： %s\n", result);
    }
    // a,b异号
    else
    {
        // 正常顺序绝对值大小
        reverse(abso_a);
        reverse(abso_b);
        int cmp = cmp_abso(abso_a, abso_b);
        // 逆序计算
        reverse(abso_a);
        reverse(abso_b);

        if (cmp > 0 || cmp == 0)
        { // a的绝对值更大
            result = sub_abso(abso_a, abso_b);
            if (sign_a == -1)
                printf("两数之和： -%s\n", result);
            else
                printf("两数之和： %s\n", result);
        }
        else
        {
            result = sub_abso(abso_b, abso_a);
            if (sign_b == -1)
                printf("两数之和： -%s\n", result);
            else
                printf("两数之和： %s\n", result);
        }
    }

    free(result);
    return 0;
}
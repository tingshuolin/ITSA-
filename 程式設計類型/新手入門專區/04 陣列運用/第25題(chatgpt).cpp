#include <stdio.h>

int main(void)
{
    int n, m;
    int a[30][30] = {0};

    scanf("%d,%d", &n, &m);

    int top = 0;
    int bottom = n - 1;
    int left = 0;
    int right = n - 1;

    int num = 1;

    if (m == 1)
    {
        while (top <= bottom && left <= right)
        {
            // 上：由左至右
            for (int j = left; j <= right; j++)
                a[top][j] = num++;
            top++;

            // 右：由上至下
            for (int i = top; i <= bottom; i++)
                a[i][right] = num++;
            right--;

            // 下：由右至左
            if (top <= bottom)
            {
                for (int j = right; j >= left; j--)
                    a[bottom][j] = num++;
                bottom--;
            }

            // 左：由下至上
            if (left <= right)
            {
                for (int i = bottom; i >= top; i--)
                    a[i][left] = num++;
                left++;
            }
        }
    }
    else
    {
        while (top <= bottom && left <= right)
        {
            // 左：由上至下
            for (int i = top; i <= bottom; i++)
                a[i][left] = num++;
            left++;

            // 下：由左至右
            for (int j = left; j <= right; j++)
                a[bottom][j] = num++;
            bottom--;

            // 右：由下至上
            if (left <= right)
            {
                for (int i = bottom; i >= top; i--)
                    a[i][right] = num++;
                right--;
            }

            // 上：由右至左
            if (top <= bottom)
            {
                for (int j = right; j >= left; j--)
                    a[top][j] = num++;
                top++;
            }
        }
    }

    // 輸出，每個數字固定三位數
    for (int i = 0; i < n; i++)
    {
        for (int j = 0; j < n; j++)
        {
            printf("%03d", a[i][j]);

            if (j < n - 1)
                printf(" ");
        }
        printf("\n");
    }

    return 0;
}

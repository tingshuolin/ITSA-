
#include <stdio.h>
#include <string.h>

int main(void)
{
    int n;
    char s[256];

    scanf("%d", &n);
    getchar();

    fgets(s, sizeof(s), stdin);

    int len = strlen(s);
    int pos = 0;

    while (pos < len && s[pos] != '\n')
    {
        char line[256];
        int col = 0;

        int lastGap = -1;
        int lastWordStart = -1;

        // 跳過行首空白（規則 3）
        while (pos < len && s[pos] == ' ')
            pos++;

        if (pos >= len || s[pos] == '\n')
            break;

        int finished = 0;

        while (!finished)
        {
            // 讀取單字
            int start = pos;

            while (pos < len &&
                   s[pos] != ' ' &&
                   s[pos] != '\n')
            {
                pos++;
            }

            int wordLen = pos - start;

            if (wordLen == 0)
                break;

            // 第一個單字
            if (col == 0)
            {
                // 單字超過整行寬度
                if (wordLen > n)
                {
                    if (n == 1)
                    {
                        line[col++] = s[start];
                        pos = start + 1;
                    }
                    else
                    {
                        int take = n - 1;

                        for (int j = 0; j < take; j++)
                            line[col++] = s[start + j];

                        line[col++] = '-';
                        pos = start + take;
                    }

                    finished = 1;
                }
                else
                {
                    for (int j = 0; j < wordLen; j++)
                        line[col++] = s[start + j];
                }
            }
            else
            {
                int available = n - col - 1;

                // 單字可以完整放入
                if (col + 1 + wordLen <= n)
                {
                    lastGap = col;
                    line[col++] = ' ';

                    lastWordStart = col;

                    for (int j = 0; j < wordLen; j++)
                        line[col++] = s[start + j];
                }
                // 單字需要斷字
                else if (available >= 3 &&
                         wordLen > available - 1)
                {
                    int take = available - 1;

                    lastGap = col;
                    line[col++] = ' ';

                    for (int j = 0; j < take; j++)
                        line[col++] = s[start + j];

                    line[col++] = '-';

                    pos = start + take;
                    finished = 1;
                }
                // 單字移至下一行
                else
                {
                    pos = start;
                    finished = 1;
                }
            }

            // 跳過單字後的空白
            while (pos < len && s[pos] == ' ')
                pos++;

            // 已經填滿一行
            if (col >= n)
                finished = 1;

            if (pos >= len || s[pos] == '\n')
                finished = 1;
        }

        // 輸出目前這一行
        if (lastGap != -1 && col < n &&
            pos < len && s[pos] != '\n')
        {
            int extra = n - col;

            for (int j = 0; j < lastGap; j++)
                putchar(line[j]);

            // 增加空白，將空白移至最後一個單字之前
            for (int j = 0; j < extra + 1; j++)
                putchar(' ');

            for (int j = lastGap + 1; j < col; j++)
                putchar(line[j]);
        }
        else
        {
            for (int j = 0; j < col; j++)
                putchar(line[j]);
        }

        putchar('\n');
    }

    return 0;
}


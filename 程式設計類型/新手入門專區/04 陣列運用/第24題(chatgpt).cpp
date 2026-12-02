#include <stdio.h>
#include <stdlib.h>

typedef struct {
    int score;
    int boy;
    int girl;
} Pair;

int cmp(const void *a, const void *b)
{
    Pair *x = (Pair *)a;
    Pair *y = (Pair *)b;

    return y->score - x->score;
}

int main(void)
{
    int n;
    int score[101][101] = {0};
    int usedBoy[101] = {0};
    int usedGirl[101] = {0};

    Pair pairs[10000];
    int count = 0;

    scanf("%d", &n);

    for (int i = 1; i <= n; i++)
    {
        for (int j = 1; j <= n; j++)
        {
            scanf("%d", &score[i][j]);

            pairs[count].score = score[i][j];
            pairs[count].boy = i;
            pairs[count].girl = j;
            count++;
        }
    }

    // 依好感分數由高到低排序
    qsort(pairs, count, sizeof(Pair), cmp);

    // 依序配對，已配對的人不再重複配對
    for (int i = 0; i < count; i++)
    {
        int b = pairs[i].boy;
        int g = pairs[i].girl;

        if (!usedBoy[b] && !usedGirl[g])
        {
            printf("boy %d pair with girl %d\n", b, g);

            usedBoy[b] = 1;
            usedGirl[g] = 1;
        }
    }

    return 0;
}

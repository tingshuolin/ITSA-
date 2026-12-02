#include <stdio.h>
#include <stdlib.h>
int main() 
{
int m, n, i, j, r, c; 

scanf("%d %d", &r, &c);

int matrix[r][c], transpose[c][r];

for (i = 0; i < r; i++) 
{
	for (j = 0; j < c; j++) 
	{
		scanf("%d", &matrix[i][j]);
		
	}
}

for (i = 0; i < r; i++) 
{
	for (j = 0; j < c; j++)
	{
		transpose[j][i] = matrix[i][j];
	}
}

for (i = 0; i < c; i++) 
{
	for (j = 0; j < r; j++)
	{
		if(j+1 >= r)
		{
			printf("%d", transpose[i][j]);
			printf("ee");
			break;
		}
		printf("%d ", transpose[i][j]);
	}
	//printf("\b\b");
	printf("\n");
}

return 0;

}

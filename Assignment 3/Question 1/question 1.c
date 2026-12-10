/*
 * Question 1
 * 26K-2503
 */
#include <stdio.h>
#include <stdlib.h>
int **makegrid(int n){
    int **p =malloc(n*sizeof(int *));
    for (int i=0; i<n; i++) 
	p[i]=malloc(n *sizeof(int));
    return p;
}

void freegrid(int **p, int n){
    for (int i=0; i<n; i++)
	 free(p[i]);
    free(p);
}

int main(int argc, char *argv[]){
    if (argc != 2){
        printf("Usage: %s <file>\n", argv[0]);
        return 1;
    }
    FILE *fp =fopen(argv[1], "r");
    if (!fp) return 1;
    int n, g;
    fscanf(fp,"%d %d", &n, &g);
    int **cur =makegrid(n);
    int **nxt=makegrid(n);
    for (int i = 0;i <n; i++)
        for (int j =0; j < n; j++)
		fscanf(fp, "%d", &cur[i][j]);
    fclose(fp);
    for (int step =0; step<g; step++){
        for (int i=0; i <n; i++){
            for (int j=0; j <n; j++){
                int cnt =0;
                for (int di =-1; di <=1; di++)
                    for (int dj =-1; dj <=1; dj++){
                        if (di== 0 && dj== 0) 
						continue;
                        int ni = i +di, nj =j + dj;
                        if (ni >=0 && ni<n && nj >=0 && nj<n && cur[ni][nj]) cnt++;
                    }
                if (cur[i][j]) nxt[i][j] = (cnt==2 || cnt==3) ? 1 : 0;
                else nxt[i][j] = (cnt==3) ? 1:0;
            }
        }
        for (int i=0; i<n; i++)
            for (int j=0; j<n; j++) cur[i][j] = nxt[i][j];
    }
    for (int i =0; i<n; i++){
        for (int j =0; j <n; j++) 
		printf("%d ", cur[i][j]);
        printf("\n");
    }
    freegrid(cur, n);
    freegrid(nxt, n);
    return 0;
}

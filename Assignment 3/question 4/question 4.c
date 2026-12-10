/*
 * Question 4
 * 26K-2503
 */
#include <stdio.h>
int main(void){
    int n;
    printf("Enter odd N: ");
    scanf("%d", &n);
    int rows =2*n-1;
    int mid = 2 *(n-1);
    int cols = 2 *mid+ 1;
    for (int r =0; r<rows; r++){
        for (int c = 0; c <cols; c++){
            int star = 0;
            if (r <n){
                if (c == mid -2*r || c == mid+2*r) 
				star = 1;
            } else if (r<rows-1){
                int step =r-(n-1);
                if (c ==step || c ==cols-1-step) 
				star = 1;
            } else{
                int l =n-1;
                int rt =cols - 1 - (n-1);
                if (c >= l && c <= rt && (c - l) % 2 == 0) star = 1;
            }
            if (star) printf("*");
            else printf(" ");
        }
        printf("\n");
    }
    return 0;
}

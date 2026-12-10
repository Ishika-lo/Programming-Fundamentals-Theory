/*
 * Question 5: Star Pattern
 * 26K-2503
 */
#include <stdio.h>
int main(void){
    int n;
    printf("Enter odd N: ");
    scanf("%d", &n);
    int rows =3*n-2;
    int mid = 2 *(n-1);
    int cols = 2 *mid+1;
    for (int r = 0; r<rows; r++){
        for (int c = 0; c <cols; c++){
            int star =0;
            if (r < n- 1){
                if (c ==mid- r|| c== mid+ r)
				 star = 1;
            } else if(r== n-1){
                if (c < n || c>=cols-n)
				 star = 1;
            } else if (r <2 * n- 1){
                int d = r -(n -1);
                if (c == d || c == cols - 1 - d) star = 1;
            } else if (r < rows - 1){
                int k = r - (2 * n -2);
                int outl = n-1 -k;
                int outr=cols - n + k;
                int inl= mid - (2 *k-1);
                int inr = mid + (2 *k- 1);
                if (c == outl || c == outr || c == inl || c == inr) star = 1;
            } else {
                if (c ==0 || c ==cols - 1) star = 1;
            }
            if (star) printf("*");
            else printf(" ");
        }
        printf("\n");
    }
    return 0;
}

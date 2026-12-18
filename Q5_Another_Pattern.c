#include <stdio.h>
#include <stdlib.h>
#include <math.h>

/*
   Double-pentagon pattern:
   N controls the number of points along each side (odd N >= 3).
   Two regular pentagon outlines are printed, one above the other,
   with their centers on the same vertical axis.
*/
#define PI 3.14159265358979323846
int main(void) {
    int n;
    printf("Enter an odd value of N (at least 3): ");
    if(scanf("%d",&n)!=1 || n<3 || n%2==0) { puts("N must be odd and at least 3."); return 1; }
    int w=4*n+5, h=6*n+8;
    char **g=malloc(h*sizeof(char *));
    if(!g) return 1;
    for(int y=0;y<h;y++) {
        g[y]=malloc(w);
        if(!g[y]) { for(int k=0;k<y;k++) free(g[k]); free(g); return 1; }
        for(int x=0;x<w;x++) g[y][x]=' ';
    }
    double cx=w/2.0, radius=n*1.15;
    for(int shape=0;shape<2;shape++) {
        double cy=(shape==0)?(n*1.5+1):(h-n*1.5-2);
        double vx[5],vy[5];
        for(int k=0;k<5;k++) {
            double a=-PI/2+2*PI*k/5;
            vx[k]=cx+radius*cos(a); vy[k]=cy+radius*sin(a);
        }
        for(int k=0;k<5;k++) {
            int q=(k+1)%5;
            for(int s=0;s<=n*8;s++) {
                double f=s/(double)(n*8);
                int x=(int)round(vx[k]+f*(vx[q]-vx[k]));
                int y=(int)round(vy[k]+f*(vy[q]-vy[k]));
                if(x>=0&&x<w&&y>=0&&y<h) g[y][x]='*';
            }
        }
    }
    for(int y=0;y<h;y++) { int last=w-1; while(last>=0&&g[y][last]==' ') last--;
        for(int x=0;x<=last;x++) putchar(g[y][x]); putchar('\n'); }
    for(int y=0;y<h;y++) free(g[y]); free(g);
    return 0;
}

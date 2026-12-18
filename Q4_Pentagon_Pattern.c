#include <stdio.h>
#include <stdlib.h>
#include <math.h>

/*
   Pentagon outline pattern:
   N is the number of points placed along each side (odd N >= 3).
   Five equal sides form a regular pentagon. The center is the average
   of the five vertices. A small grid is used to print the outline.
*/
#define PI 3.14159265358979323846
int main(void) {
    int n;
    printf("Enter an odd value of N (at least 3): ");
    if(scanf("%d",&n)!=1 || n<3 || n%2==0) { puts("N must be odd and at least 3."); return 1; }
    int width=4*n+5, height=3*n+5;
    char **grid=malloc(height*sizeof(char *));
    if(!grid) return 1;
    for(int y=0;y<height;y++) {
        grid[y]=malloc(width);
        if(!grid[y]) { for(int k=0;k<y;k++) free(grid[k]); free(grid); return 1; }
        for(int x=0;x<width;x++) grid[y][x]=' ';
    }
    double cx=width/2.0, cy=height/2.0, radius=(n*1.35);
    double vx[5],vy[5];
    for(int k=0;k<5;k++) {
        double a=-PI/2+2*PI*k/5;
        vx[k]=cx+radius*cos(a); vy[k]=cy+radius*sin(a);
    }
    for(int k=0;k<5;k++) {
        int next=(k+1)%5;
        for(int step=0;step<=n*8;step++) {
            double f=step/(double)(n*8);
            int x=(int)round(vx[k]+f*(vx[next]-vx[k]));
            int y=(int)round(vy[k]+f*(vy[next]-vy[k]));
            if(x>=0&&x<width&&y>=0&&y<height) grid[y][x]='*';
        }
    }
    for(int y=0;y<height;y++) { int last=width-1; while(last>=0&&grid[y][last]==' ') last--;
        for(int x=0;x<=last;x++) putchar(grid[y][x]); putchar('\n'); }
    for(int y=0;y<height;y++) free(grid[y]); free(grid);
    return 0;
}

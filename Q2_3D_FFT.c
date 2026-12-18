#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#define PI 3.14159265358979323846

/* One continuous data block with sheet and row pointer maps. */
typedef struct { float *data; float ***p; } Volume;
            Volume makeVolume(int n) {
                Volume v = {NULL, NULL};
                if (n > 0 && (size_t)n > (size_t)-1 / (size_t)n / (size_t)n / sizeof(float)) return v;
                v.data = calloc((size_t)n*n*n, sizeof(float));
                v.p = malloc(n * sizeof(float **));
                if (!v.data || !v.p) { free(v.data); free(v.p); v.data=NULL; v.p=NULL; return v; }
                for (int z=0; z<n; z++) {
                    v.p[z] = malloc(n * sizeof(float *));
                                            if (!v.p[z]) {
                                                for (int k=0;k<z;k++) free(v.p[k]);
                                                free(v.p); free(v.data); v.p=NULL; v.data=NULL; return v;
                                            }
                                            for (int y=0; y<n; y++) v.p[z][y] = v.data + (size_t)z*n*n + y*n;
                                        }
                                                return v;
                                }
                                void freeVolume(Volume v, int n) {
                                    if (v.p) { for (int z=0;z<n;z++) free(v.p[z]); free(v.p); }
                                    free(v.data);
                                }
                                
                                /* Iterative radix-2 Cooley-Tukey FFT; N must be a power of two. */
        void fft1D(float *re, float *im, int n) {
int j=0;
for (int i=1;i<n;i++) {
int bit=n/2;
while (j & bit) { j ^= bit; bit >>= 1; }
j ^= bit;
if (i<j) {
float t=re[i]; re[i]=re[j]; re[j]=t;
t=im[i]; im[i]=im[j]; im[j]=t;
}
}
for (int len=2;len<=n;len*=2) {
double angle=-2.0*PI/len, wr=cos(angle), wi=sin(angle);
for (int start=0;start<n;start+=len) {
double cr=1.0, ci=0.0;
for (int k=0;k<len/2;k++) {
            int a=start+k, b=a+len/2;
            double br=re[b]*cr-im[b]*ci, bi=re[b]*ci+im[b]*cr;
            double ar=re[a], ai=im[a];
                        re[a]=(float)(ar+br); im[a]=(float)(ai+bi);
                        re[b]=(float)(ar-br); im[b]=(float)(ai-bi);
                        double tr=cr*wr-ci*wi; ci=cr*wi+ci*wr; cr=tr;
                    }
                    }
                    if (len > n/2) break; /* avoid signed overflow on len *= 2 */
}
}
void fft2D(float **re, float **im, int n) {
float *r=malloc(n*sizeof(float)), *q=malloc(n*sizeof(float));
if (!r || !q) { free(r); free(q); fprintf(stderr,"FFT workspace allocation failed.\n"); exit(1); }
    for (int y=0;y<n;y++) fft1D(re[y],im[y],n);
    for (int x=0;x<n;x++) {
        for (int y=0;y<n;y++) { r[y]=re[y][x]; q[y]=im[y][x]; }
        fft1D(r,q,n);
        for (int y=0;y<n;y++) { re[y][x]=r[y]; im[y][x]=q[y]; }
    }
free(r); free(q);
}
int main(void) {
FILE *fp=fopen("grid3d.txt","r");
if (!fp) { puts("Cannot open grid3d.txt"); return 1; }
int n;
                        if (fscanf(fp,"%d",&n)!=1 || n<2) { puts("Invalid N."); fclose(fp); return 1; }
                        int t=n; while(t>1 && t%2==0) t/=2;
                        if(t!=1) { puts("This radix-2 FFT needs N to be a power of two."); fclose(fp); return 1; }
                        
                        Volume re=makeVolume(n), im=makeVolume(n), tr=makeVolume(n), ti=makeVolume(n);
                        if(!re.data || !im.data || !tr.data || !ti.data) {
                        puts("Memory allocation failed.");
                        freeVolume(re,n); freeVolume(im,n); freeVolume(tr,n); freeVolume(ti,n); fclose(fp); return 1;
                            }
                            for(int z=0;z<n;z++) for(int y=0;y<n;y++) for(int x=0;x<n;x++)
                                if(fscanf(fp,"%f",&re.p[z][y][x])!=1) {
                                    puts("Input file does not contain N cubed values.");
                                    fclose(fp); freeVolume(re,n); freeVolume(im,n); freeVolume(tr,n); freeVolume(ti,n); return 1;
                                }
                            fclose(fp);

    puts("Stage 1: 2D FFT on each XY sheet.");
    for(int z=0;z<n;z++) fft2D(re.p[z],im.p[z],n);

    puts("Stage 2: Transposing the volume.");
    for(int z=0;z<n;z++) for(int y=0;y<n;y++) for(int x=0;x<n;x++) {
        tr.p[z][y][x]=re.p[x][y][z];
        ti.p[z][y][x]=im.p[x][y][z];
    }

    /* Each fixed (y,x) now forms a line along z. Transform that third axis. */
puts("Stage 3: 1D FFT along the remaining axis.");
float *r=malloc(n*sizeof(float)), *q=malloc(n*sizeof(float));
if(!r || !q) { puts("Workspace allocation failed."); free(r); free(q);
freeVolume(re,n); freeVolume(im,n); freeVolume(tr,n); freeVolume(ti,n); return 1; }
for(int y=0;y<n;y++) for(int x=0;x<n;x++) {
for(int z=0;z<n;z++) { r[z]=tr.p[z][y][x]; q[z]=ti.p[z][y][x]; }
fft1D(r,q,n);
for(int z=0;z<n;z++) { tr.p[z][y][x]=r[z]; ti.p[z][y][x]=q[z]; }
}
free(r); free(q);

puts("\nMagnitude of final spectrum at z = 0:");
for(int y=0;y<n;y++) {
for(int x=0;x<n;x++) {
    double a=tr.p[0][y][x], b=ti.p[0][y][x];
    printf("%10.3f ",sqrt(a*a+b*b));
}
putchar('\n');
    }
    freeVolume(re,n); freeVolume(im,n); freeVolume(tr,n); freeVolume(ti,n);
    return 0;
}

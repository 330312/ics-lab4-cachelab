#include <stdio.h>
#include "cachelab.h"

int is_mul(int M,int N,int A[N][M],int B[M][N],int C[N][N]);

char mul_submit_desc[]="Multiply submission";
void mul_submit(int M,int N,int A[N][M],int B[M][N],int C[N][N])
{
    int ii,jj,kk,i,j,k;
    int a0,a1,a2,a3,a4,a5,a6,a7,s,t;

    if (M==32&&N==32)
    {
        for (ii=0;ii<N;ii+=8)
            for (jj=0;jj<N;jj+=8)
                for (kk=0;kk<M;kk+=8)
                    for (i=ii;i<ii+8;i++)
                    {
                        if (kk==0)
                            a0=a1=a2=a3=a4=a5=a6=a7=0;
                        else
                        {
                            a0=C[i][jj+0]; a1=C[i][jj+1]; a2=C[i][jj+2]; a3=C[i][jj+3];
                            a4=C[i][jj+4]; a5=C[i][jj+5]; a6=C[i][jj+6]; a7=C[i][jj+7];
                        }
                        for (k=kk;k<kk+8;k++)
                        {
                            s=A[i][k];
                            a0+=s*B[k][jj+0]; a1+=s*B[k][jj+1];
                            a2+=s*B[k][jj+2]; a3+=s*B[k][jj+3];
                            a4+=s*B[k][jj+4]; a5+=s*B[k][jj+5];
                            a6+=s*B[k][jj+6]; a7+=s*B[k][jj+7];
                        }
                        C[i][jj+0]=a0; C[i][jj+1]=a1; C[i][jj+2]=a2; C[i][jj+3]=a3;
                        C[i][jj+4]=a4; C[i][jj+5]=a5; C[i][jj+6]=a6; C[i][jj+7]=a7;
                    }
    }
    else
    {
        for (i=0;i<N;i++)
            for (j=0;j<N;j++)
            {
                t=0;
                for (k=0;k<M;k++)
                    t+=A[i][k]*B[k][j];
                C[i][j]=t;
            }
    }
}

char mul_desc[]="Simple i-j-k multiply";
void mul(int M,int N,int A[N][M],int B[M][N],int C[N][N])
{
    int i,j,k,tmp;

    for (i=0;i<N;i++)
        for (j=0;j<N;j++)
        {
            tmp=0;
            for (k=0;k<M;k++)
                tmp+=A[i][k]*B[k][j];
            C[i][j]=tmp;
        }
}

void registerFunctions()
{
    registerMulFunction(mul_submit,mul_submit_desc);
    registerMulFunction(mul,mul_desc);
}

int is_mul(int M,int N,int A[N][M],int B[M][N],int C[N][N])
{
    int i,j,k,num;

    for (i=0;i<N;i++)
        for (j=0;j<N;j++)
        {
            num=0;
            for (k=0;k<M;k++)
                num+=A[i][k]*B[k][j];
            if (num!=C[i][j]) return 0;
        }
    return 1;
}

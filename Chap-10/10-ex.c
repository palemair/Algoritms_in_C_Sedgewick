#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "utils.h"

/* 10. Comparer de manière empirique les 2 tris basiques pour un fichier aléatoire de 1000 clés sur 32 bits. */

#define BITS(v,p) ((v>>p) & ~(~0U<<1U))

void tri_echange(int *tab,int b,int l,int r)
{
    int i, j;
    int q;

    if(r>l && b>=0)
    {
     i = l; j = r;

     while(i!=j)
     {
         while((BITS(tab[i],b) ==0) && (i<j)) i++;
         while((BITS(tab[j],b) !=0) && (j>i)) j--;
         q = tab[i];
         tab[i] = tab[j];
         tab[j] = q;
     }

     if(BITS(tab[r],b) == 0) j++;

     tri_echange(tab,b-1,l,j-1);
     tri_echange(tab,b-1,j,r);
    }
}

void tri_direct(int *tab,int len)
{
    int i;
    const int bits = 256;
    unsigned int drapeau = 0xFF;
    unsigned int compteur[bits];
    int t[len+1];
    for(int u = 0; u<4;u++)
    {
        for(i=0;i<bits;i++) compteur[i] = 0;

        for(i=0;i<len;i++) compteur[(tab[i]&drapeau)>>u*8]++;
        
        for(i=1;i<bits;i++) compteur[i]+= compteur[i-1];

        for(i=len-1;i>=0;i--) t[compteur[(tab[i]&drapeau)>>u*8]--] = tab[i];
        
        for(i=1;i<len+1;i++) tab[i-1]=t[i];

        drapeau = drapeau << 8;
    }
}

int main()
{
    int x = 1000;
    int tb[x];
    int t2[x];
    puts("Tri d'un tableau d'entiers aléatoires :");
    printf("%-10s %15s %14s\n","N","Tri échange", "Tri direct");

    int *p = NULL;
    
    for(int u = 0; u<10;u++)
    {
        p = randtab(x);

        memcpy(tb,p,x*sizeof(int));
        memcpy(t2,p,x*sizeof(int));
        free(p);
        size_t length = sizeof tb / sizeof tb[0];

        printf("%-10d ",x);
        timer A = init_timer();
        tri_echange(tb,31,0,x-1);
        timer B = init_timer();

        timer C = init_timer();
        tri_direct(t2,length);
        timer D = init_timer();

        printf("%11.04f ms" , delta_t(A,B));
        printf("%12.04f ms\n", delta_t(C,D));
    }
}


 /* Resultats : 

Tri d'un tableau d'entiers aléatoires :
N             Tri échange     Tri direct
1000            0.1680 ms      0.0450 ms
1000            0.1640 ms      0.0420 ms
1000            0.1610 ms      0.0430 ms
1000            0.1680 ms      0.0420 ms
1000            0.1610 ms      0.0430 ms
1000            0.1610 ms      0.0430 ms
1000            0.1600 ms      0.0420 ms
1000            0.1670 ms      0.0420 ms
1000            0.1600 ms      0.0420 ms
1000            0.1600 ms      0.0420 ms
*/

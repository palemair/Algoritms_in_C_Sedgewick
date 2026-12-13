#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "utils.h"

/* 5. Quelle méthode basique risque d'être la plus efficace pour un fichier constitué de clés entièrement identiques. */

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
        /* printf("%3u | ", drapeau); */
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
    double numerateur, denominateur;

    for (int x = 5000; x<= 500000; x+= 25000)
    {
        int tb[x];
        int t2[x];
        int *p = randtab(x);
        memcpy(tb,p,x*sizeof(int));
        memcpy(t2,p,x*sizeof(int));
        free(p);
    size_t length = sizeof tb / sizeof tb[0];
    
    printf("%-8d ",x);
    timer A = init_timer();
    tri_echange(tb,31,0,x-1);
    timer B = init_timer();
    numerateur = delta_t(A,B);

    timer C = init_timer();
    tri_direct(t2,length);
    timer D = init_timer();
    denominateur = delta_t(C,D);

    printf("%10.04f " , numerateur/x);
    printf("%10.04f\n", denominateur/x);
    }
}

 /* Resultats : 

5000         0.2412     0.0534
30000        0.2722     0.0673
55000        0.3081     0.0706
80000        0.3120     0.0669
105000       0.2713     0.0499
130000       0.2381     0.0617
155000       0.2439     0.0495
180000       0.2359     0.0464
205000       0.2341     0.0462
230000       0.2338     0.0476
255000       0.2358     0.0507
280000       0.2365     0.0483
305000       0.2363     0.0470
330000       0.2369     0.0458
355000       0.2379     0.0452
380000       0.2391     0.0475
405000       0.2400     0.0474
430000       0.2413     0.0461
455000       0.2428     0.0460
480000       0.2417     0.0513
*/

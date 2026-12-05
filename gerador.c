#include <stdio.h>
#include <stdlib.h>
/* Gera comandos para a entrada padrao da central. */
int main(int argc,char **argv){int n=argc>1?atoi(argv[1]):20;if(n<1)return 1;for(int i=1;i<=n;i++)printf("1\n%d\nTitular ficticio %d\n%d\n",i,i,1+(i-1)%4);puts("11\nEquipe 01\n1\n11\nEquipe 02\n2\n11\nEquipe 03\n2");for(int i=1;i<=n&&i<=12;i++)printf("7\n%d\n%d\n",i,1+(i-1)%4);puts("7\n1\n9\n13\n13\n18\nEquipe 01\n13\n18\nEquipe 01\n13\n18\nEquipe 01\n13\n18\nEquipe 02\n13\n18\nEquipe 03\n5\n10\n20\n3\n0");return 0;}

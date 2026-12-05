#include "central.h"
static int altura(Instalacao *p){return p?p->altura:0;}
static void atualizar(Instalacao *p){int a=altura(p->esq),b=altura(p->dir);p->altura=1+(a>b?a:b);}
static int fb(Instalacao *p){return altura(p->esq)-altura(p->dir);}
static Instalacao *direita(Instalacao *p){Instalacao *q=p->esq;p->esq=q->dir;q->dir=p;atualizar(p);atualizar(q);return q;}
static Instalacao *esquerda(Instalacao *p){Instalacao *q=p->dir;p->dir=q->esq;q->esq=p;atualizar(p);atualizar(q);return q;}
static Instalacao *balancear(Instalacao *p){if(!p)return NULL;atualizar(p);if(fb(p)>1){if(fb(p->esq)<0)p->esq=esquerda(p->esq);return direita(p);}if(fb(p)<-1){if(fb(p->dir)>0)p->dir=direita(p->dir);return esquerda(p);}return p;}
Instalacao *buscar(Instalacao *r,int uc){while(r && r->uc!=uc)r=uc<r->uc?r->esq:r->dir;return r;}
Instalacao *inserir(Instalacao *r,Instalacao *p){if(!r)return p;if(p->uc<r->uc)r->esq=inserir(r->esq,p);else r->dir=inserir(r->dir,p);return balancear(r);}
/* Retira o menor no sem copiar seus dados. */
static Instalacao *retirar_menor(Instalacao *r,Instalacao **menor){if(!r->esq){*menor=r;return r->dir;}r->esq=retirar_menor(r->esq,menor);return balancear(r);}
Instalacao *remover(Instalacao *r,int uc){if(!r)return NULL;if(uc<r->uc)r->esq=remover(r->esq,uc);else if(uc>r->uc)r->dir=remover(r->dir,uc);else {Instalacao *e=r->esq,*d=r->dir;free(r);if(!d)return e;Instalacao *m;d=retirar_menor(d,&m);m->esq=e;m->dir=d;return balancear(m);}return balancear(r);}
void listar(Instalacao *r,int filtro,int *total){if(!r)return;listar(r->esq,filtro,total);if(filtro==0||(filtro==-1&&!r->energia)||filtro==r->tipo){printf("UC %d | %s | tipo %d | %s\n",r->uc,r->titular,r->tipo,r->energia?"Com energia":"Sem energia");++*total;}listar(r->dir,filtro,total);}
void liberar_arvore(Instalacao *r){if(r){liberar_arvore(r->esq);liberar_arvore(r->dir);free(r);}}

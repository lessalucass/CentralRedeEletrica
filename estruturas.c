#include "central.h"
static int antes(Chamado *a,Chamado *b){return a->urgencia<b->urgencia||(a->urgencia==b->urgencia&&a->ordem<b->ordem);}
static void trocar(Heap *h,size_t a,size_t b){Chamado *p=h->v[a];h->v[a]=h->v[b];h->v[b]=p;h->v[a]->indice=a;h->v[b]->indice=b;}
static void subir(Heap *h,size_t i){while(i>0 && antes(h->v[i],h->v[(i-1)/2])){size_t p=(i-1)/2;trocar(h,i,p);i=p;}}
static void descer(Heap *h,size_t i){while(2*i+1<h->n){size_t f=2*i+1;if(f+1<h->n&&antes(h->v[f+1],h->v[f]))f++;if(!antes(h->v[f],h->v[i]))break;trocar(h,i,f);i=f;}}
int heap_inserir(Heap *h,Chamado *c){if(h->n==h->cap){size_t cap=h->cap?h->cap*2:16;Chamado **v=realloc(h->v,cap*sizeof *v);if(!v)return 0;h->v=v;h->cap=cap;}c->indice=h->n;h->v[h->n++]=c;subir(h,c->indice);return 1;}
Chamado *heap_remover(Heap *h,size_t i){if(i>=h->n)return NULL;Chamado *c=h->v[i];--h->n;if(i<h->n){h->v[i]=h->v[h->n];h->v[i]->indice=i;if(i&&antes(h->v[i],h->v[(i-1)/2]))subir(h,i);else descer(h,i);}return c;}
void enfileirar(Fila *f,Equipe *e){e->fila=NULL;if(f->fim)f->fim->fila=e;else f->inicio=e;f->fim=e;}
Equipe *desenfileirar(Fila *f){Equipe *e=f->inicio;if(e){f->inicio=e->fila;if(!f->inicio)f->fim=NULL;e->fila=NULL;}return e;}
void historico_add(Historico *h,Chamado *c){c->ant=h->fim;c->prox=NULL;if(h->fim)h->fim->prox=c;else h->inicio=c;h->fim=c;}
void mostrar_chamado(Chamado *c){const char *s[]={"Aberto","Em atendimento","Concluido","Cancelado"};printf("UC %d | tipo %d | urgencia %d | %s | equipe: %s\n",c->uc,c->tipo,c->urgencia,s[c->status],c->equipe[0]?c->equipe:"-");}
void navegar(Historico *h){Chamado *p=h->inicio;if(!p){puts("Historico vazio.");return;}char op[20];int pagina=1;for(;;){printf("Pagina %d\n",pagina);Chamado *q=p;for(int i=0;i<5&&q;i++,q=q->prox)mostrar_chamado(q);printf("n=avancar, a=voltar, s=sair: ");if(!fgets(op,sizeof op,stdin)||op[0]=='s')return;if(op[0]=='n'&&q){p=q;pagina++;}else if(op[0]=='a'&&p->ant){for(int i=0;i<5&&p->ant;i++)p=p->ant;pagina--;}}}
void consultar_historico(Historico *h,int filtro,int valor,const char *nome){int n=0;for(Chamado *c=h->inicio;c;c=c->prox){if((filtro==1&&c->status==2&&!strcmp(c->equipe,nome))||(filtro==2&&c->uc==valor)||(filtro==3&&c->status==3)||(filtro==4&&c->tipo==valor)){mostrar_chamado(c);n++;}}printf("Total: %d\n",n);}
void liberar_historico(Historico *h){while(h->inicio){Chamado *c=h->inicio;h->inicio=c->prox;free(c);}}

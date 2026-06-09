#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>

#define W 60
#define H 25
#define MAX 100

typedef enum  { LINE, RECT, TRI, CIRC } Type;
typedef struct{ int id; bool on; Type t; int x[3],y[3],r; } Shape;

Shape S[MAX]; int cnt=0, nid=1;

/* ── Utilities ─────────────────────────────────────────── */
void  flush(){ int c; while((c=getchar())!='\n'&&c!=EOF); }
Shape *find(int id){ for(int i=0;i<cnt;i++) if(S[i].id==id&&S[i].on) return &S[i]; return NULL; }

/* ── Drawing ───────────────────────────────────────────── */
void px(char c[H][W],int x,int y){ if(x>=0&&x<W&&y>=0&&y<H) c[y][x]='*'; }

void drawline(char c[H][W],int x0,int y0,int x1,int y1){
    int dx=abs(x1-x0),dy=abs(y1-y0),sx=x0<x1?1:-1,sy=y0<y1?1:-1,e=dx-dy;
    for(;;){ px(c,x0,y0); if(x0==x1&&y0==y1) break;
        int e2=2*e;
        if     (e2>-dy){ e-=dy; x0+=sx; }
        else if(e2< dx){ e+=dx; y0+=sy; }
    }
}

void drawrect(char c[H][W],int x,int y,int w,int h){
    drawline(c,x,y,x+w-1,y);    drawline(c,x,y+h-1,x+w-1,y+h-1);
    drawline(c,x,y,x,y+h-1);    drawline(c,x+w-1,y,x+w-1,y+h-1);
}

void drawtri(char c[H][W],int*x,int*y){
    drawline(c,x[0],y[0],x[1],y[1]);
    drawline(c,x[1],y[1],x[2],y[2]);
    drawline(c,x[2],y[2],x[0],y[0]);
}

void drawcirc(char c[H][W],int xc,int yc,int r){
    int x=0,y=r,d=3-2*r;
    while(y>=x){
        px(c,xc+x,yc+y); px(c,xc-x,yc+y); px(c,xc+x,yc-y); px(c,xc-x,yc-y);
        px(c,xc+y,yc+x); px(c,xc-y,yc+x); px(c,xc+y,yc-x); px(c,xc-y,yc-x);
        if(d>0){y--;d+=4*(x-y)+10;}else d+=4*x+6; x++;
    }
}

/* ── Display ───────────────────────────────────────────── */
void display(){
    char c[H][W];
    for(int i=0;i<H;i++) for(int j=0;j<W;j++) c[i][j]='_';
    for(int i=0;i<cnt;i++){
        if(!S[i].on) continue;
        Shape s=S[i];
        if     (s.t==LINE) drawline(c,s.x[0],s.y[0],s.x[1],s.y[1]);
        else if(s.t==RECT) drawrect(c,s.x[0],s.y[0],s.x[1],s.y[1]);
        else if(s.t==TRI)  drawtri (c,s.x,s.y);
        else               drawcirc(c,s.x[0],s.y[0],s.r);
    }
    putchar('\n');
    for(int i=0;i<H;i++){ printf("%2d|",i); for(int j=0;j<W;j++) putchar(c[i][j]); puts("|"); }
    for(int j=0;j<W+3;j++) putchar('=');
    putchar('\n');
}

/* ── List shapes ───────────────────────────────────────── */
void list_shapes(){
    const char *nm[]={"LINE","RECT","TRIANGLE","CIRCLE"};
    puts("\n ID  Type       Parameters");
    puts(" --  ----       ----------");
    int found=0;
    for(int i=0;i<cnt;i++){
        Shape *s=&S[i]; if(!s->on) continue; found++;
        printf(" %-4d%-11s",s->id,nm[s->t]);
        if(s->t==CIRC) printf("center=(%d,%d) r=%d\n",s->x[0],s->y[0],s->r);
        else if(s->t==TRI) printf("(%d,%d) (%d,%d) (%d,%d)\n",s->x[0],s->y[0],s->x[1],s->y[1],s->x[2],s->y[2]);
        else printf("(%d,%d) -> (%d,%d)\n",s->x[0],s->y[0],s->x[1],s->y[1]);
    }
    if(!found) puts(" (none)");
}

/* ── Read params into a shape by type ─────────────────── */
void read_params(Shape *s){
    if(s->t==LINE||s->t==RECT){
        const char *p=(s->t==LINE)?"x1 y1 x2 y2: ":"x y width height: ";
        printf("  %s",p); scanf("%d%d%d%d",&s->x[0],&s->y[0],&s->x[1],&s->y[1]);
    } else if(s->t==TRI){
        printf("  x1 y1 x2 y2 x3 y3: ");
        scanf("%d%d%d%d%d%d",&s->x[0],&s->y[0],&s->x[1],&s->y[1],&s->x[2],&s->y[2]);
    } else {
        printf("  xc yc radius: "); scanf("%d%d%d",&s->x[0],&s->y[0],&s->r);
    }
    flush();
}

/* ── Add ───────────────────────────────────────────────── */
void add_shape(){
    if(cnt>=MAX){ puts("  [!] Limit reached."); return; }
    int t;
    puts("  1=Line  2=Rect  3=Triangle  4=Circle");
    printf("  Type: "); scanf("%d",&t); flush();
    if(t<1||t>4){ puts("  [!] Invalid type."); return; }
    Shape s={nid++,true,(Type)(t-1),{0,0,0},{0,0,0},0};
    read_params(&s);
    S[cnt++]=s;
    printf("  [OK] Added — ID = %d\n",s.id);
}

/* ── Delete ────────────────────────────────────────────── */
void del_shape(){
    int id; printf("  ID to delete: "); scanf("%d",&id); flush();
    Shape *s=find(id);
    if(s){s->on=false;printf("  [OK] Deleted ID %d\n",id);}
    else puts("  [!] Not found.");
}

/* ── Modify ────────────────────────────────────────────── */
void mod_shape(){
    list_shapes();
    int id; printf("  ID to modify: "); scanf("%d",&id); flush();
    Shape *s=find(id);
    if(!s){puts("  [!] Not found.");return;}
    printf("  Editing ID %d — enter new values:\n",id);
    read_params(s);
    puts("  [OK] Updated.");
}

/* ── Main ──────────────────────────────────────────────── */
int main(){
    puts("=== 2D Graphics Editor  (60 x 25 canvas) ===");
    int ch;
    do{
        puts("\n 1.Add  2.Delete  3.Modify  4.Display  5.List  0.Exit");
        printf(" Choice: "); if(scanf("%d",&ch)!=1){flush();ch=-1;}else flush();
        switch(ch){
            case 1: add_shape();  break;
            case 2: del_shape();  break;
            case 3: mod_shape();  break;
            case 4: display();    break;
            case 5: list_shapes();break;
            case 0: puts("Bye!"); break;
            default:puts("  [!] Invalid.");
        }
    }while(ch!=0);
    return 0;
}

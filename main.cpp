#include <iostream>
#include <string>
#include <sstream>
#include <cassert>
using namespace std;
struct Lokasi { int id; string nama, jenis; int lane, hp; };
struct Graph { Lokasi vertex[5]; bool edge[5][5]{}; };
struct Minion { int id, lane, damage, posisi; };
struct NodeMinion { Minion info; NodeMinion* next; };
struct Queue { NodeMinion *front=nullptr, *rear=nullptr; };
struct GameState { Graph map; Queue antrean[3]; Minion aktif[3]{}; bool adaAktif[3]{}; bool menang=false; int nextId=1; };
const string LANES[3]={"Top", "Mid", "Bottom"};
void createGraph(Graph& g) { g=Graph{}; }
void addVertex(Graph& g, Lokasi v) { g.vertex[v.id]=v; }
void addEdge(Graph& g,int a,int b) { g.edge[a][b]=true; }
bool isAdjacent(const Graph& g,int a,int b) { return a>=0 && a<5 && b>=0 && b<5 && g.edge[a][b]; }
void updateHP(Graph& g,int id,int damage) { int& hp=g.vertex[id].hp; hp=damage>=hp?0:hp-damage; }
void printGraph(const Graph& g) { for(int i=0;i<5;i++){cout<<g.vertex[i].nama<<" (HP "<<g.vertex[i].hp<<") -> "; for(int j=0;j<5;j++)if(g.edge[i][j])cout<<g.vertex[j].nama<<" ";cout<<'\n';} }
void createQueue(Queue& q) { q.front=q.rear=nullptr; }
bool isEmpty(const Queue& q) { return q.front==nullptr; }
void enqueue(Queue& q,Minion m) { auto* n=new NodeMinion{m,nullptr}; if(isEmpty(q))q.front=n;else q.rear->next=n;q.rear=n; }
bool dequeue(Queue& q,Minion& m) { if(isEmpty(q))return false; auto* n=q.front;m=n->info;q.front=n->next; if(!q.front)q.rear=nullptr;delete n;return true; }
void printQueue(const Queue& q) { if(isEmpty(q))cout<<"Kosong";for(auto* n=q.front;n;n=n->next)cout<<"M"<<n->info.id<<"(DMG "<<n->info.damage<<") ";cout<<'\n'; }
void init(GameState& s) { createGraph(s.map);addVertex(s.map,{0,"B0","Base sendiri",0,200});addVertex(s.map,{4,"B1","Base lawan",0,200});for(int i=0;i<3;i++){addVertex(s.map,{i+1,"T"+to_string(i+1)+" "+LANES[i],"Turret",i+1,100});addEdge(s.map,0,i+1);addEdge(s.map,i+1,4);createQueue(s.antrean[i]);} }
bool validLane(int l){return l>=1&&l<=3;}
bool addMinion(GameState& s,int lane,int damage){if(s.menang||!validLane(lane)||damage<=0)return false;enqueue(s.antrean[lane-1],{s.nextId++,lane,damage,-1});return true;}
bool spawnMinion(GameState& s,int lane){if(s.menang||!validLane(lane))return false;int i=lane-1;if(s.adaAktif[i]||!dequeue(s.antrean[i],s.aktif[i]))return false;s.aktif[i].posisi=0;s.adaAktif[i]=true;return true;}
bool moveMinion(GameState& s,int lane){if(s.menang||!validLane(lane))return false;int i=lane-1;if(!s.adaAktif[i])return false;int p=s.aktif[i].posisi;if(p==4||(p==lane&&s.map.vertex[p].hp>0))return false;int target=p==0?lane:4;if(!isAdjacent(s.map,p,target))return false;s.aktif[i].posisi=target;return true;}
bool checkVictory(GameState& s){s.menang=s.map.vertex[4].hp==0;return s.menang;}
bool attackTarget(GameState& s,int lane){if(s.menang||!validLane(lane))return false;int i=lane-1;if(!s.adaAktif[i])return false;int p=s.aktif[i].posisi;if((p!=lane&&p!=4)||s.map.vertex[p].hp<=0)return false;updateHP(s.map,p,s.aktif[i].damage);checkVictory(s);return true;}
void status(const GameState& s){printGraph(s.map);for(int i=0;i<3;i++){cout<<LANES[i]<<": ";if(s.adaAktif[i])cout<<"M"<<s.aktif[i].id<<" @ "<<s.map.vertex[s.aktif[i].posisi].nama;else cout<<"Tidak ada minion aktif";cout<<'\n';}cout<<(s.menang?"MENANG":"Berlangsung")<<'\n';}
void cleanup(GameState& s){Minion m;for(int i=0;i<3;i++){while(dequeue(s.antrean[i],m)){}s.adaAktif[i]=false;}}
bool readInt(const string& prompt,int& n){cout<<prompt;string line;if(!getline(cin,line))return false;istringstream ss(line);char extra;return (ss>>n)&&!(ss>>extra);}
int selfTest(){GameState s;init(s);int n=0;auto test=[&](bool ok,const string& name){cout<<(ok?"PASS ":"FAIL ")<<name<<'\n';if(ok)n++;};test(!spawnMinion(s,1),"Spawn kosong ditolak");test(addMinion(s,1,50)&&addMinion(s,1,75)&&spawnMinion(s,1)&&s.aktif[0].id==1&&s.antrean[0].front->info.id==2,"FIFO");test(!spawnMinion(s,1)&&s.antrean[0].front->info.id==2,"Slot aktif menolak spawn");test(!attackTarget(s,1),"Serang B0 ditolak");test(moveMinion(s,1)&&s.aktif[0].posisi==1,"Perpindahan sesuai edge");test(!moveMinion(s,1),"Turret aktif menghalangi");test(attackTarget(s,1)&&s.map.vertex[1].hp==50,"HP turret berkurang");test(attackTarget(s,1)&&s.map.vertex[1].hp==0&&moveMinion(s,1)&&s.aktif[0].posisi==4,"Turret hancur, akses B1");test(addMinion(s,2,150)&&spawnMinion(s,2)&&moveMinion(s,2)&&attackTarget(s,2)&&s.map.vertex[2].hp==0&&s.antrean[1].rear==nullptr,"Overkill dan rear kosong");test(!addMinion(s,4,50)&&!addMinion(s,3,0),"Validasi input domain");test(moveMinion(s,2)&&attackTarget(s,2)&&attackTarget(s,1)&&s.menang&&s.map.vertex[4].hp==0,"Base bersama dan kemenangan");test(!moveMinion(s,2)&&!addMinion(s,3,50)&&!attackTarget(s,1),"Aksi setelah menang ditolak");cleanup(s);cout<<n<<"/12 lulus\n";return n==12?0:1;}
int main(int argc,char** argv){if(argc>1&&string(argv[1])=="--test")return selfTest();GameState s;init(s);while(!s.menang){cout<<"\n=== MOBILE LEGENDS: LANE SIMULATOR ===\n1. Peta dan status turret\n2. Tambahkan minion\n3. Antrean minion\n4. Spawn minion\n5. Gerakkan minion\n6. Serang target\n7. Status pertandingan\n0. Keluar\n";int c,l,d;if(!readInt("Pilihan: ",c)){if(cin.eof())break;cout<<"Input tidak valid\n";continue;}if(c==0)break;if(c==1){printGraph(s.map);continue;}if(c==7){status(s);continue;}if(c<2||c>6){cout<<"Pilihan tidak valid\n";continue;}if(!readInt("Lane (1 Top, 2 Mid, 3 Bottom): ",l)||!validLane(l)){cout<<"Lane tidak valid\n";continue;}bool ok=false;if(c==2){if(!readInt("Damage: ",d)){cout<<"Damage tidak valid\n";continue;}ok=addMinion(s,l,d);}if(c==3){printQueue(s.antrean[l-1]);continue;}if(c==4)ok=spawnMinion(s,l);if(c==5)ok=moveMinion(s,l);if(c==6)ok=attackTarget(s,l);cout<<(ok?"Aksi berhasil":"Aksi ditolak")<<'\n';if(ok)status(s);}if(s.menang)cout<<"Base lawan hancur. Kemenangan!\n";cleanup(s);}

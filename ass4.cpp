
#include <iostream>
#include <string>
#include <ctime>
#include <iomanip>
#include <climits>
using namespace std;

const string STUDENT="Abdul Rehman Awan";
const string ROLL="F24-0651";
const int RR=51, T=5, U=1;
const int M=11+(RR%5);
const int V=7;

void banner(){
    time_t now=time(0);
    tm*lt=localtime(&now);

    cout<<"\n========================================================\n"
        <<"             DATA STRUCTURES AND ALGORITHMS\n"
        <<"                    ASSIGNMENT 4\n"
        <<"Student Name : "<<STUDENT<<"\nRoll Number  : "<<ROLL
        <<"\nDate         : "<<put_time(lt,"%d-%m-%Y")
        <<"\nTime         : "<<put_time(lt,"%H:%M:%S")
        <<"\n========================================================\n";
}

int hashIndex(const string&s){
    int sum=0;
    for(char c:s)sum+=(unsigned char)c;
    return (sum+RR)%M;
}

// Hashing using separate chaining
struct HNode{
    string key;
    HNode*next;
    HNode(string s):key(s),next(NULL){}
};

class ChainTable{
    HNode*table[M];
public:
    ChainTable(){
        for(int i=0;i<M;i++)table[i]=NULL;
    }

    ~ChainTable(){
        for(int i=0;i<M;i++)
            while(table[i]){
                HNode*p=table[i];
                table[i]=p->next;
                delete p;
            }
    }

    void insert(string s){
        int h=hashIndex(s);
        HNode*n=new HNode(s);

        if(!table[h])table[h]=n;
        else{
            HNode*p=table[h];
            while(p->next)p=p->next;
            p->next=n;
        }
    }

    bool search(string s){
        for(HNode*p=table[hashIndex(s)];p;p=p->next)
            if(p->key==s)return true;
        return false;
    }

    bool remove(string s){
        int h=hashIndex(s);
        HNode*p=table[h],*prev=NULL;

        while(p){
            if(p->key==s){
                if(prev)prev->next=p->next;
                else table[h]=p->next;
                delete p;
                return true;
            }
            prev=p;
            p=p->next;
        }
        return false;
    }

    void display(){
        for(int i=0;i<M;i++){
            cout<<i<<": ";
            if(!table[i])cout<<"--";

            for(HNode*p=table[i];p;p=p->next)
                cout<<p->key<<(p->next?" -> ":"");

            cout<<"\n";
        }
    }
};

// Hashing using linear probing
class LinearTable{
    string slots[M];
    bool used[M];

public:
    int collisions;

    LinearTable():collisions(0){
        for(int i=0;i<M;i++)used[i]=false;
    }

    bool insert(string s){
        int h=hashIndex(s);

        for(int step=0;step<M;step++){
            int at=(h+step)%M;

            if(!used[at]){
                slots[at]=s;
                used[at]=true;
                return true;
            }

            collisions++;
        }
        return false;
    }

    void display(){
        for(int i=0;i<M;i++)
            cout<<i<<": "<<(used[i]?slots[i]:"[empty]")<<"\n";
    }
};

// Binary Search Tree
struct BNode{
    int key;
    BNode*left,*right;

    BNode(int k):key(k),left(NULL),right(NULL){}
};

class BST{
    BNode*root;

    BNode*add(BNode*n,int k){
        if(!n)return new BNode(k);

        if(k<n->key)n->left=add(n->left,k);
        else if(k>n->key)n->right=add(n->right,k);

        return n;
    }

    void in(BNode*n){
        if(n){
            in(n->left);
            cout<<n->key<<" ";
            in(n->right);
        }
    }

    void pre(BNode*n){
        if(n){
            cout<<n->key<<" ";
            pre(n->left);
            pre(n->right);
        }
    }

    void post(BNode*n){
        if(n){
            post(n->left);
            post(n->right);
            cout<<n->key<<" ";
        }
    }

    int height(BNode*n){
        if(!n)return -1;

        int a=height(n->left);
        int b=height(n->right);

        return 1+(a>b?a:b);
    }

    BNode*minimum(BNode*n){
        while(n&&n->left)n=n->left;
        return n;
    }

    BNode*erase(BNode*n,int k){
        if(!n)return NULL;

        if(k<n->key)n->left=erase(n->left,k);
        else if(k>n->key)n->right=erase(n->right,k);
        else{
            if(!n->left){
                BNode*t=n->right;
                delete n;
                return t;
            }

            if(!n->right){
                BNode*t=n->left;
                delete n;
                return t;
            }

            BNode*s=minimum(n->right);
            n->key=s->key;
            n->right=erase(n->right,s->key);
        }
        return n;
    }

    void structure(BNode*n,string prefix,bool left){
        if(!n)return;

        cout<<prefix<<(left?"|-- ":"`-- ")<<n->key<<"\n";

        structure(n->left,prefix+(left?"|   ":"    "),true);
        structure(n->right,prefix+(left?"|   ":"    "),false);
    }

    void clear(BNode*n){
        if(n){
            clear(n->left);
            clear(n->right);
            delete n;
        }
    }

public:
    BST():root(NULL){}
    ~BST(){clear(root);}

    void insert(int k){root=add(root,k);}

    bool search(int k){
        BNode*p=root;
        while(p){
            if(p->key==k)return true;
            p=k<p->key?p->left:p->right;
        }
        return false;
    }

    void traversals(){
        cout<<"Inorder: ";
        in(root);

        cout<<"\nPreorder: ";
        pre(root);

        cout<<"\nPostorder: ";
        post(root);

        cout<<"\n";
    }

    int getHeight(){return height(root);}

    int min(){
        BNode*p=minimum(root);
        return p?p->key:-1;
    }

    int max(){
        BNode*p=root;
        if(!p)return -1;
        while(p->right)p=p->right;
        return p->key;
    }

    void eraseRoot(int k){root=erase(root,k);}

    void show(){
        if(!root)cout<<"(empty)\n";
        else structure(root,"",false);
    }
};

// Graph representation
struct Edge{
    int to,weight;
};

struct Adj{
    Edge e[7];
    int count;
    Adj():count(0){}
};

const string places[V]={
    "University of Haripur",
    "Haripur District Hospital",
    "Haripur Main Bazaar",
    "Khalabat Township",
    "Haripur Bus Stand",
    "Tarbela Dam Viewpoint",
    "Khanpur Dam"
};

Adj graph[V];

void addEdge(int a,int b,int w){
    graph[a].e[graph[a].count++]={b,w};
    graph[b].e[graph[b].count++]={a,w};
}

void sortNeighbours(){
    for(int v=0;v<V;v++)
        for(int i=0;i<graph[v].count;i++)
            for(int j=i+1;j<graph[v].count;j++)
                if(places[graph[v].e[i].to]>
                   places[graph[v].e[j].to]){
                    Edge t=graph[v].e[i];
                    graph[v].e[i]=graph[v].e[j];
                    graph[v].e[j]=t;
                }
}

void showGraph(){
    for(int v=0;v<V;v++){
        cout<<v<<" "<<places[v]<<": ";

        for(int i=0;i<graph[v].count;i++)
            cout<<graph[v].e[i].to
                <<"("<<places[graph[v].e[i].to]
                <<", "<<graph[v].e[i].weight<<" km) ";

        cout<<"\n";
    }
}

void bfs(int start){
    bool seen[V]={false};
    int q[V],f=0,r=0;

    q[r++]=start;
    seen[start]=true;

    cout<<"BFS: ";

    while(f<r){
        int v=q[f++];
        cout<<v<<" ";

        for(int i=0;i<graph[v].count;i++){
            int u=graph[v].e[i].to;

            if(!seen[u]){
                seen[u]=true;
                q[r++]=u;
            }
        }
    }
    cout<<"\n";
}

void dfsVisit(int v,bool seen[]){
    seen[v]=true;
    cout<<v<<" ";

    for(int i=0;i<graph[v].count;i++){
        int u=graph[v].e[i].to;
        if(!seen[u])dfsVisit(u,seen);
    }
}

void dfs(int start){
    bool seen[V]={false};
    cout<<"DFS: ";
    dfsVisit(start,seen);
    cout<<"\n";
}

// Own Binary Min Heap
struct HeapItem{
    int dist,vertex;
};

class MinHeap{
    HeapItem a[200];
    int n;

    bool lessItem(HeapItem x,HeapItem y){
        return x.dist<y.dist ||
              (x.dist==y.dist && x.vertex<y.vertex);
    }

    void swapItem(int i,int j){
        HeapItem t=a[i];
        a[i]=a[j];
        a[j]=t;
    }

public:
    MinHeap():n(0){}

    bool empty(){return n==0;}

    void insert(HeapItem x){
        if(n>=200)return;

        a[n]=x;
        int i=n++;

        while(i>0){
            int p=(i-1)/2;
            if(!lessItem(a[i],a[p]))break;

            swapItem(i,p);
            i=p;
        }
    }

    HeapItem extractMin(){
        HeapItem result=a[0];
        a[0]=a[--n];

        int i=0;

        while(true){
            int l=2*i+1;
            int r=2*i+2;
            int s=i;

            if(l<n&&lessItem(a[l],a[s]))s=l;
            if(r<n&&lessItem(a[r],a[s]))s=r;

            if(s==i)break;

            swapItem(i,s);
            i=s;
        }

        return result;
    }

    void display(){
        cout<<"Heap array: ";
        for(int i=0;i<n;i++)
            cout<<"("<<a[i].dist<<","<<a[i].vertex<<") ";
        cout<<"\n";
    }
};

// Dijkstra algorithm
void dijkstra(int start,int dest){
    int dist[V],prev[V];
    bool done[V]={false};

    for(int i=0;i<V;i++){
        dist[i]=INT_MAX;
        prev[i]=-1;
    }

    MinHeap h;
    dist[start]=0;
    h.insert({0,start});

    int ops=0;

    while(!h.empty()){
        HeapItem cur=h.extractMin();

        if(ops<5){
            cout<<"Heap operation "<<++ops<<": extractMin\n";
            h.display();
        }

        int v=cur.vertex;

        if(cur.dist>dist[v]||done[v])continue;
        done[v]=true;

        for(int i=0;i<graph[v].count;i++){
            Edge e=graph[v].e[i];

            if(!done[e.to] &&
               dist[v]!=INT_MAX &&
               dist[v]+e.weight<dist[e.to]){

                dist[e.to]=dist[v]+e.weight;
                prev[e.to]=v;

                h.insert({dist[e.to],e.to});

                if(ops<5){
                    cout<<"Heap operation "<<++ops
                        <<": insert ("<<dist[e.to]
                        <<","<<e.to<<")\n";
                    h.display();
                }
            }
        }
    }

    cout<<"Shortest distances from "<<start<<":\n";

    for(int i=0;i<V;i++)
        cout<<i<<" "<<places[i]<<": "
            <<(dist[i]==INT_MAX?-1:dist[i])<<" km\n";

    cout<<"Path to destination "<<dest<<": ";

    if(dist[dest]==INT_MAX){
        cout<<"unreachable\n";
        return;
    }

    int path[V],n=0;

    for(int v=dest;v!=-1;v=prev[v])
        path[n++]=v;

    for(int i=n-1;i>=0;i--)
        cout<<path[i]<<(i?" -> ":"");

    cout<<"\nTotal distance: "<<dist[dest]<<" km\n";
}

// Topological sorting
const int C=6;

const string courses[C]={
    "Programming Fundamentals",
    "Object Oriented Programming",
    "Data Structures",
    "Algorithms",
    "Database Systems",
    "Software Engineering"
};

bool dep[C][C]={false};

void topo(){
    int indeg[C]={0};

    for(int i=0;i<C;i++)
        for(int j=0;j<C;j++)
            if(dep[i][j])indeg[j]++;

    int q[C],f=0,r=0;

    for(int i=0;i<C;i++)
        if(indeg[i]==0)q[r++]=i;

    int processed=0;

    cout<<"Topological order: ";

    while(f<r){
        int v=q[f++];
        cout<<courses[v]<<" | ";
        processed++;

        for(int j=0;j<C;j++)
            if(dep[v][j]&&--indeg[j]==0)
                q[r++]=j;
    }

    if(processed<C)
        cout<<"\nCycle detected: no valid topological ordering.";
    else
        cout<<"\nValid topological ordering exists.";

    cout<<" (processed "<<processed<<" of "<<C<<")\n";
}

int main(){
    banner();

    cout<<"Personalized values: RR=51, T=5, U=1\n";
    cout<<"Hash size M=11+(51 mod 5)="<<M
        <<"\nBST key formula: (51+13*i) mod 100\n";
    cout<<"Graph start=2, destination=5\n";

    // PART 1: HASHING
    cout<<"\n--- PART 1: HASH TABLE ---\n";

    string keys[10]={
        "Home of Abdul Rehman Awan",
        "University of Haripur",
        "Haripur District Hospital",
        "Haripur Main Bazaar",
        "Haripur Public Library",
        "Haripur Bus Stand",
        "Khalabat Township",
        "Tarbela Dam Viewpoint",
        "Khanpur Dam",
        "Haripur Sports Complex"
    };

    ChainTable chain;
    LinearTable linear;

    cout<<"Hash indices and chaining insertion:\n";

    for(int i=0;i<10;i++){
        cout<<keys[i]<<" -> "<<hashIndex(keys[i])<<"\n";
        chain.insert(keys[i]);
        linear.insert(keys[i]);
    }

    cout<<"Separate chaining table:\n";
    chain.display();

    cout<<"Existing search: "
        <<(chain.search(keys[0])?"found":"not found")<<"\n";

    cout<<"Missing search: "
        <<(chain.search("Nonexistent Place")?"found":"not found")<<"\n";

    cout<<"Delete "<<keys[1]<<": "
        <<(chain.remove(keys[1])?"deleted":"not found")<<"\n";

    chain.display();

    cout<<"Load factor after deletion: 9/"<<M
        <<" = "<<(9.0/M)<<"\n";

    cout<<"Linear probing table:\n";
    linear.display();

    cout<<"Insertion collisions: "<<linear.collisions<<"\n";

    // PART 2: BST
    cout<<"\n--- PART 2: BINARY SEARCH TREE ---\n";

    BST tree;
    int rootKey=-1;

    cout<<"Generated keys: ";

    for(int i=0;i<10;i++){
        int k=(RR+13*i)%100;
        cout<<k<<" ";

        if(i==0)rootKey=k;

        tree.insert(k);
    }

    cout<<"\nBST structure before root deletion:\n";
    tree.show();
    tree.traversals();

    cout<<"Height (edges): "<<tree.getHeight()<<"\n";
    cout<<"Smallest: "<<tree.min()<<"\n";
    cout<<"Largest: "<<tree.max()<<"\n";

    int searchKey=(RR+13*5)%100;

    cout<<"Search key_5="<<searchKey<<": "
        <<(tree.search(searchKey)?"found":"not found")<<"\n";

    cout<<"Delete root key_0="<<rootKey<<"\n";
    tree.eraseRoot(rootKey);

    tree.show();

    cout<<"Updated inorder:\n";
    tree.traversals();

    // PART 3: GRAPH
    cout<<"\n--- PART 3: GRAPH, BFS AND DFS ---\n";

    addEdge(0,1,3);
    addEdge(0,2,2);
    addEdge(1,2,4);
    addEdge(1,3,7);
    addEdge(2,3,5);
    addEdge(2,4,3);
    addEdge(3,4,4);
    addEdge(3,5,9);
    addEdge(4,5,6);
    addEdge(5,6,8);
    addEdge(4,6,10);

    sortNeighbours();

    for(int i=0;i<V;i++)
        cout<<i<<" = "<<places[i]<<"\n";

    showGraph();

    bfs(2);
    dfs(2);

    // PART 4: DIJKSTRA
    cout<<"\n--- PART 4: DIJKSTRA WITH OWN MIN-HEAP ---\n";

    dijkstra(2,5);

    // PART 5: TOPOLOGICAL SORT
    cout<<"\n--- PART 5: TOPOLOGICAL SORT AND CYCLE DETECTION ---\n";

    dep[0][1]=true;
    dep[0][2]=true;
    dep[1][3]=true;
    dep[2][3]=true;
    dep[2][4]=true;
    dep[3][5]=true;
    dep[4][5]=true;

    cout<<"Initial dependency graph:\n";
    topo();

    cout<<"Add reverse edge: Object Oriented Programming -> Programming Fundamentals\n";

    dep[1][0]=true;
    topo();

    cout<<"\nNote: Replace sample road distances with verified Google Maps driving distances and capture original evidence.\n";

    return 0;
}

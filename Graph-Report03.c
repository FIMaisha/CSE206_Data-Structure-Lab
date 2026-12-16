#include<stdio.h>
#define MAX 100

int graph[MAX][MAX];
int visited[MAX];
int parent[MAX];
int level[MAX];
int discover[MAX];
int finish[MAX];
int edgeU[MAX*MAX];
int edgeV[MAX*MAX];

int vertex, edge;
int timer;
int treeCount=0;

void initializeGraph()
{
    for(int i=1;i<=vertex;i++)
    {
        for(int j=1;j<=vertex;j++)
        {
            graph[i][j]=0;
        }
    }
}
void resetvisit()
{
    for(int i=1;i<=vertex;i++)
    {
        visited[i]=0;
        parent[i]=-1;
        level[i]=0;
        discover[i]=0;
        finish[i]=0;
    }
}
void addEdge(int source,int destination)
{
    graph[source][destination]=1;  //directed graph
}
void dfs(int current,int par,int lev)
{
    visited[current]=1;
    parent[current]=par;
    level[current]=lev;

    timer++;
    discover[current]=timer;
    printf("%d ",current);

    for(int child=1;child<=vertex;child++)
    {
        if(graph[current][child]==1&&visited[child]==0)
        {
            dfs(child,current,lev+1);
        }
    }
    timer++;
    finish[current]=timer;
}
void findPath(int start,int end)
{
    int path[MAX+1];
    int count=0;

    if(visited[end]==0)
    {
        printf("Path: Not Found\n");
        return;
    }

    int current=end;

    while(current!=-1)
    {
        path[count]=current;
        count++;
        current=parent[current];
    }

    if(path[count-1]!=start)
    {
        printf("Path: Not Found\n");
        return;
    }
    printf("Path: ");
    for(int i=count-1;i>=0;i--)
    {
        printf("%d",path[i]);
        if(i>0)
        {
            printf(" ");
        }
    }

    printf("\n");
}
void classifyEdges()
{
    int DAG=1;

    printf("Edge Classification:\n");
    for(int i=0;i<edge;i++)
    {
        int u=edgeU[i];
        int v=edgeV[i];

        if(parent[v]==u)
        {
            printf("%d->%d: Tree\n",u,v);
        }

        else if(discover[v]<discover[u] &&
                finish[u]<finish[v])
        {
            printf("%d->%d:Back\n",u,v);
            DAG=0;
        }

        else if(discover[u]<discover[v] &&
                finish[v]<finish[u])
        {
            printf("%d->%d: Forward\n",u,v);
        }

        else
        {
            printf("%d->%d:Cross\n",u,v);
        }
    }

    if(DAG==1)
    {
        printf("DAG: Yes\n");

        int order[MAX+1];

        for(int i=1;i<=vertex;i++)
        {
            order[i]=i;
        }
        for(int i=1;i<=vertex;i++)
        {
            for(int j=i+1;j<=vertex;j++)
            {
                if(finish[order[i]]<finish[order[j]])
                {
                    int temp=order[i];
                    order[i]=order[j];
                    order[j]=temp;
                }
            }
        }
        printf("Topological Order: ");
        for(int i=1;i<=vertex;i++)
        {
            printf("%d ",order[i]);
        }

        printf("\n");
    }
    else
    {
        printf("DAG: No\n");
        printf("Topological Order: Not possible\n");
    }
}
int main()
{
    FILE *file=fopen("dfs.txt","r");
    fscanf(file,"%d %d",&vertex,&edge);
    initializeGraph();
    for(int i=0;i<edge;i++)
    {
        fscanf(file,"%d %d",&edgeU[i],&edgeV[i]);

        addEdge(edgeU[i],edgeV[i]);
    }
    int start,end;
    fscanf(file,"%d %d",&start,&end);

    timer=0;
    resetvisit();

    printf("DFS: ");
    treeCount++;

    dfs(start,-1,0);
    for(int i=1;i<=vertex;i++)
    {
        if(visited[i]==0)
        {
            treeCount++;
            dfs(i,-1,0);
        }
    }
    printf("\n");

    printf("\nVertex\tParent\tLevel\tDiscovery\tFinishing\n");

    for(int i=1;i<=vertex;i++)
    {
        printf("%d\t%d\t%d\t%d\t\t%d\n",
        i,parent[i],level[i],discover[i],finish[i]);
    }
    findPath(start,end);
    printf("DFS Trees: %d\n",treeCount);
    classifyEdges();
    return 0;
}


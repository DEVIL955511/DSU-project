#include <iostream>
#include <vector>
#include <set>
#include <map>
#include <queue>
#include <algorithm>

using namespace std;

vector<int> parentArr;
vector<int> sizeArr;
vector<pair<int,int>> edges;
vector<vector<int>> adj;
vector<int> tin;
vector<int> low;
vector<int> vis;

set<int> articulationPoints;
vector<pair<int,int>> bridges;

int timer = 0;
int nodes;
int cycles = 0;

void initializeDSU(int n)
{
    parentArr.resize(n);
    sizeArr.resize(n,1);

    for(int i=0;i<n;i++)
    {
        parentArr[i]=i;
    }
}

int findUltimateParent(int node)
{
    if(parentArr[node]==node)
        return node;

    return parentArr[node] = findUltimateParent(parentArr[node]);
}

bool unionBySize(int u,int v)
{
    int pu=findUltimateParent(u);
    int pv=findUltimateParent(v);

    if(pu==pv)
        return false;

    if(sizeArr[pu]<sizeArr[pv])
        swap(pu,pv);

    parentArr[pv]=pu;
    sizeArr[pu]+=sizeArr[pv];

    return true;
}

void rebuildDSU()
{
    initializeDSU(nodes);
    cycles = 0;

    for(auto edge : edges)
    {
        bool merged = unionBySize(edge.first, edge.second);
        if(!merged)
        {
            cycles++;
        }
    }
}

void addConnection()
{
    int u,v;

    cout<<"Enter Servers : ";
    cin>>u>>v;

    for(auto edge:edges)
    {
        if((edge.first==u && edge.second==v) ||
           (edge.first==v && edge.second==u))
        {
            cout<<"Connection Already Exists\n";
            return;
        }
    }

    edges.push_back({u,v});
    adj[u].push_back(v);
    adj[v].push_back(u);

    bool merged=unionBySize(u,v);

    if(merged)
    {
        cout<<"Connection Added\n";
    }
    else
    {
        cycles++;
        cout<<"Cycle Detected\n";
    }
}

void removeConnection()
{
    int u, v;

    cout << "Enter Servers : ";
    cin >> u >> v;

    bool found = false;
    for (auto it = edges.begin(); it != edges.end(); it++)
    {
        if ((it->first == u && it->second == v) ||
            (it->first == v && it->second == u))
        {
            edges.erase(it);
            found = true;
            break; 
        }
    }

    if (!found)
    {
        cout << "Connection Not Found\n";
        return;
    }

    adj[u].erase(remove(adj[u].begin(), adj[u].end(), v), adj[u].end());
    adj[v].erase(remove(adj[v].begin(), adj[v].end(), u), adj[v].end());

    rebuildDSU();

    cout << "Connection Removed\n";
}

void checkConnectivity()
{
    int u,v;

    cout<<"Enter Servers : ";
    cin>>u>>v;

    if(findUltimateParent(u) == findUltimateParent(v))
    {
        cout<<"Connected\n";
    }
    else
    {
        cout<<"Not Connected\n";
    }
}

void showClusters()
{
    map<int,vector<int>> clusters;

    for(int i=0;i<nodes;i++)
    {
        int root=findUltimateParent(i);
        clusters[root].push_back(i);
    }

    cout<<"\n===== ACTIVE CLUSTERS =====\n";

    if(clusters.empty())
    {
        cout << "No Active Clusters\n";
        return;
    }

    for(auto cluster:clusters)
    {
        cout<<"Cluster (Root " << cluster.first << ") : ";

        for(auto node:cluster.second)
        {
            cout<<node<<" ";
        }
        cout<<"\n";
    }
}

void showParentArray()
{
    cout<<"\nParent Array\n";

    for(int x:parentArr)
    {
        cout<<x<<" ";
    }
    cout<<"\n";
}

void showConnections()
{
    cout<<"\n===== CONNECTIONS =====\n";

    if(edges.empty())
    {
        cout<<"No Connections\n";
        return;
    }

    for(auto edge:edges)
    {
        cout<<edge.first<<" <--> "<<edge.second<<"\n";
    }
}

void showStatistics()
{
    set<int> components;

    for(int i=0;i<nodes;i++)
    {
        components.insert(findUltimateParent(i));
    }

    cout<<"\n===== NETWORK REPORT =====\n";
    cout<<"Servers      : "<<nodes<<"\n";
    cout<<"Connections  : "<<edges.size()<<"\n";
    cout<<"Components   : "<<components.size()<<"\n";
    cout<<"Cycles       : "<<cycles<<"\n";
}

void shortestDistance()
{
    int src,dest;

    cout<<"Enter Source and Destination : ";
    cin>>src>>dest;

    vector<int> dist(nodes,-1);
    queue<int> q;

    q.push(src);
    dist[src]=0;

    while(!q.empty())
    {
        int node=q.front();
        q.pop();

        for(auto child:adj[node])
        {
            if(dist[child]==-1)
            {
                dist[child]=dist[node]+1;
                q.push(child);
            }
        }
    }

    if(dist[dest]==-1)
    {
        cout<<"No Path Exists\n";
    }
    else
    {
        cout<<"Shortest Distance = "<<dist[dest]<<"\n";
    }
}

void shortestPath()
{
    int src,dest;

    cout<<"Enter Source and Destination : ";
    cin>>src>>dest;

    vector<int> dist(nodes,-1);
    vector<int> parent(nodes,-1);
    queue<int> q;

    q.push(src);
    dist[src]=0;

    while(!q.empty())
    {
        int node=q.front();
        q.pop();

        for(auto child:adj[node])
        {
            if(dist[child]==-1)
            {
                dist[child]=dist[node]+1;
                parent[child]=node;
                q.push(child);
            }
        }
    }

    if(dist[dest]==-1)
    {
        cout<<"No Path Exists\n";
        return;
    }

    vector<int> path;
    int curr=dest;

    while(curr!=-1)
    {
        path.push_back(curr);
        curr=parent[curr];
    }

    reverse(path.begin(),path.end());

    cout<<"Path : ";
    for(auto node:path)
        cout<<node<<" ";

    cout<<"\nDistance : "<<dist[dest]<<"\n";
}

void reachableServers()
{
    int src;

    cout<<"Enter Source Server : ";
    cin>>src;

    vector<int> vis(nodes,0);
    queue<int> q;

    q.push(src);
    vis[src]=1;

    cout<<"Reachable Servers : ";

    while(!q.empty())
    {
        int node=q.front();
        q.pop();

        cout<<node<<" ";

        for(auto child:adj[node])
        {
            if(!vis[child])
            {
                vis[child]=1;
                q.push(child);
            }
        }
    }
    cout<<"\n";
}

void networkDiameter()
{
    int diameter=0;

    for(int start=0; start<nodes; start++)
    {
        if(adj[start].empty()) continue; 

        vector<int> dist(nodes,-1);
        queue<int> q;

        q.push(start);
        dist[start]=0;

        while(!q.empty())
        {
            int node=q.front();
            q.pop();

            for(auto child:adj[node])
            {
                if(dist[child]==-1)
                {
                    dist[child]=dist[node]+1;
                    q.push(child);
                }
            }
        }

        for(auto d:dist)
        {
            if(d!=-1)
            {
                diameter=max(diameter,d);
            }
        }
    }

    cout<<"Network Diameter = " << diameter << "\n";
}

void largestCluster()
{
    map<int,int> mp;

    for(int i=0;i<nodes;i++)
    {
        int root=findUltimateParent(i);
        mp[root]++;
    }

    int mx=0;
    for(auto x:mp)
    {
        mx=max(mx,x.second);
    }

    cout<<"Largest Cluster Size = "<<mx<<"\n";
}

void isolatedServers()
{
    bool found=false;

    cout<<"Isolated Servers : ";

    for(int i=0;i<nodes;i++)
    {
        if(adj[i].size()==0)
        {
            found=true;
            cout<<i<<" ";
        }
    }

    if(!found)
    {
        cout<<"None";
    }
    cout<<"\n";
}

void healthScore()
{
    int components=0;
    set<int> comp;

    for(int i=0;i<nodes;i++)
    {
        comp.insert(findUltimateParent(i));
    }

    components=comp.size();

    double connectivityPenalty= (components-1)*5;
    double score= 100.0 - connectivityPenalty; 

    if(score<0)
        score=0;

    cout<<"Health Score = "<<score<<"%\n";
}

void dfsArticulation(int node, int parent)
{
    vis[node] = 1;
    tin[node] = low[node] = timer++;
    int children = 0;

    for(auto child : adj[node])
    {
        if(child == parent)
            continue;

        if(vis[child])
        {
            low[node] = min(low[node], tin[child]);
        }
        else
        {
            dfsArticulation(child, node);
            low[node] = min(low[node], low[child]);

            if(parent != -1 && low[child] >= tin[node])
            {
                articulationPoints.insert(node);
            }
            children++;
        }
    }

    if(parent == -1 && children > 1)
    {
        articulationPoints.insert(node);
    }
}

void criticalServers()
{
    timer = 0;
    articulationPoints.clear();

    tin.assign(nodes,-1);
    low.assign(nodes,-1);
    vis.assign(nodes,0);

    for(int i=0;i<nodes;i++)
    {
        if(!vis[i])
        {
            dfsArticulation(i,-1);
        }
    }

    if(articulationPoints.empty())
    {
        cout<<"No Critical Servers\n";
        return;
    }

    cout<<"Critical Servers:\n";
    for(auto node:articulationPoints)
    {
        cout<<node<<" ";
    }
    cout<<"\n";
}

void dfsBridge(int node,int parent)
{
    vis[node]=1;
    tin[node]=low[node]=timer++;

    for(auto child:adj[node])
    {
        if(child==parent)
            continue;

        if(vis[child])
        {
            low[node]=min(low[node], tin[child]);
        }
        else
        {
            dfsBridge(child,node);
            low[node]=min(low[node], low[child]);

            if(low[child] > tin[node])
            {
                bridges.push_back({node,child});
            }
        }
    }
}

void criticalLinks()
{
    timer=0;
    bridges.clear();

    tin.assign(nodes,-1);
    low.assign(nodes,-1);
    vis.assign(nodes,0);

    for(int i=0;i<nodes;i++)
    {
        if(!vis[i])
        {
            dfsBridge(i,-1);
        }
    }

    if(bridges.empty())
    {
        cout<<"No Critical Links\n";
        return;
    }

    cout<<"Critical Links:\n";
    for(auto edge:bridges)
    {
        cout<<"("<<edge.first<<","<<edge.second<<")\n";
    }
}

void generateReport()
{
    set<int> components;

    for(int i=0;i<nodes;i++)
    {
        components.insert(findUltimateParent(i));
    }

    cout<<"\n";
    cout<<"====================================\n";
    cout<<"      NETWORK STATUS REPORT\n";
    cout<<"====================================\n";

    cout<<"Total Servers      : " << nodes << "\n";
    cout<<"Connections        : " << edges.size() << "\n";
    cout<<"Components         : " << components.size() << "\n";
    cout<<"Cycles Detected    : " << cycles << "\n";
    cout<<"Health Score       : ";

    int compCount = (int)components.size();
    double score = 100.0 - ((compCount - 1) * 5);
    if(score < 0)
        score = 0;

    cout << score << "%\n";
    cout<<"====================================\n";
}

void menu()
{
    cout<<"\n";
    cout<<"1. Add Connection\n";
    cout<<"2. Remove Connection\n";
    cout<<"3. Check Connectivity\n";
    cout<<"4. Show Clusters\n";
    cout<<"5. Show Parent Array\n";
    cout<<"6. Show Connections\n";
    cout<<"7. Show Statistics\n";
    cout<<"8. Shortest Distance\n";
    cout<<"9. Shortest Path\n";
    cout<<"10. Reachable Servers\n";
    cout<<"11. Network Diameter\n";
    cout<<"12. Largest Cluster\n";
    cout<<"13. Isolated Servers\n";
    cout<<"14. Health Score\n";
    cout<<"15. Critical Servers\n";
    cout<<"16. Critical Links\n";
    cout<<"17. Generate Report\n";
    cout<<"18. Exit\n";

    cout<<"Enter Choice : ";
}

int main()
{
    cout<<"Enter Number Of Servers : ";
    cin>>nodes;

    initializeDSU(nodes);
    adj.resize(nodes);

    while(true)
    {
        menu();

        int choice;
        cin>>choice;

        switch(choice)
        {
            case 1:
                addConnection();
                break;
            case 2:
                removeConnection();
                break;
            case 3:
                checkConnectivity();
                break;
            case 4:
                showClusters();
                break;
            case 5:
                showParentArray();
                break;
            case 6:
                showConnections();
                break;
            case 7:
                showStatistics();
                break;
            case 8:
                shortestDistance();
                break;
            case 9:
                shortestPath();
                break;
            case 10:
                reachableServers();
                break;
            case 11:
                networkDiameter();
                break;
            case 12:
                largestCluster();
                break;
            case 13:
                isolatedServers();
                break;
            case 14:
                healthScore();
                break;
            case 15:
                criticalServers();
                break;
            case 16:
                criticalLinks();
                break;
            case 17:
                generateReport();
                break;
            case 18:
                cout<<"Exiting...\n";
                return 0;
            default:
                cout<<"Invalid Choice\n";
        }
    }
    return 0;
}
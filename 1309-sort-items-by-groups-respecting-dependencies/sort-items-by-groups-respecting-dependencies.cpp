class Solution {
public:
    vector<int> sortItems(int n, int m, vector<int>& group, vector<vector<int>>& beforeItems) {
        for(auto& grp:group){
            if(grp == -1) {
                grp = m;
                m++;
            }
        }

        vector<vector<int>> grpAdj(m);
        vector<int> grpIndegree(m, 0);

        for(int v = 0; v < n; v++){
            for(auto& u : beforeItems[v]){
                if(group[u] != group[v]){
                    grpAdj[group[u]].push_back(group[v]);
                    grpIndegree[group[v]]++;
                }
            }
        }

        vector<int> grpTopoSort;
        queue<int> q;

        for(int i=0; i<m; i++){
            if(grpIndegree[i] == 0){
                q.push(i);
            }
        }

        while(!q.empty()){
            int u = q.front();
            q.pop();

            grpTopoSort.push_back(u);

            for(auto& v:grpAdj[u]){
                grpIndegree[v]--;

                if(grpIndegree[v] == 0) q.push(v);
            }
        }

        if(grpTopoSort.size() != m) return {};

        vector<vector<int>> groupItems(m);

        for(int i = 0; i < n; i++){
            groupItems[group[i]].push_back(i);
        }

        vector<vector<int>> adj(n);
        vector<int> indegree(n, 0);

        for(int v = 0; v < n; v++){
            for(auto& u : beforeItems[v]){
                if(group[u] == group[v]){
                    adj[u].push_back(v);
                    indegree[v]++;
                }
            }
        }

        vector<int> result;

        for(auto& g:grpTopoSort){
            vector<int> items = groupItems[g];
            int sz = items.size();

            vector<int> topo;
            queue<int> q;

            for(auto& item:items){
                if(indegree[item] == 0){
                    q.push(item);
                }
            }

            while(!q.empty()){
                int u = q.front();
                q.pop();

                topo.push_back(u);

                for(auto& v:adj[u]){
                    indegree[v]--;

                    if(indegree[v] == 0) q.push(v);
                }
            }

            if(topo.size() != sz) return {};
            for(auto& v:topo){
                result.push_back(v);
            }
        }

        return result;
    }
};
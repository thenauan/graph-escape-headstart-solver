#include <iostream>
#include <vector>
#include <queue>

using namespace std;

const long long INF = 2e18; 

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    int N, M, K;
    if (!(cin >> N >> M >> K)) return 0;

    vector<vector<pair<int, long long>>> adj(N + 1);
    for (int i = 0; i < M; ++i) {
        int u, v;
        long long d;
        cin >> u >> v >> d;
        adj[u].push_back({v, d});
        adj[v].push_back({u, d});
    }

    vector<int> friends(K);
    for (int i = 0; i < K; ++i) {
        cin >> friends[i];
    }

    vector<long long> distF(N + 1, INF);
    priority_queue<pair<long long, int>, vector<pair<long long, int>>, greater<pair<long long, int>>> pqF;

    for (int i = 0; i < K; ++i) {
        if (distF[friends[i]] > 0) {
            distF[friends[i]] = 0;
            pqF.push({0, friends[i]});
        }
    }

    while (!pqF.empty()) {
        auto [d, u] = pqF.top();
        pqF.pop();

        if (d > distF[u]) continue;

        for (auto& edge : adj[u]) {
            int v = edge.first;
            long long w = edge.second * 2LL;
            
            if (distF[u] + w < distF[v]) {
                distF[v] = distF[u] + w;
                pqF.push({distF[v], v});
            }
        }
    }

    long long low = 0;
    long long high = 2e14; 
    long long ans = high;

    while (low <= high) {
        long long mid = low + (high - low) / 2;
        
        vector<long long> distA(N + 1, INF);
        priority_queue<pair<long long, int>, vector<pair<long long, int>>, greater<pair<long long, int>>> pqA;

        long long start_time = -mid;
        bool possible = false;
        
        if (start_time <= distF[1]) {
            distA[1] = start_time;
            pqA.push({start_time, 1});
        }

        while (!pqA.empty()) {
            auto [d, u] = pqA.top();
            pqA.pop();

            if (d > distA[u]) continue;

            if (u == N) {
                possible = true;
                break;
            }

            for (auto& edge : adj[u]) {
                int v = edge.first;
                long long w = edge.second;
                
                if (d + w <= distF[v] && d + w < distA[v]) {
                    distA[v] = d + w;
                    pqA.push({distA[v], v});
                }
            }
        }

        if (possible) {
            ans = mid;
            high = mid - 1;
        } else {
            low = mid + 1;
        }
    }

    cout << ans << "\n";

    return 0;
}

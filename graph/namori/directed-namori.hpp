struct DirectedNamori {
  using ll = long long;
  
  // a number of nodes in the loop
  ll loop_size = -1;
  // graph[from] = to
  unordered_map<ll, ll> graph;
  // loop_idx[i] = index of node i
  // (an index within the loop but will be defined despite out of the loop)
  unordered_map<ll, ll> loop_idx;
  // group of nodes that have same loop_idx
  vector<vector<ll>> same_idx_nodes;

  // add edge
  void add_edge(ll from, ll to) {
    graph[from] = to;
  }

  // You must call this function after adding all edges
  void finish() {
    if (loop_size == -1) {
      // find loop
      ll i = graph.begin()->first;
      loop_idx[i] = -1;
      while (!loop_idx.contains(graph[i])) {
        loop_idx[graph[i]] = loop_idx[i] - 1;
        i = graph[i];
      }
      
      // calc loop size
      loop_size = loop_idx[graph[i]] - loop_idx[i] + 1;
      same_idx_nodes.assign(loop_size, {});

      // rebase loop_idx
      loop_idx[i] = 0;
      same_idx_nodes[0].push_back(i);
      // reverese edge and calc all loop_idx
      unordered_map<ll, vector<ll>> r_graph;
      for (auto &[from, to] : graph) r_graph[to].push_back(from);
      queue<ll> que;
      que.push(i);
      // BFS
      while (!que.empty()) {
        ll j = que.front();
        que.pop();
        for (ll to : r_graph[j]) {
          if (!loop_idx.contains(to) || loop_idx[to] < 0) {
            loop_idx[to] = (loop_idx[j] + 1) % loop_size;
            same_idx_nodes[loop_idx[to]].push_back(to);
            que.push(to);
          }
        }
      }
    }
  }
};

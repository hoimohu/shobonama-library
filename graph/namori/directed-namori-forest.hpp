struct DirectedNamoriForest {
  using ll = long long;
  using P = pair<ll, ll>;
  
  // loop size of each directed namori
  // note: from now on, directed namori will be
  // referred to as d-namori (former one is too long)
  vector<ll> loop_size;
  // number of d-namoris
  ll group_count = 0;
  // graph[from] = to
  vector<ll> graph;
  // r_graph[to] = {from}
  vector<vector<ll>> r_graph;
  // number of nodes
  ll n;
  // loop_idx[i] = index of node i and belonging d-namori index
  // (an index within the loop but will be defined despite out of the loop)
  vector<P> loop_idx;
  // group of nodes that have same loop_idx in each d-namori
  vector<vector<vector<ll>>> same_idx_nodes;

  DirectedNamoriForest(ll _n) : n(_n) {
    graph.assign(n, -1);
    r_graph.assign(n, {});
    loop_idx.assign(n, {-1, -1});
  }

  // add edge
  void add_edge(ll from, ll to) {
    graph[from] = to;
    r_graph[to].push_back(from);
  }

  // You must call this function after adding all edges
  void finish() {
    for (auto &start : graph) {
      if (loop_idx[start].first != -1) continue;
      
      // find loop
      ll i = start;
      loop_idx[i] = {-1, group_count};
      while (loop_idx[graph[i]].first == -1) {
        loop_idx[graph[i]] = {loop_idx[i].first - 1, group_count};
        i = graph[i];
      }
      
      // calc loop size
      loop_size.push_back(loop_idx[graph[i]].first - loop_idx[i].first + 1);
      same_idx_nodes.push_back(vector<vector<ll>>(loop_size[group_count]));

      // rebase loop_idx
      loop_idx[i] = {0, group_count};
      same_idx_nodes[group_count][0].push_back(i);
      // reverese edge and calc all loop_idx
      queue<ll> que;
      que.push(i);
      // BFS
      while (!que.empty()) {
        ll j = que.front();
        que.pop();
        for (ll to : r_graph[j]) {
          if (loop_idx[to].first < 0) {
            loop_idx[to] = {(loop_idx[j].first + 1) % loop_size[group_count], group_count};
            same_idx_nodes[group_count][loop_idx[to].first].push_back(to);
            que.push(to);
          }
        }
      }
      group_count++;
    }
  }
};
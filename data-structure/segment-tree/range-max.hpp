struct RangeMax {
  using ll = long long;
  vector<ll> dat;
  ll n = 1;
  ll e = numeric_limits<ll>::min();

  RangeMax(ll N) {
    while (n < N) n <<= 1;
    dat.assign(2 * n, e);
  }

  void update_sub(ll i) {
    dat[i] = max(dat[i * 2], dat[i * 2 + 1]);
    if (i > 1) update_sub(i / 2); 
  }
  void update(ll i, ll x) {
    dat[n + i] = x;
    update_sub((n + i) / 2);
  }

  ll query_sub(ll i, ll a, ll b, ll l, ll r) {
    if (a <= l && r <= b) return dat[i];
    else if (r <= a || b <= l) return e;
    else {
      ll mid = (l + r) / 2;
      return max(query_sub(i * 2, a, b, l, mid), query_sub(i * 2 + 1, a, b, mid, r));
    }
  }
  ll query(ll a, ll b) {
    return query_sub(1, a, b, 0, n);
  }
};

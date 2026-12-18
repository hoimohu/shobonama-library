struct BIT {
  using ll = long long;
  vector<ll> dat;
  ll n;
  void init(ll _n) {
    n = _n + 1;
    dat.assign(n, 0);
  }
  BIT(ll _n) {
    init(_n);
  }
  // 0-indexed, [0, i)
  ll sum(ll i) {
    ll res = 0;
    while (i > 0) {
      res += dat[i];
      i -= i & -i;
    }
    return res;
  }
  // 0-indexed
  void add(ll i, ll x) {
    i++;
    while (i < n) {
      dat[i] += x;
      i += i & -i;
    }
  }
};
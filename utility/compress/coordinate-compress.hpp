template<typename T>
struct Compress {
  vector<T> vec;
	Compress() {}
	Compress(vector<T> _vec): vec(_vec) {}
  void add(T e) {
    vec.push_back(e);
  }
  void compress() {
    sort(vec.begin(), vec.end());
    vec.erase(unique(vec.begin(), vec.end()), vec.end());
  }
  inline long long index(T e) {
    return lower_bound(vec.begin(), vec.end(), e) - vec.begin();
  }
  inline long long size() {
    return vec.size();
  }
};
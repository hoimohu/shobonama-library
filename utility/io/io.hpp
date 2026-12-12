#include <bits/stdc++.h>
using namespace std;

// input
template<typename T, typename S>
istream &operator>>(istream &is, pair<T, S> &p)
{
  is >> p.first >> p.second;
  return is;
}
template<typename T>
istream &operator>>(istream &is, vector<T> &v)
{
  for (T &e : v) is >> e;
  return is;
}

// output
template<typename T, typename S>
ostream &operator<<(ostream &os, const pair<T, S> &p)
{
  os << p.first << ' ' << p.second;
  return os;
}
template<typename T>
ostream &operator<<(ostream &os, const vector<T> &v)
{
  for (bool flag = false; const T &e : v) {
    if (flag) os << ' ';
    else flag = true;
    os << e;
  }
  return os;
}
template<typename T>
ostream &operator<<(ostream &os, const vector<vector<T>> &vv)
{
  for (const vector<T> &v : vv) os << v << endl;
  return os;
}
template<typename T>
ostream &operator<<(ostream &os, const set<T> &st)
{
  for (auto itr = st.begin(); itr != st.end(); itr++) {
    if (itr != st.begin()) os << ' ';
    os << *itr;
  }
  return os;
}
template<typename T, typename S>
ostream &operator<<(ostream &os, const map<T, S> &mp)
{
  for (auto itr = mp.begin(); itr != mp.end(); itr++) {
    if (itr != mp.begin()) os << endl;
    os << itr->first << ' ' << itr->second;
  }
  return os;
}

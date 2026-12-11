#include<iostream>
#include<vector>
#include<unordered_map>
#include<algorithm>
#include<string>
using namespace std;

int n, m;
vector<pair<pair<int, int>, string>> v;
unordered_map<string, int> um;

bool comp(pair<pair<int, int>, string> &a, pair<pair<int, int>, string> &b) {
    if (a.first.first > b.first.first) return true;
    if (a.first.first < b.first.first) return false;
    // same cnt
    if (a.first.second > b.first.second) return true;
    if (a.first.second < b.first.second) return false;

    // same len
    return a.second < b.second;
}


int main() {
    ios::sync_with_stdio(0);
    cin.tie(nullptr);
    cout.tie(nullptr);

    cin >> n>> m;

    for (int i = 0; i< n; i++) {
        string str;
        cin >> str;
        if (str.size() < m) continue;
        um[str]++;
    }

    for (auto word : um) {
        int cnt = word.second;
        string str = word.first;
        int len = str.size();
        v.push_back({{cnt, len}, str});
    }

    sort(v.begin(), v.end(), comp);

    for (int i = 0; i < v.size(); i++) {
        cout << v[i].second << "\n";
    }
}
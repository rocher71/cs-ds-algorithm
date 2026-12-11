#include<iostream>
#include<algorithm>
#include<unordered_set>
#include<string>
using namespace std;

int n;
unordered_set<string> inComp;
vector<string> ans;

bool comp(string &a, string &b) {
    return a > b;
}

int main() {
    ios::sync_with_stdio(0);
    cin.tie(nullptr);
    cout.tie(nullptr);

    cin >> n;
    for (int i = 0; i< n; i++) {
        string name, entrance;
        cin >> name >> entrance;

        if (entrance == "enter") inComp.insert(name);
        else inComp.erase(name);
    }

    for (auto in : inComp) ans.push_back(in);

    sort(ans.begin(), ans.end(), comp);

    for (int i = 0; i < ans.size(); i++) cout << ans[i] << "\n";
}
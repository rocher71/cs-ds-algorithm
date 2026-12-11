#include<iostream>
#include<unordered_map>
#include<algorithm>
#include<vector>
#include<string>
using namespace std;

int n, m;
unordered_map<int, string> numToName;
unordered_map<string, int> nameToNum;

string returnName(int idx) {
    return numToName[idx];
}

int returnIdx(string name) {
    return nameToNum[name];
}

bool isIdx(string str) {
    if (str[0] >= '0' && str[0] <= '9') return true;
    return false;
}

int main() {
    ios::sync_with_stdio(0);
    cin.tie(nullptr);
    cout.tie(nullptr);

    cin >> n >> m;
    for (int i = 0; i < n; i++) {
        string str;
        cin >> str;
        numToName.insert({i + 1, str});
        nameToNum.insert({str, i + 1});
    }
    for (int i = 0; i< m; i++) {
        string str;
        cin >> str;
        if (isIdx(str)) cout << returnName(stoi(str)) << "\n";
        else cout << returnIdx(str) << "\n";
    }

}
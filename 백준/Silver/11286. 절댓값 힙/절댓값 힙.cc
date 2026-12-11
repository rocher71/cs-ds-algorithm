#include<iostream>
#include<queue>
#include<algorithm>
using namespace std;

int n;
priority_queue<pair<long long, long long>, vector<pair<long long, long long>>, greater<pair<long long, long long>>> pq;

int main() {
    ios::sync_with_stdio(0);
    cin.tie(nullptr);
    cout.tie(nullptr);

    cin >> n;
    for (int i = 0; i< n; i++) {
        long long num;
        cin >> num;

        if (num != 0) {
            pq.push({abs(num), num});
            continue;
        }
        if (pq.empty()) cout << "0\n";
        else {
            cout << pq.top().second << "\n";
            pq.pop();
            continue;
        }


    }

}
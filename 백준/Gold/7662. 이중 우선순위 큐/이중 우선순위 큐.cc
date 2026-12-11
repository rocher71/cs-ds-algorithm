#include<iostream>
#include<algorithm>
#include<set>
using namespace std;

int tc;

int main() {
    cin >> tc;
    while (tc--) {
        multiset<long long> ms;

        int n;
        cin >> n;

        for (int i = 0; i< n; i++) {
            char c;
            long long x;
            cin >> c >> x;

            if (c == 'I') {
                ms.insert(x);
                continue;
            }

            // D인데 비어있음
            if (ms.size() == 0) continue;

            // 최대값 삭제
            if (x == 1) ms.erase(prev(ms.end()));
            else ms.erase(ms.begin());
        }

        if (ms.empty()) cout << "EMPTY\n";
        else cout << *prev(ms.end())  << " " << *ms.begin() << "\n";
    }
}

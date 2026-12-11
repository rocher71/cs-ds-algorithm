#include<iostream>
#include<algorithm>
#include<set>
using namespace std;

int tc;

int main() {
    ios::sync_with_stdio(0);
    cin.tie(nullptr);
    cout.tie(nullptr);

    cin >> tc;

    while (tc--) {
        multiset<long long> ms;
        int n;
        cin >> n;

        for (int i = 0; i < n; i++) {
            char c;
            long long num;
            cin >>  c >> num;

            if (c == 'I') {
                ms.insert(num);
                continue;
            }

            //delete
            if (ms.size() == 0) continue;

            if (num == 1) ms.erase(prev(ms.end()));
            else ms.erase(ms.begin());
        }

        if (ms.size() == 0) cout << "EMPTY\n";
        else cout  << *prev(ms.end()) << " "<< *ms.begin() << "\n";
    }
}
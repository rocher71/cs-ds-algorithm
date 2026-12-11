# cs-ds-algorithm
CS-자료구조-알고리즘 스터디

## C++ STL 치트시트

헷갈리는 것만 모음. 전부 컴파일해서 동작 확인한 코드.

### 뭘 써야 하지

| 상황 | 자료구조 |
|---|---|
| 키로 값 찾기, 개수 세기 | `unordered_map` |
| 키 순서대로 순회해야 함, 키가 `pair` | `map` |
| 있는지만 확인 | `unordered_set` |
| 중복 없이 정렬된 상태 유지, x 이상인 첫 원소 찾기 | `set` |
| 중복 허용 + 최솟값·최댓값 둘 다 꺼내기 | `multiset` |
| 최솟값(또는 최댓값) 하나만 계속 꺼내기 | `priority_queue` |

### map / unordered_map

```cpp
unordered_map<string, int> nameToCnt; // 순서 필요 없음 (평균 O(1))
map<string, int> sortedCnt;           // 키 오름차순으로 순회해야 함 (O(log n))

nameToCnt["apple"]++;                 // 없는 키는 0으로 생긴 뒤 증가
nameToCnt.insert({"banana", 3});      // 이미 있는 키면 무시됨 (덮어쓰기 X)
nameToCnt["banana"] = 5;              // 덮어쓰기

// 존재 확인: nameToCnt["kiwi"] 로 확인하면 키가 생겨버림 -> find 사용
if(nameToCnt.find("kiwi") != nameToCnt.end()) cout << "있음\n";

nameToCnt.erase("apple");

// 순회: first = 키, second = 값
for(auto nameCnt : sortedCnt){
    cout << nameCnt.first << " " << nameCnt.second << "\n";
}

// map은 값 기준 정렬이 안 됨 -> vector로 옮겨서 sort
vector<pair<string, int>> v(nameToCnt.begin(), nameToCnt.end());
sort(v.begin(), v.end(), compCnt);

// 좌표가 키: map은 pair 가능, unordered_map은 pair 불가 (컴파일 에러)
map<pair<int, int>, int> locToCnt;
int y = 2, x = 3;
locToCnt[{y, x}]++;
```

값 기준 정렬에 쓴 `compCnt`:

```cpp
// 값(개수) 내림차순, 같으면 키 오름차순
bool compCnt(pair<string, int> a, pair<string, int> b){
    if(a.second == b.second) return a.first < b.first;
    return a.second > b.second;
}
```

### set / unordered_set

```cpp
set<int> s;                           // 중복 X, 오름차순 정렬
s.insert(5);
s.insert(1);
s.insert(3);
s.erase(3);

if(s.find(5) != s.end()) cout << "있음\n";

int minNum = *s.begin();              // 최솟값
int maxNum = *s.rbegin();             // 최댓값 (*s.end() 는 안 됨)

// 4 이상인 첫 원소. s.lower_bound 로 써야 O(log n)
// lower_bound(s.begin(), s.end(), 4) 는 O(n) 이라 시간 초과
set<int>::iterator it = s.lower_bound(4);
if(it != s.end()) cout << *it << "\n"; // 5

// 4 미만 중 가장 큰 원소: 한 칸 앞
if(it != s.begin()){
    it--;
    cout << *it << "\n";              // 1
}

for(set<int>::iterator iter = s.begin(); iter != s.end(); iter++){
    cout << *iter << " ";
}

set<pair<int, int>> locs;             // {y, x}: first 오름차순, 같으면 second 오름차순
unordered_set<int> visited;           // 정렬 필요 없고 있는지만 확인
```

### multiset

```cpp
multiset<int> ms;                     // 중복 허용, 오름차순 정렬
ms.insert(3);
ms.insert(3);
ms.insert(7);
ms.insert(9);

ms.erase(ms.find(3));                 // 3 하나만 삭제
// ms.erase(3);                       // 3 전부 삭제 (주의)

// 최솟값, 최댓값을 둘 다 꺼내야 할 때 (이중 우선순위 큐)
ms.erase(ms.begin());                 // 최솟값 삭제
ms.erase(prev(ms.end()));             // 최댓값 삭제
```

### priority_queue

```cpp
priority_queue<int> maxPq;                             // 기본은 최대 힙
priority_queue<int, vector<int>, greater<int>> minPq;  // 최소 힙

// pair는 first부터 비교 -> 비교할 값을 first에 넣기 (다익스트라: {거리, 노드})
priority_queue<pair<int, int>, vector<pair<int, int>>, greater<pair<int, int>>> pq;
pq.push({0, 1});

while(!pq.empty()){
    int currDist = pq.top().first;    // top()은 보기만 함
    int curr = pq.top().second;
    pq.pop();                         // pop()은 return 값 없음 -> top 먼저
    cout << currDist << " " << curr << "\n";
}

// 값이 3개 이상: array (앞 원소부터 비교)
priority_queue<array<int, 3>, vector<array<int, 3>>, greater<array<int, 3>>> pq3; // {비용, y, x}
pq3.push({4, 0, 0});
pq3.push({2, 1, 1});
int currCost = pq3.top()[0];          // 2

priority_queue<int, vector<int>, compAbs> absPq;
absPq.push(-3);
absPq.push(2);
absPq.push(-2);
int first = absPq.top();              // -2
```

위에서 쓴 `compAbs`:

```cpp
// 직접 만든 기준: sort용 comp 함수는 못 쓰고 struct가 필요
// sort와 방향이 반대: true를 return하면 a가 "나중에" 나옴
struct compAbs{
    bool operator()(int a, int b){
        if(abs(a) == abs(b)) return a > b; // 절댓값 같으면 작은 수 먼저
        return abs(a) > abs(b);            // 절댓값 작은 것 먼저
    }
};
```

### sort

```cpp
vector<int> v = {3, 1, 3, 2};
int arr[4] = {3, 1, 3, 2}, n = 4;

sort(v.begin(), v.end());                 // 오름차순
sort(v.begin(), v.end(), greater<int>()); // 내림차순
sort(arr, arr + n);                       // 배열

// pair 기본 정렬: first 오름차순, 같으면 second 오름차순
vector<pair<int, int>> pairs = {{1, 5}, {2, 9}, {2, 4}};
sort(pairs.begin(), pairs.end(), comp);   // {2, 4}, {2, 9}, {1, 5}

// 값이 3개: tuple 그대로 정렬 후 tie로 풀기
vector<tuple<int, int, int>> edges;       // {비용, a, b}
edges.push_back({7, 1, 2});
edges.push_back({3, 2, 3});
sort(edges.begin(), edges.end());
int cost, a, b;
tie(cost, a, b) = edges[0];               // 3, 2, 3

// 중복 제거 (sort 먼저)
sort(v.begin(), v.end());
v.erase(unique(v.begin(), v.end()), v.end()); // 1, 2, 3

// 정렬된 vector에서 이분탐색
int idx = lower_bound(v.begin(), v.end(), 2) - v.begin(); // 2 이상인 첫 위치 = 1
int cnt = upper_bound(v.begin(), v.end(), 2) - lower_bound(v.begin(), v.end(), 2); // 2의 개수 = 1
```

위에서 쓴 `comp`:

```cpp
// a가 앞에 와야 하면 true. 같을 때는 반드시 false (<= 쓰면 런타임 에러)
bool comp(pair<int, int> a, pair<int, int> b){
    if(a.first == b.first) return a.second < b.second; // first 같으면 second 오름차순
    return a.first > b.first;                          // first 내림차순
}
```

### 자주 틀리는 것

- `m[key]`로 존재 확인하면 키가 생긴다. `find(key) != end()`로 확인.
- `ms.erase(값)`은 같은 값을 전부 지운다. 하나만 지우려면 `ms.erase(ms.find(값))`.
- `set`의 `lower_bound`는 `s.lower_bound(x)`로 쓴다. `lower_bound(s.begin(), s.end(), x)`는 O(n).
- `priority_queue`는 기본이 최대 힙이고, 비교 기준 방향이 `sort`와 반대다.
- `pq.pop()`은 값을 돌려주지 않는다. `top()`으로 먼저 꺼내 둔다.
- `comp`에서 같은 값일 때 `true`를 return하면 런타임 에러가 날 수 있다. `<=`, `>=` 금지.
- `unordered_map`, `unordered_set`은 `pair`를 키로 못 쓴다. `map`, `set`을 쓰거나 `y * MAX + x`로 바꾼다.

// https://github.com/Naka012/heuristic-library/blob/main/templates/MyArray.cpp
// 出典 (IndexSet): https://topcoder-tomerun.hatenablog.jp/entry/2021/06/12/134643

#include <bits/stdc++.h>
#pragma GCC target("avx2")
#pragma GCC optimize("O3")
#pragma GCC optimize("unroll-loops")
#define rep(i, n) for (int i = 0; i < (n); i++)
#define srep(i, s, n) for (ll i = s; i < (n); i++)
#define len(x) ((int)(x).size())
#define all(x) (x).begin(), (x).end()
using namespace std;
template<typename T> using vc = vector<T>;
template<typename T> using vv = vc<vc<T>>;
using vi = vc<int>;using vvi = vv<int>; using vvvi = vv<vi>;
using ll = long long;using vl = vc<ll>;using vvl = vv<ll>; using vvvl = vv<vl>;
using ld = long double; using vld = vc<ld>; using vvld = vc<vld>; using vvvld = vc<vvld>;
using uint = unsigned int;
using ull = unsigned long long;
const ld pi = 3.141592653589793;
const int inf = 0x3f3f3f3f;
const ll INF = 0x3f3f3f3f3f3f3f3f;
// const ll mod = 1000000007;
const ll mod = 998244353;

unsigned int rng_state = 2463534242;
inline unsigned int rand_xor32() {
    rng_state ^= (rng_state << 13);
    rng_state ^= (rng_state >> 17);
    rng_state ^= (rng_state << 5);
    return rng_state;
}

inline int randint(int a, int b) {
    unsigned int range = b - a;
    unsigned int r = rand_xor32();
    return a + (int)(((unsigned long long)r * range) >> 32);
}

template<class T, int CAP> struct CapArr {
    int sz = 0;
    T arr[CAP];
    CapArr() {}

    T& operator[](int i) { return arr[i]; }
    const T& operator[](int i) const { return arr[i]; }
    void push_back(const T& x){
        arr[sz] = x;
        sz++;
    }

    void pop_back(){sz--;}

    void resize(int x){sz = x;}

    void clear(){sz = 0;}

    void shuffle(){
        rep(i, sz - 1) swap(arr[i], arr[i + randint(0, sz - i)]);
    }

    template<int nCAP> void copy(const CapArr<T, nCAP> &A){
        memcpy(arr, A.arr, sizeof(T) * A.sz);
        sz = A.sz;
    }

    void sort(){std::sort(arr, arr + sz);}

	void insert(int index, const T* mem, int size) {
		if (index == sz) {
			memcpy(arr + index, mem, sizeof(T) * size);
			sz += size;
		}
		else {
			memmove(arr + index + size, arr + index, sizeof(T) * (sz - index));
			memcpy(arr + index, mem, sizeof(T) * size);
			sz += size;
		}
	}

    void multi_insert(int index, const T& val, int count) {
        // if (sz + count > CAP) return;

        if (index != sz) {
            memmove(arr + index + count, arr + index, sizeof(T) * (sz - index));
        }

        std::fill(arr + index, arr + index + count, val);
        sz += count;
    }

	void remove(int start, int end) {
		int size = end - start;
		memmove(arr + start, arr + end, sizeof(T) * (sz - end));
		sz -= size;
	}

	void RemoveInsert(int start, int end, const T* p, int size) {
		int newEnd = start + size;
		if (sz - end > 0 && newEnd != end) {
			memmove(arr + newEnd, arr + end, sizeof(T) * (sz - end));
		}

		memcpy(arr + start, p, sizeof(T) * size);

		sz -= end - start;
		sz += size;
	}

    T back() const {return arr[sz - 1];}
    int size() const {return sz;}
};

// 双方向連結リスト(要素は 0..CAP-1 の番号)。bef[st], aft[back] は未定義なので st, back と比べて判定する
template<int CAP> struct MyArr {
    int st, back;
    int bef[CAP], aft[CAP];

    MyArr(){}
    MyArr(const vi &A){init(A);}

    void init(const vi &A){
        st = A[0];
        for (int i = 0; i < len(A) - 1; i++){
            bef[A[i + 1]] = A[i];
            aft[A[i]] = A[i + 1];
        }
        back = A.back();
    }

    template<int C> void init(const CapArr<int, C> &A){
        st = A.arr[0];
        for (int i = 0; i < A.sz - 1; i++){
            bef[A.arr[i + 1]] = A.arr[i];
            aft[A.arr[i]] = A.arr[i + 1];
        }
        back = A.back();
    }

    void push_back(int x){
        aft[back] = x;
        bef[x] = back;
        back = x;
    }

    void push_front(int x){
        bef[st] = x;
        aft[x] = st;
        st = x;
    }

    void pop_back(){
        back = bef[back];
    }

    void pop_front(){
        st = aft[st];
    }

    // x と y の位置を入れ替える(隣接していてもよい)
    void swap(int x, int y){
        if (x == y) return;
        if (y != back && aft[y] == x) std::swap(x, y);
        int px = x == st ? -1 : bef[x], nx = x == back ? -1 : aft[x];
        int py = y == st ? -1 : bef[y], ny = y == back ? -1 : aft[y];
        if (nx == y){
            // px x y ny -> px y x ny
            if (px == -1) st = y; else aft[px] = y;
            if (ny == -1) back = x; else bef[ny] = x;
            bef[y] = px; aft[y] = x;
            bef[x] = y; aft[x] = ny;
            return;
        }
        if (px == -1) st = y; else aft[px] = y;
        if (nx == -1) back = y; else bef[nx] = y;
        if (py == -1) st = x; else aft[py] = x;
        if (ny == -1) back = x; else bef[ny] = x;
        bef[y] = px; aft[y] = nx;
        bef[x] = py; aft[x] = ny;
    }

    void erase(int x){
        if (x == st) st = aft[x];
        else aft[bef[x]] = aft[x];
        if (x == back) back = bef[x];
        else bef[aft[x]] = bef[x];
    }

    void erase(int x, int y){
        aft[x] = y;
        bef[y] = x;
    }

    void insert(int p, int x){
        if (p == back) back = x;
        else{
            bef[aft[p]] = x;
            aft[x] = aft[p];
        }
        bef[x] = p;
        aft[p] = x;
    }

    void insert(int p, const vi &X){
        for (int i = 0; i < len(X); i++){
            if (i > 0) bef[X[i]] = X[i - 1];
            if (i < len(X) - 1) aft[X[i]] = X[i + 1];
        }
        if (p == back) back = X.back();
        else{
            aft[X.back()] = aft[p];
            bef[aft[p]] = X.back();
        }
        aft[p] = X[0];
        bef[X[0]] = p;
    }

    void erase_insert(int x, int y, const vi &X){
        assert(X[0] == x);
        assert(X.back() == y);
        for (int i = 0; i < len(X) - 1; i++){
            bef[X[i + 1]] = X[i];
            aft[X[i]] = X[i + 1];
        }
    }

    template<int C> void erase_insert(int x, int y, const CapArr<int, C> &X){
        // assert(X.arr[0] == x);
        // assert(X.back() == y);
        for (int i = 0; i < X.sz - 1; i++){
            bef[X.arr[i + 1]] = X.arr[i];
            aft[X.arr[i]] = X.arr[i + 1];
        }
    }

    int nxt(int x) const {
        if (x == back) return -1;
        return aft[x];
    }
    int prev(int x) const {
        if (x == st) return -1;
        return bef[x];
    }

};

//https://topcoder-tomerun.hatenablog.jp/entry/2021/06/12/134643
//改造済み...
template<int length_MAX, int element_MAX> struct IndexSet {
    CapArr<int, length_MAX> que;
    int pos[element_MAX];

    IndexSet() {
        rep(i, element_MAX) pos[i] = -1;
    }
    int operator[](int i)const{return que[i];}

    void add(int v) {
        if (pos[v] == -1){
            pos[v] = que.sz;
            que.push_back(v);
        }
    }

    void remove(int v) {
        int p = pos[v];
        int b = que.back();
        que.arr[p] = b;
        que.pop_back();
        pos[b] = p;
        pos[v] = -1;
    }

    bool contains(int v) const {
        return pos[v] != -1;
    }

    int size() const {
        return que.sz;
    }
};

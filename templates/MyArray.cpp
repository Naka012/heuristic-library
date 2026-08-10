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

template<int CAP> struct MyArr {
    int st, back;
    int bef[CAP], aft[CAP];
   
    MyArr(){}
    MyArr(vi &A){
        st = A[0];
        for (int i = 0; i < len(A) - 1; i++){
            bef[A[i + 1]] = A[i];
            aft[A[i]] = A[i + 1];
        }
        back = A.back();
    }

    void init(vi &A){
        st = A[0];
        for (int i = 0; i < len(A) - 1; i++){
            bef[A[i + 1]] = A[i];
            aft[A[i]] = A[i + 1];
        }
        back = A.back();
    }

    void init(CapArr<int, 2500> &A){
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

    void swap(int x, int y){
        if (x != st) aft[bef[x]] = y;
        if (y != st) aft[bef[y]] = x;
        if (x != back) bef[aft[x]] = y;
        if (y != back) bef[aft[y]] = x;

        if (x == st) st = y;
        else if (y == st) st = x;
        if (y == back) back = x;
        else if (x == back) back = y;
        swap(bef[x], bef[y]);
        swap(aft[x], aft[y]);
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

    void insert(int p, vi &X){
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

    void erase_insert(int x, int y, vi &X){
        assert(X[0] == x);
        assert(X.back() == y);
        for (int i = 0; i < len(X) - 1; i++){
            bef[X[i + 1]] = X[i];
            aft[X[i]] = X[i + 1];
        }
    }

    void erase_insert(int x, int y, const CapArr<int, 120> &X){
        // assert(X.arr[0] == x);
        // assert(X.back() == y);
        for (int i = 0; i < X.sz - 1; i++){
            bef[X.arr[i + 1]] = X.arr[i];
            aft[X.arr[i]] = X.arr[i + 1];
        }
    }

    const int nxt(const int& x){
        if (x == back) return -1;
        return aft[x];
    }
    const int prev(const int& x){
        if (x == st) return -1;
        return bef[x];
    }

};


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

    const T back(){return arr[sz - 1];}
    const int size()const{return sz;}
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

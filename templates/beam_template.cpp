// (◕ᴗ◕✿)

// #pragma GCC target("avx2")
#pragma GCC optimize("O3")
#pragma GCC optimize("unroll-loops")
#include <bits/stdc++.h>
#define rep(i, n) for (ll i = 0; i < (n); i++)
#define srep(i, s, n) for (ll i = s; i < (n); i++)
#define len(x) ((int)(x).size())
#define all(x) (x).begin(), (x).end()
using namespace std;
template<typename T> using vc = vector<T>;
template<typename T> using vv = vc<vc<T>>;
template<typename T> using vvv = vv<vc<T>>;
using vi = vc<int>;using vvi = vv<int>; using vvvi = vv<vi>;
using ll = long long;using vl = vc<ll>;using vvl = vv<ll>; using vvvl = vv<vl>;
using ld = long double; using vld = vc<ld>; using vvld = vc<vld>; using vvvld = vc<vvld>;
using uint = unsigned int;
using ull = unsigned long long;
const ld pi = acos(-1.0);
const int inf = 0x3f3f3f3f;
const ll INF = 0x3f3f3f3f3f3f3f3f;
// const ll mod = 1000000007;
const ll mod = 998244353;
inline bool inside(ll y, ll x, ll H, ll W) {return 0 <= (y) and (y) < (H) and 0 <= (x) and (x) < (W); }

#define debug(var) do { cerr << #var << " :\n"; view(var); } while(0)
template<typename T>void view(const T& e) {cerr << e;}
template<typename T1, typename T2>void view(const pair<T1, T2>& p) {cerr << "{" << p.first << ", " << p.second << "}";}
template<typename T>void view(const vc<T>& v) {for (const auto& e : v) {view(e);cerr << " ";} cerr << endl;}
template<typename T>void view(const vv<T>& vv) {for (const auto& v : vv) {view(v);cerr << " ";} cerr << endl;}
template<typename T>void view(const set<T>& s) {for (const auto& e : s) {view(e);cerr << " ";} cerr << endl;}
template<typename T>void view(const unordered_set<T>& s) {for (const auto& e : s) {view(e);cerr << " ";} cerr << endl;}
template<typename T1, typename T2>void view(const map<T1, T2>& mp){for (const auto& e : mp) {view(e);cerr << " ";} cerr << endl;}

#define DEBUG

#ifdef DEBUG
constexpr bool DEBUGMODE = true;
#else
constexpr bool DEBUGMODE = false;
#endif

ofstream wrt;
string outputfile = "output.txt", inputfile = "input.txt";


unsigned int randxor(){
    static unsigned int x = 123456789, y = 362436069, z = 521288629, w = 88675123;
    unsigned int t;
    t = (x ^ (x << 11)); x = y; y = z; z = w; return w = (w ^ (w >> 19)) ^ (t ^ (t >> 8));
}
int randint(int a, int b) {return(a + randxor() % (b - a));}

using innt = int16_t;

//variable
constexpr int TIME_LIMIT = 1990;
constexpr int PoolSize = 5e5;
constexpr int HashMapLen = 1e7 + 1;
constexpr int BEAM_WIDETH = 500;
constexpr int TURN = 90;

struct Timer {
    public:
        Timer(int limit){
            start = chrono::high_resolution_clock::now();
            goal = start + chrono::milliseconds(limit);
        }

        inline double rate(){
            return (chrono::high_resolution_clock::now() - start).count() / (double)(goal - start).count();
        }

        inline int get_time(){return (chrono::high_resolution_clock::now() - start).count() / 1e6;}

    private:
        chrono::high_resolution_clock::time_point start;
        chrono::high_resolution_clock::time_point goal;  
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

struct Action {
    int h;
    Action(){
    }
    Action(){}
    
    void decode(){
    }
};

struct State {
    innt score;
    uint32_t hash;
    CapArr<Action, TURN> operation;
    void operator=(const State& other){
        score = other.score;
        hash = other.hash;
        operation.copy<TURN>(other.operation);
    }
    friend bool operator>(const State& u, const State& v){return u.score > v.score;}
    friend bool operator<(const State& u, const State& v){return u.score < v.score;}
};

struct Node {
    int score;
    int idx;
    Node(){}
    Node(int score, int idx) : score(score), idx(idx){}
    friend bool operator>(const Node& u, const Node& v){return u.score > v.score;}
    friend bool operator<(const Node& u, const Node& v){return u.score < v.score;}
    friend bool operator>=(const Node& u, const Node& v){return u.score >= v.score;}
    friend bool operator<=(const Node& u, const Node& v){return u.score <= v.score;}
};

template<class T> struct BeamQueue { // score を最小化
    public : 
        BeamQueue() {}

        T operator[](int i)const{return q[i];}

        inline void push(const T x) {
            if (q.size() < sz) {
                q.push_back(x);
                int id = q.size() - 1;
                while (id > 0) {
                    int parent = (id - 1) / 2;
                    if (q[parent] >= q[id]) break;
                    swap(q[parent], q[id]);
                    id = parent;
                }
            }else if (x < q[0]) {
                q[0] = x;
                int id = 0;
                while (true) {
                    int left = 2 * id + 1;
                    int right = 2 * id + 2;
                    int largest = id;
    
                    if (left < q.size() && q[left] > q[largest]) largest = left;
                    if (right < q.size() && q[right] > q[largest]) largest = right;
    
                    if (largest == id) break;
                    swap(q[id], q[largest]);
                    id = largest;
                }
            }
        }

        void clear(){q.clear();}

        int size()const{return len(q);}
        
    private :
        CapArr<T, BEAM_WIDETH> q;
};

template<class T> struct BeamQueue { // score を最大化
    public : 
        BeamQueue() {}

        T operator[](int i)const{return q[i];}

        void push(const T& x) {
            if (q.size() < BEAM_WIDETH) {
                q.push_back(x);
                int id = q.size() - 1;
                while (id > 0) {
                    int parent = (id - 1) / 2;
                    if (q[parent] <= q[id]) break;
                    swap(q[parent], q[id]);
                    id = parent;
                }
            } else if (x > q[0]) {
                q[0] = x;
                int id = 0;
                while (true) {
                    int left = 2 * id + 1;
                    int right = 2 * id + 2;
                    int smallest = id;
    
                    if (left < q.size() && q[left] < q[smallest]) smallest = left;
                    if (right < q.size() && q[right] < q[smallest]) smallest = right;
    
                    if (smallest == id) break;
                    swap(q[id], q[smallest]);
                    id = smallest;
                }
            }
        }

        void clear(){q.clear();}

        int size()const{return len(q);}

    private :
        CapArr<T, BEAM_WIDETH> q;
};

template <class Key, class T>
struct HashMap {
    public:
        explicit HashMap() {
            memset(valid_, 0, HashMapLen);
            // rep(i, HashMapLen) valid_[i] = false;
        }

        // 戻り値
        // - 存在するならtrue、存在しないならfalse
        // - index
        inline pair<bool,int> get_index(Key key) const {
            Key i = key % HashMapLen;
            while (valid_[i]) {
                if (data_[i].first == key) {
                    return {true, i};
                }
                if (++i == HashMapLen) {
                    i = 0;
                }
            }
            return {false, i};
        }

        // 指定したindexにkeyとvalueを格納する
        void set(int i, Key key, T value) {
            valid_[i] = true;
            data_[i] = {key, value};
        }

        // 指定したindexのvalueを返す
        T get(int i) const {
            return data_[i].second;
        }

    private:
        bool valid_[HashMapLen];
        pair<Key,T> data_[HashMapLen];
};

HashMap<uint32_t, int> beam_hashs;
BeamQueue<Node> Queue[TURN];
State ObjectPool[PoolSize];
int PoolIdx = 0;

CapArr<Action, TURN> ans;

struct Solver{

    void input(){
        if (DEBUGMODE){
            ifstream in(inputfile);
            cin.rdbuf(in.rdbuf());
        }else{
        }
    }
    
    void init(){
        ObjectPool[PoolIdx].score = 0, ObjectPool[PoolIdx].hash = 0;
        Queue[0].push({ObjectPool[PoolIdx].score, PoolIdx});
        PoolIdx++;
    }

    void output(){
        if (DEBUGMODE){
        }else{
        }
    }

    inline bool transition(State &s, int turn){
        if (true){
            ans.copy(s.operation);
            return true;
        }
        return false;
    }

    void beam(Timer &timer){
        rep(turn, TURN){
            // cerr << turn << " " << len(Queue[turn]) << endl;
            rep(i, len(Queue[turn])){
                auto x = Queue[turn][i];
                // if (i < 10) cerr << (int)(x.score) << " ";
                if (transition(ObjectPool[x.idx], turn)) return;
            }
            // cerr << endl;
        }
    }

    void run(){
        Timer timer(TIME_LIMIT);
        input();
        init();
        beam(timer);
        output();
    }
};

int main(){
    wrt.open(outputfile, ios::out);
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);
    Solver solver;
    solver.run();
    wrt.close();
    return 0;
}

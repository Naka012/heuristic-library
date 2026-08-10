// (⁠◕⁠ᴗ⁠◕⁠✿⁠)
 
#include <bits/stdc++.h>
#define rep(i, n) for (ll i = 0; i < (n); i++)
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
inline bool inside(long long y, long long x, long long H, long long W) {return 0 <= (y) and (y) < (H) and 0 <= (x) and (x) < (W); }

#define debug(var)  do{std::cout << #var << " : \n";view(var);}while(0)
template<typename T> void view(T e){cout << e << endl;}
template<typename T> void view(const vc<T>& v){for(const auto& e : v){ cout << e << " "; } cout << endl;}
template<typename T> void view(const vv<T>& vv){ for(const auto& v : vv){ view(v); } }

struct UnionFind {
    public : 
        UnionFind(int n) : _n(n + 1){
            root = vi(_n, -1);
        }

        int find(int x){
            if (root[x] < 0) return x;
            return root[x] = find(root[x]);
        }

        void unite(int a, int b){
            a = find(a); b = find(b);
            if (a == b) return;
            if (size(a) < size(b)) swap(a, b);
            root[a] += root[b];
            root[b] = a;
        }
        
        bool same(int a, int b){
            return find(a) == find(b);
        }

        int size(int a){
            return -root[find(a)];
        }

        vvi groups(){
            vi leader_buf(_n), group_size(_n);
            for (int i = 0; i < _n; i++) {
                leader_buf[i] = find(i);
                group_size[leader_buf[i]]++;
            }
            vvi result(_n);
            for (int i = 0; i < _n; i++) {
                result[i].reserve(group_size[i]);
            }
            for (int i = 0; i < _n; i++) {
                result[leader_buf[i]].push_back(i);
            }
            result.erase(
                remove_if(result.begin(), result.end(), [&](const vi& v) { return v.empty(); }), result.end());
            return result;
        }
    private :
        int _n;
        vi root;
};

int main(){
    vi can_del;

    for (int cm = 0; cm < (1 << 9) - 1; cm++) if ((cm >> 4) & 1){
        int cmb = cm, p = 0;
        map<int, int> id;
        rep(i, 9) if ((~cmb >> i) & 1){
            id[i] = p;
            p++;
        }
        UnionFind bef(len(id)), aft(len(id));
        rep(i, 9) if ((~cmb >> i) & 1){
            if (i + 3 < 9 && (~cmb >> (i + 3)) & 1) bef.unite(id[i], id[i + 3]);
            if ((i + 1) % 3 && i + 1 < 9 && (~cmb >> (i + 1)) & 1) bef.unite(id[i], id[i + 1]);
        }
        cmb ^= (1 << 4);
        rep(i, 9) if ((~cmb >> i) & 1){
            if (i + 3 < 9 && (~cmb >> (i + 3)) & 1) aft.unite(id[i], id[i + 3]);
            if ((i + 1) % 3 && i + 1 < 9 && (~cmb >> (i + 1)) & 1) aft.unite(id[i], id[i + 1]);
        }
        if (len(bef.groups()) == len(aft.groups())){
            rep(i, 9){
                cout << (cmb >> i & 1);
                if(i % 3 == 2) cout << endl;
            }
            cout << endl;
            can_del.push_back(cm);
        }
    }
    auto print = [&](int i){
        int mp = can_del[i];
        rep(i, 3){
            rep(j, 3) cout << ((mp >> (3 * i + j)) & 1) << " ";
            cout << endl;
        }
    };
    cout << len(can_del) << endl;
    for (auto x : can_del) cout << x << ", ";
    cout << endl;
}

//空いているマス -> 1 else -> 0として、真ん中のマスを連結状態を保ったまま削除可能かどうか
set<int> can_del = {18, 19, 22, 23, 24, 25, 27, 28, 29, 31, 48, 49, 52, 53, 54, 55, 63, 82, 83, 86, 87, 88, 89, 91, 92, 93, 95, 112, 113, 116, 117, 118, 119, 127, 144, 145, 148, 149, 208, 209, 212, 213, 216, 217, 219, 220, 221, 223, 255, 274, 275, 278, 279, 280, 281, 283, 284, 285, 287, 304, 305, 308, 309, 310, 311, 319, 338, 339, 342, 343, 344, 345, 347, 348, 349, 351, 368, 369, 372, 373, 374, 375, 383, 400, 401, 404, 405, 432, 433, 436, 437, 438, 439, 447, 464, 465, 468, 469, 472, 473, 475, 476, 477, 479, 496, 497, 500, 501, 502, 503, 504, 505, 507, 508, 509, 510, 511};

// (⁠◕⁠ᴗ⁠◕⁠✿⁠)

#pragma GCC target("avx2")
#pragma GCC optimize("O3")
#pragma GCC optimize("unroll-loops")
#include <bits/stdc++.h>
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
inline bool inside(long long y, long long x, long long H, long long W) {return 0 <= (y) and (y) < (H) and 0 <= (x) and (x) < (W); }

#define debug(var)  do{std::cout << #var << " : \n";view(var);}while(0)
template<typename T> void view(T e){cout << e << endl;}
template<typename T> void view(const vc<T>& v){for(const auto& e : v){ cout << e << " "; } cout << endl;}
template<typename T> void view(const vv<T>& vv){ for(const auto& v : vv){ view(v); } }

ofstream wrr;
string fl = "datas001.txt";

#define DEBUG

#ifdef DEBUG
constexpr bool DEBUGMODE = true;
#else
constexpr bool DEBUGMODE = false;
#endif

ofstream writing;
string filename = "output.txt", inp = "input.txt";

vc<pair<int, ll>> scores;

int caseid = 0;

using namespace std::chrono;
inline double get_time_sec(void){
    return static_cast<double>(duration_cast<nanoseconds>(steady_clock::now().time_since_epoch()).count())/1000000000;
}

void run(){

}

void clears(){
}

int main(){
	ios::sync_with_stdio(false);
    cin.tie(nullptr);
    rep(i, 100){
        caseid = i;
        cout << i << endl;
        clears();
        inp = "input/0";
        if (i < 10) inp += '0';
        if (i < 100) inp += '0';
        inp += to_string(i);
        inp += ".txt";
        ifstream in(inp);
        cin.rdbuf(in.rdbuf());
        string filename = "outputs/D";
        if (i % 10 && i != 77) filename = "outputs/_";
        else{
            filename += to_string(i);
        }
        filename += ".txt";
        run();
    }
    wrr.open(fl, ios::out);
    ll ave = 0, dave = 0;
    for (auto [x, id] : scores){
        if (id < 10) wrr << 0;
        wrr << id << " " << x << endl;
        ave += x;
        dave += x * x;
    }
    ld ss = sqrtl(dave / (ld)(len(scores) - (ave / (ld)(len(scores))) * (ave / (ld)(len(scores)))));
    wrr << "average : " << ave / (len(scores)) << endl;
    wrr << "s       : " << ss << endl;
    wrr.close();
}

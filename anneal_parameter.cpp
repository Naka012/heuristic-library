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

#define debug(var)  do{std::cout << #var << " : \n";view(var);}while(0)
template<typename T> void view(T e){cout << e << endl;}
template<typename T> void view(const vc<T>& v){for(const auto& e : v){ cout << e << " "; } cout << endl;}
template<typename T> void view(const vv<T>& vv){ for(const auto& v : vv){ view(v); } }

#define DEBUG

#ifdef DEBUG
constexpr bool DEBUGMODE = true;
#else
constexpr bool DEBUGMODE = false;
#endif

ofstream writing;
string outputfile = "output.txt", inputfile = "input.txt";
const int case_number = 50;

using namespace std::chrono;
inline double get_time_sec(void){
    return static_cast<double>(duration_cast<nanoseconds>(steady_clock::now().time_since_epoch()).count())/1000000000;
}

unsigned int randxor(){
    static unsigned int x = 123456789, y = 362436069, z = 521288629, w = 88675123;
    unsigned int t;
    t = (x ^ (x << 11)); x = y; y = z; z = w; return w = (w ^ (w >> 19)) ^ (t ^ (t >> 8));
}
int randint(int a, int b) {return(a + randxor() % (b - a));}

struct parameter{

};

struct solver{
    const double start_tmp = 200;
    const double goal_tmp = 0;
    const double time_start = get_time_sec();
    const double time_goal = 0.95;

    solver(const parameter& p){};

    int input(){
        if (DEBUGMODE){
            ifstream in(inputfile);
            cin.rdbuf(in.rdbuf());

        }else{

        }
        return 0;
    }

    void output(){
    }

    int solve(){

    }

};

double multitest(parameter &parameter){
    double sm = 0;
    rep(i, case_number){
        //
        inputfile = "input/";
        string nm = to_string(i);
        while (len(nm) < 2) nm = '0' + nm;
        inputfile += nm;
        inputfile += ".txt";
        //
        solver solver(parameter);
        sm += solver.solve();
    }
    return sm;
}

parameter change(parameter &parameter){

}

parameter solve(){
    const double start_tmp = 90;
    const double goal_tmp = 0;
    const double time_start = get_time_sec();
    const double time_goal = 1.98;
    double tmp = start_tmp;
    int roop = 0;
    ll best_score = 0, last_score;
    parameter last_parameter, best_parameter;
    while (true){
        roop++;
        auto parameter = change(last_parameter);
        int score = multitest(parameter);
        if (last_score < score){
            last_score = score;
            last_parameter = parameter;
            if (best_score < score){
                best_score = score;
                best_parameter = parameter;
            }
        }else if (exp((score - last_score) / tmp) > randxor() % inf / (double)inf){
            last_score = score;
            last_parameter = parameter;
        }else{
        }
        if (roop % 1000 == 0){
            // if (DEBUGMODE && roop % 1000 == 0) output();
            double time_nw = get_time_sec();
            tmp = start_tmp + (goal_tmp - start_tmp) * (time_nw - time_start) / time_goal;
            if (time_nw - time_start > time_goal){
                // = best
                break;
            }
        }
    }
}

void output(parameter &parameter){

}

int main(){
    writing.open(outputfile, ios::out);
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);
    auto best = solve();
    output(best);
    writing.close();
    return 0;
}

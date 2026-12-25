// https://github.com/Naka012/heuristic-library/blob/main/templates/AI_template.cpp

// (◕ᴗ◕✿)

#pragma GCC optimize("O3")
#pragma GCC optimize("unroll-loops")
#include <bits/stdc++.h>
using namespace std;

unsigned int randxor(){
    static unsigned int x = 123456789, y = 362436069, z = 521288629, w = 88675123;
    unsigned int t;
    t = (x ^ (x << 11)); x = y; y = z; z = w; return w = (w ^ (w >> 19)) ^ (t ^ (t >> 8));
}
int randint(int a, int b) {return(a + randxor() % (b - a));}

struct Timer {
    public:
        Timer(int limit){
            start = chrono::steady_clock::now();
            goal = start + chrono::milliseconds(limit);
        }

        inline double rate(){
            return (chrono::steady_clock::now() - start).count() / (double)(goal - start).count();
        }

        inline int get_time(){return chrono::duration_cast<chrono::milliseconds>(chrono::steady_clock::now() - start).count();}

    private:
        chrono::steady_clock::time_point start;
        chrono::steady_clock::time_point goal;  
};

//variable
constexpr int TIME_LIMIT = 1990;

struct Solver{
    void input(){
    }

    void init(){
    }

    void output(){
    }

    void run(){
        Timer timer(TIME_LIMIT);
        input();
        init();
        output();
    }
};

int main(){
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);
    Solver solver;
    solver.run();
    return 0;
}

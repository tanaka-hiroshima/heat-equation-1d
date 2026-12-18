#include <cmath>
#include <iostream>
#include <fstream>
#include <vector>
#include <algorithm>

//N と r を受けって、最大誤差を返す関数
double  solve(int N, double r){
    const double pi = 3.141592653589793238;
    const double alpha = 1.0; //熱拡散率
    const double t_end = 0.1; //計算終了時刻

    const double dx = 1.0 / (N - 1);
    const double dt = r * dx * dx / alpha;
    const int nsteps = static_cast<int>(std::round(t_end / dt));

    //初期条件
    std::vector<double> T(N), Tnew(N);

    for(int i = 0; i < N; i ++) T[i] = std::sin(pi * i * dx) + 0.5 * std::sin(3 * pi * i * dx);

    //時間発展
    for(int n = 0; n < nsteps; n ++){
        for(int i = 1; i < N - 1; i ++){
            Tnew[i] = T[i] + r * (T[i + 1] - 2 * T[i] + T[i - 1]);
        }
        Tnew[0] = 0.0;          //境界条件
        Tnew[N - 1] = 0.0;
        T = Tnew;
    }

    //誤差の計算
    const double t = nsteps * dt;
    double max_err = 0.0;

    //誤差の計算
    for(int i = 0; i < N; i ++){
        double x = i * dx;
        double exact = std::exp(-alpha * pi * pi * t) * std::sin(pi * x) + 0.5 * std::exp(-9 * alpha * pi * pi * t) * std::sin(3 * pi * x);
        max_err = std::max(max_err, std::abs(T[i] - exact));
    }
    return max_err;
}

int main(){
    std::vector<int> Ns = {11, 21, 41, 81, 161};
    double r;
    std::cout << "r を入力してください\n";
    std::cin >> r;

    std::ofstream ofs("convergence.csv");
    ofs << "N,dx,error\n";

    for (int N: Ns){
        double dx = 1.0 / (N - 1);
        double error = solve(N, r);
        ofs << N << "," << dx << "," << error << "\n";
        std::cout << "N = " << N << ", dx = " << dx << ", error = " << error << "\n";
    }

    return 0;
}
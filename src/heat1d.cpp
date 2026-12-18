// 1次元熱伝導方程式 dT/dt = alpha * d^2T/dx^2 を陽解法(FTCS)で解く
// 区間 [0,1]、両端 T=0、初期条件 T(x,0)=sin(pi x)
// 厳密解 T(x,t) = exp(-alpha*pi^2*t) * sin(pi x)
#include <cmath>
#include <fstream>
#include <iostream>
#include <vector>

int main() {
    const double pi = 3.14159265358979323846;
    const double alpha = 1.0;   // 熱拡散率
    const int N = 51;           // 格子点の数
    const double r = 0.4;       // r = alpha*dt/dx^2 (0.5以下で安定)
    const double t_end = 0.1;   // 計算終了時刻

    const double dx = 1.0 / (N - 1);
    const double dt = r * dx * dx / alpha;
    const int nsteps = static_cast<int>(std::round(t_end / dt));

    // 初期条件
    std::vector<double> T(N), Tnew(N);
    for (int i = 0; i < N; ++i) T[i] = std::sin(pi * i * dx);

    // 時間発展
    for (int n = 0; n < nsteps; ++n) {
        for (int i = 1; i < N - 1; ++i) {
            Tnew[i] = T[i] + r * (T[i + 1] - 2.0 * T[i] + T[i - 1]);
        }
        Tnew[0] = 0.0;      // 境界条件
        Tnew[N - 1] = 0.0;
        T = Tnew;
    }

    // 結果の出力と誤差の計算
    const double t = nsteps * dt;
    std::ofstream ofs("result.csv");
    ofs << "x,T_num,T_exact\n";
    double max_err = 0.0;
    for (int i = 0; i < N; ++i) {
        double x = i * dx;
        double exact = std::exp(-alpha * pi * pi * t) * std::sin(pi * x);
        max_err = std::max(max_err, std::abs(T[i] - exact));
        ofs << x << "," << T[i] << "," << exact << "\n";
    }

    std::cout << "N = " << N << ", dt = " << dt << ", steps = " << nsteps
              << ", t = " << t << "\n";
    std::cout << "最大誤差 = " << max_err << "\n";
    return 0;
}

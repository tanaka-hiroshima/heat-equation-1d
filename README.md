\# 1次元熱伝導方程式ソルバ(C++)



1次元熱伝導方程式を差分法(FTCS法)で解くC++プログラムです。

厳密解と比較して誤差を評価し、格子を細かくすると誤差が理論通りに減ること(2次精度)を確かめました。



\## 解いている問題



$$

\\frac{\\partial T}{\\partial t} = \\alpha \\frac{\\partial^2 T}{\\partial x^2}, \\qquad 0 < x < 1

$$



\- 境界条件:$T(0, t) = T(1, t) = 0$(両端の温度を0に固定)

\- 初期条件:$T(x, 0) = \\sin(\\pi x)$

\- 厳密解:$T(x, t) = e^{-\\alpha \\pi^2 t} \\sin(\\pi x)$



\## 数値計算の手法



時間に前進差分、空間に中心差分を使う陽解法(FTCS法)で計算しています。



$$

T\_i^{n+1} = T\_i^n + r \\left( T\_{i+1}^n - 2T\_i^n + T\_{i-1}^n \\right), \\qquad r = \\frac{\\alpha \\Delta t}{\\Delta x^2}

$$



この方法は $r \\le 1/2$ のときに安定です(フォン・ノイマンの安定性解析による)。

プログラムでは $r = 0.4$ とし、$\\Delta t$ を $r$ から決めています。



\## ファイル構成



```

src/heat1d.cpp              熱伝導方程式を解き、結果を result.csv に出力

src/convergence.cpp         格子を変えて最大誤差を調べ、convergence.csv に出力

scripts/plot.py             計算結果と厳密解を比較するグラフを描く

scripts/plot\_convergence.py 誤差の両対数グラフを描く

figures/                    結果のグラフ

```



\## 実行方法



```

g++ -Wall -O2 -o heat1d src/heat1d.cpp

./heat1d

python scripts/plot.py

```



収束の検証:



```

g++ -Wall -O2 -o convergence src/convergence.cpp

./convergence

python scripts/plot\_convergence.py

```



(Windowsのコマンドプロンプトでは `./heat1d` の代わりに `.\\heat1d` と入力します)



\## 結果



格子点51個、$t = 0.1$ での計算結果(点)と厳密解(線)の比較です。最大誤差は約 $1.7 \\times 10^{-4}$ でした。



!\[計算結果と厳密解の比較](figures/result.png)



\## 精度の検証



初期条件を $\\sin(\\pi x) + 0.5\\sin(3\\pi x)$ とし、格子点の数を変えて最大誤差を調べました。



| 格子点数 N | 格子間隔 Δx | 最大誤差 |

|---|---|---|

| 11 | 0.1 | 4.25e-3 |

| 21 | 0.05 | 1.05e-3 |

| 41 | 0.025 | 2.61e-4 |

| 81 | 0.0125 | 6.52e-5 |

| 161 | 0.00625 | 1.63e-5 |



格子間隔を半分にするごとに誤差が約1/4になり、両対数グラフでは傾き2の直線(破線)とほぼ一致しました。

テイラー展開から予想される2次精度が、実際の計算でも得られていることを確認できました。



!\[格子収束の検証](figures/convergence.png)


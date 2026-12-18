import csv
import matplotlib.pyplot as plt
import numpy

#Pythonはリストの中をまとめて計算できない　例　リスト　÷  2  など
#numpy はこれをすることができる

N, dx, error = [], [], []

#CSVファイルを読み込んでグラフを作成する
with open("convergence.csv") as f:
    for row in csv.DictReader(f):
        N.append(int(row["N"]))
        dx.append(float(row["dx"]))
        error.append(float(row["error"]))

plt.loglog(dx, error, "o-", label="numerical")

dx_arr = numpy.array(dx)
ref = error[0] * (dx_arr / dx_arr[0])**2
plt.loglog(dx_arr, ref, "--", label="slope 2")

plt.xlabel("dx")
plt.ylabel("error")
plt.legend()
plt.savefig("convergence.png", dpi=150)
plt.show()
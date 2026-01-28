import csv
import math
from bisect import bisect_left

csv_path = r"../../document/outros/dados-relatório-circuitoRC.csv"

# Read CSV
times_ms = []
vc = []
with open(csv_path, newline='', encoding='utf-8') as f:
    reader = csv.reader(f)
    header = next(reader)
    for row in reader:
        if not row: 
            continue
        t_ms = int(row[0])
        try:
            vc_val = float(row[2])
        except:
            vc_val = float(row[-1])
        times_ms.append(t_ms)
        vc.append(vc_val)

# Convert to seconds
times_s = [t/1000.0 for t in times_ms]

# Target times
def linspace(a, b, n):
    if n == 1:
        return [a]
    step = (b - a) / float(n - 1)
    return [a + i * step for i in range(n)]

t1 = linspace(0, 60, 20)
t2 = linspace(60, 180, 20)
t3 = linspace(180, 300, 10)
targets = t1 + t2 + t3

# Linear interpolation function
def interp(x, xp, fp):
    # assumes xp sorted
    if x <= xp[0]:
        return fp[0]
    if x >= xp[-1]:
        return fp[-1]
    i = bisect_left(xp, x)
    if xp[i] == x:
        return fp[i]
    x0 = xp[i-1]; x1 = xp[i]
    y0 = fp[i-1]; y1 = fp[i]
    return y0 + (y1-y0)*(x - x0)/(x1 - x0)

# Generate table lines
lines = []
lines.append('| Tempo (s) | Tensão no capacitor (V) |')
lines.append('|---:|---:|')
for t in targets:
    v = interp(t, times_s, vc)
    # Format: time with 2 decimals, V with 3 sig figs -> use 3 decimal places
    lines.append(f'| {t:6.2f} | {v:5.3f} |')

out = '\n'.join(lines)
print(out)

# Also write to file
out_path = r"../../document/outros/dados_Vc_tabela.md"
with open(out_path, 'w', encoding='utf-8') as f:
    f.write('# Tabela: Tensão no capacitor (Vc) vs Tempo (t)\n\n')
    f.write('Observações: pontos reamostrados por interpolação linear a partir de `dados-relatório-circuitoRC.csv`.\n\n')
    f.write(out)

print('\nTabela escrita em:', out_path)

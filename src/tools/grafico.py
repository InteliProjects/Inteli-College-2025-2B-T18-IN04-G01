import pandas as pd
import numpy as np
import matplotlib.pyplot as plt

# Parâmetros Teóricos do Circuito (Extraídos do seu Relatório)
V_fonte = 5.0  
tau_efetiva = 61.54  

file_path = './document/outros/dados-relatório-circuitoRC.csv' 
df = pd.read_csv(file_path)

# ms para s
df['Tempo (s)'] = df['Tempo_ms'] / 1000.0

# Cálculo da Curva Teórica
df['VC Teórica (V)'] = V_fonte * (1 - np.exp(-df['Tempo (s)'] / tau_efetiva))

# Geração da Figura
plt.figure(figsize=(12, 7))

# Gráfico de Dispersão Experimental
plt.scatter(
    df['Tempo (s)'], 
    df['Tensao_Capacitor_V'], 
    label='Dados Experimentais', 
    color='blue', 
    marker='o',
    s=15 
)

# Curva da Função Teórica
plt.plot(
    df['Tempo (s)'], 
    df['VC Teórica (V)'], 
    label=f'Curva Teórica ($\\tau={tau_efetiva}$ s)', 
    color='red', 
    linewidth=2
)

# Configurações de Rótulos e Título
plt.title('Carga do Capacitor em Circuito RC: Comparação Experimental vs. Teórica', fontsize=16)
plt.xlabel('Tempo (s)', fontsize=14)
plt.ylabel('Tensão no Capacitor (V)', fontsize=14)
plt.grid(True, linestyle='--', alpha=0.7)
plt.axhline(V_fonte, color='green', linestyle=':', linewidth=1, label=f'$V_{{fonte}} = {V_fonte}$ V (Teórico)')

# Linha vertical para a Constante de Tempo Teórica
V_tau_teorico = V_fonte * (1 - np.exp(-1))
plt.plot(tau_efetiva, V_tau_teorico, 'rD', markersize=6, label=f'$\\tau_{{teórica}}$ ({tau_efetiva} s)')

plt.legend(fontsize=12, loc='lower right')
plt.xlim(0, df['Tempo (s)'].max() + 10)
plt.ylim(0, V_fonte + 0.5)

# SALVA A IMAGEM NA RAIZ DO PROJETO
plt.savefig('grafico.png', dpi=300, bbox_inches='tight')
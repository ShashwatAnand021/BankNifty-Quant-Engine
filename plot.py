import pandas as pd
import matplotlib.pyplot as plt

try:
    df = pd.read_csv('results/backtest_result.csv')
except FileNotFoundError:
    print("Error: Could not find results/backtest_result.csv. Ensure your C++ engine ran successfully!")
    exit()

df['Datetime'] = pd.to_datetime(df['Date'] + ' ' + df['Time'], format='%d-%m-%Y %H:%M:%S')
df.set_index('Datetime', inplace=True)

fig, (ax1, ax2, ax3, ax4) = plt.subplots(4, 1, figsize=(14, 18), sharex=True)
fig.suptitle('BankNifty Quant Strategy Performance Dashboard', fontsize=18, fontweight='bold')

# price series
ax1.plot(df.index, df['Close'], label='BankNifty Close', color='black', linewidth=0.8)
ax1.set_ylabel('Price (Rs.)')
ax1.set_title('Asset Price Series')
ax1.grid(True, alpha=0.3)
ax1.legend()

# strategy signals
ax2.plot(df.index, df['Position'], label='Position (+1 Long, -1 Short, 0 Flat)', color='blue', drawstyle='steps-post')
ax2.set_ylabel('Position State')
ax2.set_title('Trading Signals')
ax2.set_yticks([-1, 0, 1])
ax2.grid(True, alpha=0.3)
ax2.legend()

# equity curve
ax3.plot(df.index, df['Equity'], label='Portfolio Equity', color='green', linewidth=1.5)
ax3.axhline(100000, color='red', linestyle='--', alpha=0.5, label='Initial Capital')
ax3.set_ylabel('Value (Rs.)')
ax3.set_title('Equity Curve (Inclusive of 0.01% Fees & Slippage)')
ax3.grid(True, alpha=0.3)
ax3.legend()

# drawdown curve
ax4.fill_between(df.index, df['Drawdown'] * -100, 0, color='red', alpha=0.4, label='Drawdown %')
ax4.set_ylabel('Drawdown (%)')
ax4.set_title('Maximum Drawdown Analysis')
ax4.set_xlabel('Time')
ax4.grid(True, alpha=0.3)
ax4.legend()

plt.tight_layout(rect=[0, 0.03, 1, 0.97])
plt.savefig('results/performance_dashboard.png')
print("Dashboard successfully generated: results/performance_dashboard.png")
plt.show()
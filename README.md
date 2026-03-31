
BankNifty Intraday Statistical Arbitrage Engine

Overview
This repository contains a high-performance C++ backtesting engine built to analyze statistical mean-reversion in the BankNifty index. The primary objective of this project is to construct a rigorous, end-to-end quantitative pipeline that tests predictive alpha against the realities of high-frequency execution friction and dynamic market regimes.

Core Engineering Concepts
1. Regime-Aware Data Pipeline: Financial tick data is inherently messy and non-continuous. 
The DataLoader module prioritizes time-series integrity:Look-Ahead Bias Prevention: Implements intra-day forward-filling to synchronize rolling statistical windows with actual chronological time.
Dynamic Regime Adaptation: Instead of blindly clamping major price jumps (which traps the model during macro breakouts), the engine detects legitimate regime shifts (e.g., overnight gaps) and resets statistical windows, ensuring the algorithm adapts to changing market environments.
2. Stationary Signal GenerationThe Strategy module isolates micro-anomalies from macro market trends.
Synthetic Asset Creation: Transforms raw price data into a stationary spread by measuring deviations from a rolling Simple Moving Average (SMA).O(N) Rolling Statistics: Utilizes Welford’s algorithm to calculate dynamic Z-scores instantly across massive datasets.
Conviction & Overshoot: Entries are triggered only at extreme statistical deviations. To combat trading fees, exits require an "overshoot" past the mean rather than a simple reversion to zero.
3. Execution & Friction ModelingThe Backtester module simulates institutional trading constraints to evaluate true expected value (EV).
Dynamic Position Sizing: Capital allocation scales dynamically based on the statistical extremity of the signal (higher conviction = larger allocation).
The "Turnover Tax": The engine applies a strict, percentage-based slippage model to every entry and exit. This serves as a rigorous friction test, demonstrating that high-frequency mean-reversion signals must generate enough average profit per trade to overcome the drag of transaction costs.How to RunThe system uses a Python orchestrator to handle C++ compilation, execution, and downstream visualization.

Requirements: C++ Compiler (g++) Python 3.x
Execution: Open your terminal in the project root directory.
Run as:
"python main.py"

The script will automatically compile the C++ binaries, execute the backtest, print terminal analytics, and generate performance dashboards in the root directory. Granular trade logs are exported to results/backtest_result.csv.

## AI Assistance
Tools used: Gemini 

Used for:
- Accelerating boilerplate class structures and modular file setup.
- Debugging rolling variance implementations.
- Assisting with the matplotlib/visualization layout syntax for the dashboard.

All core strategy design, parameter selection, regime-aware data logic, and the final execution cost analysis were driven and decided independently.
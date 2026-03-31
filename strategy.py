"""
STRATEGY MODULE (C++ Implementation)
-----------------------------------
Location: src/strategy.cpp

Implements the signal generation logic using a rolling Z-score 
of the price-SMA spread. The O(N) rolling variance calculation 
is handled in C++ to ensure the backtest executes in < 30 seconds.
"""
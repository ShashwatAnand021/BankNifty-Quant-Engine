"""
ANALYSIS MODULE (C++ Implementation)
-----------------------------------
Location: src/analysis.cpp

This module performs the statistical validation of the mean-reversion 
relationship. It calculates the Hurst Exponent (H) to ensure the 
spread is stationary (H < 0.5) and uses an Ornstein-Uhlenbeck 
regression to determine the half-life of mean reversion.
"""
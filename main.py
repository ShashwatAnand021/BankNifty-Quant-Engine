import subprocess
import os

def run_pipeline():
    # checking for directory existence
    if not os.path.exists('results'):
        os.makedirs('results')
        print("[Python] Created 'results/' folder.")

    # compiling C++ Engine
    print("[Python] Compiling C++ Quant Engine...")
    compile_cmd = [
        "g++", "-std=c++17", 
        "src/main.cpp", "src/data_loader.cpp", "src/analysis.cpp", 
        "src/strategy.cpp", "src/backtester.cpp", 
        "-o", "quant_engine"
    ]
    
    try:
        subprocess.run(compile_cmd, check=True)
        print("[Python] Compilation successful.")
    except subprocess.CalledProcessError:
        print("[Error] Compilation failed. Check if g++ is installed and files are in src/.")
        return

    # running backtest
    print("[Python] Running Backtest...")
    subprocess.run(["./quant_engine"], check=True)

    # generating plots
    print("[Python] Generating Visualizations...")
    try:
        import backtester
        backtester.generate_dashboard()
    except Exception as e:
        print(f"[Error] Plotting failed: {e}")

if __name__ == "__main__":
    run_pipeline()
#!/bin/bash

set -e

BINANCE_GZ="data/binance-futures_trades_2024_01_01_BTCUSDT.csv.gz"
COINBASE_GZ="data/coinbase_trades_2024_01_01_BTC-USD.csv.gz"

BINANCE_CSV="data/binance-futures_trades_2024-01-01_BTCUSDT.csv"
COINBASE_CSV="data/coinbase_trades_2024-01-01_BTC-USD.csv"

ENGINE_PATH="build/arb_engine"

echo "=== Step 1: Handling Data Decompression ==="

if [ ! -f "$BINANCE_CSV" ]; then
    if [ -f "$BINANCE_GZ" ]; then
        echo "Decompressing Binance Futures data..."
        gunzip -k "$BINANCE_GZ"
    else
        echo "ERROR: Neither $BINANCE_CSV nor $BINANCE_GZ found in data folder!"
        exit 1
    fi
else
    echo "Binance CSV already decompressed."
fi

if [ ! -f "$COINBASE_CSV" ]; then
    if [ -f "$COINBASE_GZ" ]; then
        echo "Decompressing Coinbase data..."
        gunzip -k "$COINBASE_GZ"
    else
        echo "ERROR: Neither $COINBASE_CSV nor $COINBASE_GZ found in data folder!"
        exit 1
    fi
else
    echo "Coinbase CSV already decompressed."
fi

echo "=== Step 2: Verifying Build Executable ==="
if [ ! -f "$ENGINE_PATH" ]; then
    echo "ERROR: Executable not found at $ENGINE_PATH."
    echo "Please build the project first: cd ../build && cmake .. -DCMAKE_BUILD_TYPE=Release && make"
    exit 1
fi
echo "Executable found."

echo "=== Step 3: Launching bit-xmas Arbitrage Engine ==="
echo "Streaming ticks from $BINANCE_CSV and $COINBASE_CSV..."
echo "--------------------------------------------------------"

"$ENGINE_PATH" "$BINANCE_CSV" "$COINBASE_CSV"
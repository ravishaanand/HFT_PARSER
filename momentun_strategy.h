#ifndef MOMENTUM_STRATEGY_H
#define MOMENTUM_STRATEGY_H

extern "C" {
    int execute_momentum_strategy(
        double* bids, int bid_size, double* asks, int ask_size,
        double* bid_volumes, int bid_vol_size, double* ask_volumes, int ask_vol_size,
        double last_order_price, double threshold,
        double* price, double* volume
    );
}

#endif // MOMENTUM_STRATEGY_H

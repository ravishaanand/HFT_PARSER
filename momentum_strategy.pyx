# momentum_strategy.pyx
cimport numpy as np
# Declare that we're exporting a C-compatible function
cdef extern from "math.h":
    double fabs(double x)

cdef double calculate_moving_average(double[:] prices):
    cdef double sum_prices = 0.0
    cdef int n = prices.shape[0]
    cdef int i
    
    for i in range(n):
        sum_prices += prices[i]
    
    return sum_prices / n

cdef double calculate_momentum(double last_order_price, double moving_average):
    return last_order_price - moving_average

cdef double calculate_imbalance(double[:] bid_volumes, double[:] ask_volumes):
    cdef double sum_bid_volumes = 0.0
    cdef double sum_ask_volumes = 0.0
    cdef int i

    for i in range(bid_volumes.shape[0]):
        sum_bid_volumes += bid_volumes[i]
    
    for i in range(ask_volumes.shape[0]):
        sum_ask_volumes += ask_volumes[i]

    return (sum_bid_volumes - sum_ask_volumes) / (sum_bid_volumes + sum_ask_volumes)



# Main strategy function
def call_execute_momentum_strategy(
    np.ndarray[np.double_t, ndim=1] bids,
    int bid_size,
    np.ndarray[np.double_t, ndim=1] asks,
    int ask_size,
    np.ndarray[np.double_t, ndim=1] bid_volumes,
    int bid_vol_size,
    np.ndarray[np.double_t, ndim=1] ask_volumes,
    int ask_vol_size,
    double last_order_price,
    double threshold
):
    # Convert NumPy arrays to memory views
    cdef double[:] bids_view = bids
    cdef double[:] asks_view = asks
    cdef double[:] bid_volumes_view = bid_volumes
    cdef double[:] ask_volumes_view = ask_volumes
     # Calculate moving averages
    cdef double moving_average_bid = calculate_moving_average(bids_view)
    cdef double moving_average_ask = calculate_moving_average(asks_view)
    cdef double moving_average = (moving_average_bid + moving_average_ask) / 2.0

    # Calculate momentum
    cdef double momentum = calculate_momentum(last_order_price, moving_average)

    # Calculate spread and imbalance
    cdef double spread = asks[0] - bids[0]
    cdef double imbalance = calculate_imbalance(bid_volumes_view, ask_volumes_view)

    # Determine trading signal
    if abs(momentum) > threshold:
        if momentum > 0 and spread > 0 and imbalance > 0:
            # Long position
            return 1, asks[0], ask_volumes[0]
        elif momentum < 0 and spread < 0 and imbalance < 0:
            # Short position
            return -1, bids[0], bid_volumes[0]

        # No signal
    return 0, float('nan'), float('nan')



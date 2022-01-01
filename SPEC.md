# MicrostructureX

Local C++20 simulator and replay engine with pybind11, Python API and React. Synthetic research only. No order submission or included commercial feed.

## Acceptance and boundaries

* Generate self-exciting buy/sell marketable lots with exponential Hawkes kernels, seeded thinning and subcritical branching. Verify strict times and clustered event rates. Replay a one-level queue with finite depth. A passive lot fills only after displayed volume ahead trades. Track inventory, fees, spread capture, implementation shortfall versus initial midpoint and signed price impact. Record path snapshots and order flow imbalance. Verify hand-worked fills, P&L and monotone impact.
* Compare inventory-sensitive Avellaneda–Stoikov reservation and finite horizon spread to a symmetric benchmark. Quantize quotes to integer ticks. Show observed execution volume, inventory, rates and a chart. Expose a bounded local command-line adapter for paired LOBSTER message and orderbook CSV. Preserve event ordering and measure best-level order-flow imbalance from price and size changes. Reject mismatched, empty and invalid files. No uploads over HTTP.
* Persist validated numeric settings only in local SQLite. Check origin, conflicts, failed stores and interruption. Verify keyboard, restart, light and dark views, narrow screens and offline operation. Run CTest and pytest. Report measured replay throughput with hardware, sample count, raw samples and percentiles, no production latency inference.
* Pin runtime, compiler tools and dependency locks. MSVC and SDK external prerequisites on Windows. macOS requires Xcode command line tools and native verification. Test clean online and offline copies incl. non-ASCII paths, source integrity and repeatable ZIP.

## Design self-review

A one-level queue cannot predict exchange fills. Fixed depth replenishment and requeueing after quote moves must be explicit. Replay timing should exclude event generation and browser rendering. Real-file measurements are descriptive only. No latency promises.

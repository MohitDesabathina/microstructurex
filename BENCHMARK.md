# Local benchmark

Run .venv/Scripts/python.exe scripts/measure.py after setup. Windows x64, Intel64 Family 6 Model 151 Stepping 5, 12 logical CPUs, MSVC 19.52.37032 Release. 30 passes of 500,000 events on the same seed 18 tape. Linear p50 36.64 ms (13.65 million events/s), p95 81.39 ms and p99 102.02 ms. Includes Python boundary and snapshots, excludes generation, browser and I/O. See docs/raw.json. No exchange latency inference.

The measurement script overwrites the [committed sample](docs/raw.json). Run it in a separate working copy to preserve the original measurements for comparison.

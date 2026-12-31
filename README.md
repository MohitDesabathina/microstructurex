# MicrostructureX

A C++ simulator generates clustered buy and sell events with two Hawkes processes. The Python analysis tracks inventory and drawdown across the full replay, even when the chart samples only a subset of events.

[Implementation](flow.hpp) · [Tests](tests/test_engine.py) · [Specification](SPEC.md) · [Screenshot](docs/light.png) · [CI runs](https://github.com/MohitDesabathina/microstructurex/actions/workflows/ci.yml)

[Regression test](https://github.com/MohitDesabathina/microstructurex/blob/3175c7c8b3590a21186c3f7e414a9c10c7ff743a/tests/test_engine.py#L4) · Replay the same event stream twice and reconcile profit against spread, fees and inventory changes.

> **Project history.** Published on GitHub in December 2026. The commit history includes reconstructed milestones. [Development notes](STATUS.md) explain the dates and the scope of the tests.

Inventory risk uses every replay event. Drawdown starts from zero and reports the first worst loss from a prior high. Peak position is in absolute lots. Export includes calculated inputs, exact statistics and sampled chart points. Rebuild the native module and UI after updating. Synthetic fills omit liquidation and exchange latency.

## Local installation

On Windows x64 run setup.bat online then run.bat. Open http://127.0.0.1:8818/ and stop with Ctrl+C. Run verify.bat fast or verify.bat full. For macOS use sh setup.sh online, sh run.sh and sh verify.sh full. Both macOS targets are unverified and depend on compatible wheels. Full checks require Chrome for the DevTools pipe. Node 24.22.3 and the browser build dependencies are installed locally by setup.

For offline setup copy .tools/cache/runtime and .tools/cache/wheels, the Node distribution archive in .tools and .tools/npm/_cacache from a verified installation on the same platform into matching paths in a fresh extraction and pass offline to setup. Setup verifies the archive before extraction, builds a virtual environment and installs from a hash-locked wheel cache. Run the PowerShell 7 release script from the project directory with -Online -StageBase followed by a short existing staging path for clean source checks. It retains fresh installations, stage logs and hashes under .runtime.

Only save synthetic settings. Settings live in .runtime/scenario.db. Keep the loopback server private. Anyone with local access can modify settings. If a save conflicts, reload before retrying. Preserve a damaged settings file and use a fresh directory for recovery.

## Experiment

Requires VS C++ x64 Build Tools, Windows SDK and vswhere on Windows, or Xcode command line tools on macOS. Setup builds the extension in .runtime/native. Run native.bat again after native edits on Windows. Verify runs CTest and pytest.

A branch fraction below one determines excitation after aggressive arrivals. A one-lot passive quote loses its queue on a price change or fill. Qualifying arrivals within 1.5 ticks consume volume ahead. Excess size after filling one lot is discarded. Adaptive quotes use a rolling ten-second cycle, normalized variance and intensity slope one, then tick rounding. Risk zero selects symmetric quotes. Midpoint impact is proportional to signed square root of trade size. Shortfall is measured against the initial midpoint, fees included. Net inventory is marked without liquidation.

For local paired headerless LOBSTER data run .venv/Scripts/python.exe engine.py messages.csv orderbook.csv. Use event types 1–5 only, six message fields and up to 50 levels in repeated ask price, ask size, bid price, bid size order. Only the best level enters OFI. Halt and auction messages are rejected. This reports signed executions and OFI separately from the simulated fill model.

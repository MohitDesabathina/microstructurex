# Development notes

GitHub records December 30, 2026 (UTC) as the creation date of this repository. Earlier commit dates include reconstructed milestones and cannot establish the original development timeline.

OpenAI Codex assisted with documentation and CI configuration. See the [workflow](.github/workflows/ci.yml) for the checks it runs and [GitHub Actions](https://github.com/MohitDesabathina/microstructurex/actions/workflows/ci.yml) for results by commit. The [benchmark notes](BENCHMARK.md) describe the available measurements.

## Historical log

The entries below retain the original build notes. Pending tasks, local paths and packaging results reflect those runs. Some referenced files are outside this repository. Follow the [README](README.md) for current instructions.

# 18 · Building

Read approval row and portfolio. Checked for an existing project and completed the design self-review. Reusing platform tooling with isolated caches.

## Integrated checks

verify.bat full exited 0 with seven Python tests and one native CTest across the two suites, eight total tests, including API validation, numerical invariants, settings corruption, contention and interrupted transactions. Chrome launched the real app twice and confirmed persisted keyboard edits. Inspected light desktop and dark mobile views from browser-kpe1os1h. scripts/audit.py and npm audit reported zero findings. Retain the Starlette deprecation warning for the test client. Native CTest 1/1 and six initial Python tests passed.

## Packaging correction 1

Clean online setup in r-29d20900f5 exited 1 after 226850 ms. FindPython failed on development paths in online café. Use MSVC with relative include and library paths and the same CTest binary on Windows. macOS retains CMake.

Native retry passed CTest 1/1 and a Python replay with 6121 fills in the same online café folder. Route the import library and export table into .runtime as well.

## Next action

Run scripts/release.ps1 -Online -StageBase ../../.. and compare the extracted copies. Hold for independent review.

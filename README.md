
# UDS Robot Framework Bench + CI Artifacts

This repository provides a **Robot Framework** test bench for UDS flows and a **CI pipeline** that:

- builds a tiny **UDS CLI (mock backend)** for deterministic tests,
- runs Robot suites (session, basic flows),
- collects and uploads **artifacts** (Robot report/log + CSV/HTML summary).

> The mock backend is used to keep CI fully portable. You can point the same suites at a real SocketCAN setup later.

## Layout
```
UDS_RF_Bench_CI/
  bench/uds_bench/         # Minimal C UDS CLI with mock backend
  robot/
    resources/keywords.robot
    suites/basic_smoke.robot
  scripts/summarize.py     # Parse Robot output.xml → CSV + HTML summary
  .github/workflows/ci.yml # GitHub Actions workflow
  requirements.txt         # robotframework
  README.md
```

## Local run
```bash
# Build uds-cli (mock)
cmake -S bench/uds_bench -B build && cmake --build build

# Install Robot
python3 -m pip install -r requirements.txt

# Run Robot suites
robot -d artifacts -v UDS_CLI:$(pwd)/build/uds-cli robot/suites

# Summarize
python3 scripts/summarize.py artifacts/output.xml artifacts/summary.csv artifacts/summary.html
```

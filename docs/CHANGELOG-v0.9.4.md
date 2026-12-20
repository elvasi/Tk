# Tk v0.9.4 — Performance & Self-Hosting Foundations

## Added

- Same-kernel CPU scaling benchmarks at 50M and 200M iterations, alongside
  existing 100M and 500M workloads. Each validates its expected checksum.
- Minimal startup executable benchmark.
- `make benchmark-scaling` for three ordered runs across all four loop sizes.
- `make benchmark-startup` for 20 minimal process launches.
- Windows high-resolution startup, RAM sampling and OS-level SSD measurement
  instructions.
- First Tk-written compiler-front-end component: `compiler/keyword_table.tk`,
  with stable IDs for the ten current bootstrap grammar words and a self-test.
- Self-hosting progress document with explicit missing language prerequisites.

## Fixed / clarified

- Startup measurements are separated from throughput benchmarks.
- Same-kernel scaling now gives more data points to detect non-linear results.
- Resource tests explicitly distinguish Tk capabilities from OS-level
  observation; no false claim of Tk heap, filesystem or GPU support.

## Not implemented

- No compiler C source changes.
- No self-hosted lexer/parser/compiler yet.
- No arrays, maps, file APIs, module loader or Tk heap allocator.
- No Tk GPU compute backend.
- The current native backend still emits temporary C and invokes the host
  compiler. This remains a temporary bootstrap dependency.

## Verification

The package was tested in the Linux release-build environment. Windows/MSYS2
verification is required for the user machine before release acceptance.

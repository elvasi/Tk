# Tk v0.9.4 performance methodology

## New same-kernel scaling points

The CPU recurrence is now tested at 50M, 100M, 200M and 500M iterations.
All four programs use the same arithmetic and verify known checksums:

| Iterations | Expected checksum |
|---:|---:|
| 50,000,000 | 727957081 |
| 100,000,000 | 693254419 |
| 200,000,000 | 1007278496 |
| 500,000,000 | 573069638 |

Use `make benchmark-scaling` for three ordered runs at each size. The goal is
to inspect scaling and variability, not to claim an absolute speed score.

## Startup

`bench/startup.tk` is a minimal process that prints one marker and exits.
Use `make benchmark-startup` for 20 launches. MSYS2's `time` often rounds
sub-10ms values to `0.00`; use the Windows high-resolution PowerShell
Stopwatch procedure in `bench/WINDOWS_RESOURCE_TESTS.md` for useful aggregate
startup measurements.

## Resource measurement boundaries

- CPU: workload wall time and process CPU time are available now.
- RAM: use Windows process working set/private bytes while a long workload is
  running. Tiny integer loops do not exercise a Tk heap allocator.
- SSD: the current compiler can be observed reading source and writing build
  artifacts, but Tk has no file-I/O runtime yet. An OS-level scratch-file test
  measures the SSD, not Tk's filesystem implementation.
- GPU: there is no Tk GPU compute backend yet. Idle NVIDIA utilization is not
  a GPU benchmark.

## Initial Linux release-build observations

The release-build environment completed the scaling workload with checksums
intact. One three-run sample had approximate per-size times:

- 50M: 0.22–0.23 s
- 100M: 0.46–0.48 s
- 200M: 0.93–0.99 s
- 500M: 2.39–2.45 s

These are environment-specific measurements, not Windows results and not a
comparison with another language. The roughly proportional growth is useful
as a sanity check. Re-run on the user's Windows machine before using it as a
Windows baseline.

The native backend is still the experimental C/GCC bootstrap backend. These
numbers do not measure a Tk-owned native code generator.


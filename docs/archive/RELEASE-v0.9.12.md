# Tk v0.9.12 Release Notes

Tk v0.9.12 adds a controlled CPU benchmark target to establish a trustworthy performance baseline for the 10M, 100M and 500M recurrence workloads. It warms each executable, repeats each workload five times, and validates the expected checksum.

No runtime speed improvement is claimed in this release. The native backend is still the legacy C bootstrap plus host `cc -O2`. Under the current Tk-only rule, changing that backend is not possible until the compiler/code-generation path is implemented in Tk itself.

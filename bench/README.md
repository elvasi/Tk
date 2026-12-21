# Tk performance suite

Run from the project root after `make`.

## Commands

```sh
make benchmark          # Build and run every benchmark once
make benchmark-repeat   # Repeat the longer CPU/prime workloads five times
make benchmark-build    # Measure native-build time and executable sizes
```

On Windows/MSYS2 UCRT64, run the commands from that terminal. Use `time`
output for elapsed time, and record the compiler version, Windows version,
CPU/power mode, and whether the laptop is plugged in. Close unrelated heavy
workloads and let the machine cool between long runs when thermals change.

## Workloads

| File | Workload | Correctness check |
|---|---|---|
| `cpu_loop.tk` | 10M integer recurrence | checksum 115415679 |
| `cpu_loop_100m.tk` | 100M integer recurrence | checksum 693254419 |
| `cpu_loop_500m.tk` | 500M integer recurrence | checksum 573069638 |
| `prime_count.tk` | primes in 2..10,000 | count 1,229 |
| `prime_count_100k.tk` | primes in 2..100,000 | count 9,592 |
| `prime_count_1m.tk` | primes in 2..1,000,000 | count 78,498 |
| `cpu_function_calls.tk` | 10M calls through a Tk function | checksum 115415679 |
| `cpu_branch.tk` | branch decisions driven by changing state | checksum 115415679; branch count 3,336,185 |
| `cpu_call_stack.tk` | 10,000 recursive calls at depth 64 | checksum 1,899,847,804 |

The call/stack test measures native recursive call behavior and stack usage;
it does not exercise heap allocation. The generated optimizer may inline
ordinary helper functions, so the function workload measures the final
optimized program rather than guaranteeing a particular machine call count.

## Repeated-run method

1. Build all `.tke` files once with `make benchmark`.
2. Run `make benchmark-repeat` for five samples of each longer workload.
3. Discard the first run only when it is explicitly treated as a warm-up; do
   not silently remove slow samples. Report median, minimum and maximum.
4. Check the printed PASS marker and checksum on every run.
5. Keep startup and workload time separate where the measurement tool allows.

Do not treat one short `time` reading as a precise benchmark. On Windows,
MSYS2 `time` reports elapsed process time, while `user`/`sys` values can be
coarse or unusual for short PE processes. Prefer longer workloads and repeated
runs.

## Windows hardware profile commands

Run these in MSYS2 UCRT64 to record the machine used for the results:

```sh
powershell.exe -NoProfile -Command 'Get-CimInstance Win32_Processor | Select-Object Name,NumberOfCores,NumberOfLogicalProcessors,MaxClockSpeed'
powershell.exe -NoProfile -Command '$os=Get-CimInstance Win32_OperatingSystem; [pscustomobject]@{TotalRAM_GB=[math]::Round($os.TotalVisibleMemorySize/1MB,2);FreeRAM_GB=[math]::Round($os.FreePhysicalMemory/1MB,2)}'
powershell.exe -NoProfile -Command 'Get-PhysicalDisk | Select-Object FriendlyName,MediaType,HealthStatus,Size'
nvidia-smi --query-gpu=name,memory.total,memory.used,utilization.gpu --format=csv
```

### Windows peak RAM sample

Open a second MSYS2 terminal, paste this command first, and then start the
benchmark in the first terminal. It waits for the `.tke` process, samples it,
and prints peak working-set and private memory after it exits:

```sh
powershell.exe -NoProfile -Command '$name="cpu_loop_500m"; $seen=$false; $peakWS=0; $peakPrivate=0; $peakThreads=0; while($true){$p=Get-Process -Name $name -ErrorAction SilentlyContinue; if($p){$seen=$true; if($p.WorkingSet64 -gt $peakWS){$peakWS=$p.WorkingSet64}; if($p.PrivateMemorySize64 -gt $peakPrivate){$peakPrivate=$p.PrivateMemorySize64}; if($p.Threads.Count -gt $peakThreads){$peakThreads=$p.Threads.Count}} elseif($seen){break}; Start-Sleep -Milliseconds 50}; [pscustomobject]@{Process=$name;PeakWorkingSet_MB=[math]::Round($peakWS/1MB,2);PeakPrivate_MB=[math]::Round($peakPrivate/1MB,2);PeakThreads=$peakThreads}'
```

Change `$name` to `prime_count_1m`, `cpu_branch`, or another generated
executable's basename to sample that program instead.

### SSD activity

Run the following in a second PowerShell terminal while executing
`make benchmark-build`:

```powershell
Get-Counter '\PhysicalDisk(_Total)\Disk Read Bytes/sec','\PhysicalDisk(_Total)\Disk Write Bytes/sec' -SampleInterval 1 -MaxSamples 15
```

These counters are system-wide, not exclusive to Tk. Close other disk-heavy
applications and describe the result as system activity during a Tk build,
not exact Tk-only I/O. `make benchmark-build` separately reports build wall
time and output executable sizes.

### GPU observation

```sh
nvidia-smi --query-gpu=timestamp,utilization.gpu,memory.used --format=csv -lms 200
```

This is only an idle/activity monitor. Tk currently has no GPU compute backend,
so this suite does not claim GPU performance or GPU acceleration.

## What cannot be benchmarked as Tk features yet

The current language/runtime has no general allocator, dynamic arrays, maps,
byte buffers, file I/O API, module loader, GPU compute API, or self-hosted
compiler. Therefore this release cannot honestly report Tk heap-allocation
throughput, large-data RAM scaling, Tk file read/write throughput, or GPU
kernel performance. The compiler's source/build I/O can be observed at the
system level, but it is not a Tk standard-library filesystem benchmark.

The native backend still emits temporary C and invokes the host compiler.
Consequently native workload timings characterize the generated executable
and the host toolchain, not a fully Tk-owned machine-code backend.


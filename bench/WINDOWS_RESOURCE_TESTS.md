# Windows resource measurements (MSYS2 UCRT64)

Run from the Tk project root after `make benchmark`.

## CPU and memory identity

```bash
powershell.exe -NoProfile -Command 'Get-CimInstance Win32_Processor | Select-Object Name,NumberOfCores,NumberOfLogicalProcessors,MaxClockSpeed'
powershell.exe -NoProfile -Command '$os=Get-CimInstance Win32_OperatingSystem; [pscustomobject]@{TotalRAM_GB=[math]::Round($os.TotalVisibleMemorySize/1MB,2);FreeRAM_GB=[math]::Round($os.FreePhysicalMemory/1MB,2)}'
```

## Process RAM sampling

Start the monitor in terminal 1, then launch the workload in terminal 2.
The sample reports working set and private bytes every 100 ms.

```bash
powershell.exe -NoProfile -Command '1..120 | ForEach-Object { $p=Get-Process -Name cpu_loop_500m -ErrorAction SilentlyContinue; if ($p) { [pscustomobject]@{Time=Get-Date -Format HH:mm:ss.fff;CPU_s=[math]::Round($p.CPU,3);WorkingSet_MB=[math]::Round($p.WorkingSet64/1MB,2);Private_MB=[math]::Round($p.PrivateMemorySize64/1MB,2);Threads=$p.Threads.Count} }; Start-Sleep -Milliseconds 100 }'
```

Terminal 2:

```bash
./build/cpu_loop_500m.tke
```

## High-resolution startup aggregate

PowerShell Stopwatch measures 30 process launches as one aggregate. Run from
MSYS2 project root:

```bash
powershell.exe -NoProfile -Command '$sw=[Diagnostics.Stopwatch]::StartNew(); 1..30 | ForEach-Object { & .\build\startup.tke | Out-Null }; $sw.Stop(); [pscustomobject]@{Launches=30;Total_ms=[math]::Round($sw.Elapsed.TotalMilliseconds,3);Average_ms=[math]::Round($sw.Elapsed.TotalMilliseconds/30,3)}'
```

This includes Windows process creation and loader overhead; it is not pure Tk
runtime initialization time.

## SSD scratch-file test (OS-level only)

This creates a temporary 64 MiB file under `build`, reads it back, then removes
it. It does not test Tk file I/O, because Tk's file API is not implemented.

```bash
powershell.exe -NoProfile -Command '$p=Join-Path (Get-Location) "build\tk_io_probe.tmp"; $n=64MB; $buf=New-Object byte[] (1MB); $sw=[Diagnostics.Stopwatch]::StartNew(); $f=[IO.File]::Open($p,[IO.FileMode]::Create,[IO.FileAccess]::Write); 1..64 | ForEach-Object { $f.Write($buf,0,$buf.Length) }; $f.Flush(); $f.Dispose(); $sw.Stop(); $write=$sw.Elapsed.TotalSeconds; $sw.Restart(); $f=[IO.File]::OpenRead($p); while($f.Read($buf,0,$buf.Length) -gt 0) {}; $f.Dispose(); $sw.Stop(); $read=$sw.Elapsed.TotalSeconds; Remove-Item $p; [pscustomobject]@{Bytes=$n;Write_s=[math]::Round($write,3);Read_s=[math]::Round($read,3);Write_MB_s=[math]::Round(64/$write,1);Read_MB_s=[math]::Round(64/$read,1)}'
```

The test writes only inside the project's `build` directory and deletes its
own temporary file. Do not run it if the project directory is read-only.

## GPU observation

```bash
nvidia-smi --query-gpu=name,memory.total,memory.used,utilization.gpu --format=csv
```

This observes the GPU only. Tk v0.9.4 has no GPU compute workload or backend.


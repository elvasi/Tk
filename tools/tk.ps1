param(
    [Parameter(ValueFromRemainingArguments = $true)]
    [string[]] $TkArguments
)

$TkExe = Join-Path $PSScriptRoot "..\build\tk.exe"
if (-not (Test-Path -LiteralPath $TkExe)) {
    Write-Error "Tk bootstrap not found at $TkExe. Build it in MSYS2 UCRT64 first."
    exit 2
}

& $TkExe @TkArguments
exit $LASTEXITCODE


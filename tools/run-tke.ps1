param(
    [Parameter(Mandatory = $true, Position = 0)]
    [string] $Executable,
    [Parameter(ValueFromRemainingArguments = $true)]
    [string[]] $ProgramArguments
)

$Resolved = Resolve-Path -LiteralPath $Executable -ErrorAction Stop
if ($null -ne $ProgramArguments -and $ProgramArguments.Count -gt 0) {
    $Process = Start-Process -FilePath $Resolved.Path -ArgumentList $ProgramArguments -Wait -PassThru
} else {
    $Process = Start-Process -FilePath $Resolved.Path -Wait -PassThru
}
exit $Process.ExitCode


param(
    [string]$Root = "."
)

$ignore = @("brot_assets", "logs", "target", ".git")

function Print-Tree {
    param(
        [string]$Dir,
        [string]$Indent = "    "
    )

    $items = Get-ChildItem -Path $Dir | Where-Object { $ignore -notcontains $_.Name }

    foreach ($item in $items) {
        if ($item.PSIsContainer) {
            "$Indent$($item.Name)/"
            Print-Tree -Dir $item.FullName -Indent "$Indent    "
        } else {
            "$Indent$($item.Name)"
        }
    }
}

$rootName = (Get-Item $Root).Name
$output = "$rootName/`n" + (Print-Tree -Dir $Root | Out-String)

Write-Output $output
$output | Set-Clipboard
Write-Host "Copied to clipboard" -ForegroundColor Green

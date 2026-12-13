py -3 "$gitP4" sync
$syncScript = "$env:USERPROFILE\Scripts\Perforce\Sync-PerforceProject.ps1"
$projects = @('Engine', 'SimpleMiner', 'Doomenstein', 'Starship', 'Libra', 'MathVisualTests', 'MathUnitTests', 'NetChess3D', 'GeoDash', 'GeneralVisualTests')

foreach ($project in $projects) {
    $clonePath = Join-Path $env:USERPROFILE "$project-Git"
    Write-Host "`nSyncing $project"

    try {
        & $syncScript -ClonePath $clonePath
    } catch {
        Write-Warning "$project failed to sync. $($_.Exception.Message)"
    }
}
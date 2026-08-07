# add-path.ps1

$bin = "C:\Users\Skyhanry\Desktop\hanry\programming\Ozone\bin"

$userPath = [Environment]::GetEnvironmentVariable("Path", "User")

if ($userPath -notlike "*$bin*") {
    [Environment]::SetEnvironmentVariable(
            "Path",
            "$userPath;$bin",
            "User"
    )
    Write-Host "PATH에 등록 완료: $bin"
}
else {
    Write-Host "이미 등록되어 있음."
}
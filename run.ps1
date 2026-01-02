# run.ps1
Write-Host "当前目录: $(Get-Location)" -ForegroundColor Yellow
Write-Host "正在编译图书管理系统..." -ForegroundColor Green

# 编译
gcc main.c book.c -o program.exe

if ($LASTEXITCODE -eq 0) {
    Write-Host "编译成功！正在运行程序..." -ForegroundColor Green
    Write-Host "========================================" -ForegroundColor Cyan
    .\program.exe
} else {
    Write-Host "编译失败！" -ForegroundColor Red
    Read-Host "按 Enter 键继续..."
}
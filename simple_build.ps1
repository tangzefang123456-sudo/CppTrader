# 简单的OrderBook测试编译脚本
# 适用于Visual Studio环境

# 设置Visual Studio环境变量
if ($env:VS170COMNTOOLS) {
    $vsToolsPath = $env:VS170COMNTOOLS
} elseif ($env:VS160COMNTOOLS) {
    $vsToolsPath = $env:VS160COMNTOOLS
} else {
    Write-Host "未找到Visual Studio环境变量"
    exit 1
}

$vcVarsPath = Join-Path $vsToolsPath "..\..\VC\Auxiliary\Build\vcvars64.bat"
if (-not (Test-Path $vcVarsPath)) {
    Write-Host "未找到vcvars64.bat: $vcVarsPath"
    exit 1
}

# 调用vcvars64.bat设置环境变量
cmd /c "$vcVarsPath && powershell -ExecutionPolicy Bypass -File $PSScriptRoot\simple_build_inner.ps1"

@echo off
REM HyperMark - Windows MinGW 编译脚本
REM 使用方法：双击运行，或在命令行中执行 build.bat

echo ========================================
echo   HyperMark - Windows 编译脚本
echo ========================================
echo.

REM 检查 gcc 是否可用
where gcc >nul 2>nul
if %errorlevel% neq 0 (
    echo [错误] 未找到 gcc 编译器
    echo 请安装 MinGW 或 TDM-GCC 后重试
    echo.
    echo 下载地址：
    echo   - MinGW: https://www.mingw.org/
    echo   - TDM-GCC: https://jmeubank.github.io/tdm-gcc/
    echo.
    pause
    exit /b 1
)

echo [1/3] 编译中...
gcc -O2 -Wall -std=c99 -o hypermark.exe src\main.c src\hypermark.c -lm

if %errorlevel% neq 0 (
    echo.
    echo [错误] 编译失败！
    echo.
    pause
    exit /b 1
)

echo [2/3] 编译成功！
echo.

REM 显示版本信息
echo [3/3] 测试运行...
hypermark.exe --version
echo.

echo ========================================
echo   编译完成！
echo ========================================
echo.
echo 可执行文件：hypermark.exe
echo.
echo 使用方法：
echo   hypermark.exe 输入文件.md
echo   hypermark.exe 输入文件.md 输出文件.html
echo.
pause

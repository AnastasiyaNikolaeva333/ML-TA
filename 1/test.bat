@echo off
chcp 65001 > nul

set "PROGRAM=%~1"
set OUT="%TEMP%\out.txt"
set FAILED=0
set TOTAL=0

echo.
echo ========================================
echo [PART 1] WRITED TESTS
echo ========================================
echo.

set /a TOTAL+=1
echo 1 Test
%PROGRAM% data_test/test1.txt output.txt || goto err
fc output.txt data_test/test1-out.txt > nul
if %errorlevel% equ 0 (echo GOOD) else (echo FAILED & set /a FAILED+=1)

set /a TOTAL+=1
echo 2 Test
%PROGRAM% data_test/test2.txt output.txt || goto err
fc output.txt data_test/test2-out.txt > nul
if %errorlevel% equ 0 (echo GOOD) else (echo FAILED & set /a FAILED+=1)

set /a TOTAL+=1
echo 3 Test
%PROGRAM% data_test/test3.txt output.txt || goto err
fc output.txt data_test/test3-out.txt > nul
if %errorlevel% equ 0 (echo GOOD) else (echo FAILED & set /a FAILED+=1)

echo.
echo ========================================
echo [PART 2] GENERATED TESTS
echo ========================================
echo.

set /a TOTAL+=1
echo 6 Test
generator.exe > nul
%PROGRAM% input.txt output.txt || goto err
if %errorlevel% equ 0 (echo GOOD) else (echo FAILED & set /a FAILED+=1)

set /a TOTAL+=1
echo 7 Test
generator.exe > nul
%PROGRAM% input.txt output.txt || goto err
if %errorlevel% equ 0 (echo GOOD) else (echo FAILED & set /a FAILED+=1)

set /a TOTAL+=1
echo 8 Test
generator.exe > nul
%PROGRAM% input.txt output.txt || goto err
if %errorlevel% equ 0 (echo GOOD) else (echo FAILED & set /a FAILED+=1)

set /a TOTAL+=1
echo 9 Test
generator.exe > nul
%PROGRAM% input.txt output.txt || goto err
if %errorlevel% equ 0 (echo GOOD) else (echo FAILED & set /a FAILED+=1)

set /a TOTAL+=1
echo 10 Test
generator.exe > nul
%PROGRAM% input.txt output.txt || goto err
if %errorlevel% equ 0 (echo GOOD) else (echo FAILED & set /a FAILED+=1)

echo ========================================
echo ALL TESTS COMPLETED
echo ========================================
echo.
echo Total tests: %TOTAL%
echo Passed:      %TOTAL%
echo Failed:      %FAILED%

if %FAILED% neq 0 exit /b 0
exit /b 0

:err
echo.
echo ERROR: Test execution failed!
set /a FAILED+=1
exit /b 0
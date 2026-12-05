@echo off
REM ===========================================================================
REM Build script for Super Mario Engine (DOSBox + NASM)
REM Extract all files into your NASM folder (e.g. E:\nasm) and run inside DOSBox:
REM   build.bat   (or: nasm mario.asm -o mario.com)
REM   mario.com
REM ===========================================================================
nasm -f bin mario.asm -o MARIO.COM
if errorlevel 1 goto err
echo Build succeeded: MARIO.COM
echo Type MARIO.COM to play!
goto end
:err
echo Build failed! Make sure nasm.exe is in this folder or in PATH.
:end

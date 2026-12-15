
@echo off

pushd %~dp0\..

if NOT EXIST build mkdir build

"C:\Program Files\CMake\bin\cmake.exe" -A x64 -S . -B build

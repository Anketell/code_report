@echo off

pushd %~dp0\..

rmdir /q/s build\install
mkdir build\install

for /F %%V in (scripts\VERSION) DO (
   candle win32\install\code_report.wxs -dProductVersion=%%V -o build\install\code_report.wixobj
   light -sval build\install\code_report.wixobj -o build\install\code_report-%%V.msi
)

popd

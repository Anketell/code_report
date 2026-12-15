@echo off

pushd %~dp0\..\build

opencppcoverage ^
--modules test_coverage.exe ^
--sources code_report\src\coverage\* ^
--excluded_sources \test* ^
--excluded_sources \third-party\* ^
--export_type binary ^
--  src\coverage\test\RelWithDebInfo\test_coverage.exe

opencppcoverage ^
--modules test_fs.exe ^
--input_coverage test_coverage.cov ^
--sources code_report\win32\fs\* ^
--excluded_sources \test* ^
--excluded_sources \third-party\* ^
--export_type binary ^
--  src\fs\test\RelWithDebInfo\test_fs.exe

opencppcoverage ^
--modules test_params.exe ^
--input_coverage test_fs.cov ^
--sources code_report\win32\params\* ^
--excluded_sources \test* ^
--excluded_sources \third-party\* ^
--export_type binary ^
--  win32\params\test\RelWithDebInfo\test_params.exe

opencppcoverage ^
--modules test_template.exe ^
--input_coverage test_params.cov ^
--sources code_report\src\template\* ^
--excluded_sources \test* ^
--excluded_sources \third-party\* ^
--export_type binary ^
--  src\template\test\RelWithDebInfo\test_template.exe

opencppcoverage ^
--modules test_types.exe ^
--input_coverage test_template.cov ^
--sources code_report\src\template\* ^
--excluded_sources \test* ^
--excluded_sources \third-party\* ^
--export_type binary ^
--  src\types\test\RelWithDebInfo\test_types.exe

opencppcoverage ^
--modules test_utils.exe ^
--input_coverage test_types.cov ^
--sources code_report\src\utils\* ^
--excluded_sources \test* ^
--excluded_sources \third-party\* ^
--export_type binary ^
--  src\utils\test\RelWithDebInfo\test_utils.exe

rd /s /q code_report

code_report.exe ^
-s test_utils.cov ^
-p "Code Report" ^
-j .. ^
-r code_report

popd

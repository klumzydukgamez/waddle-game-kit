@echo off

if not exist build_out exit

cd build_out
cls

emrun --no_emrun_detect index.html

pause
cd ..
cls


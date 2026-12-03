@echo off

if not exist build mkdir build

cd build

emcmake cmake .. --fresh -G Ninja -DCMAKE_INSTALL_PREFIX="C:\Users\harri\Documents\Klumzy Duk Gamez\waddle-game-kit\build_out"
cmake --build .
cmake --install .

pause
cls

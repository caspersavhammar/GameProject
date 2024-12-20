@echo off

rmdir /s /q build
mkdir build
cd build

cmake ..
cmake --build . --config Release -j %NUMBER_OF_PROCESSORS%

cd bin\Release
copy "%USERPROFILE%\Documents\SFML-2.6.2\bin\*.dll" .
xcopy "..\..\..\..\game\assets" "assets\" /E /I /Y
xcopy "..\..\..\..\game\levels" "levels\" /E /I /Y

game.exe

cd ..\..\..

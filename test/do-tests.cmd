@echo off
rem
rem run a few tests.
rem

..\src\pfe suite

echo "Hit return to test saving dictionary images and the tetris demo."
pause

cd ..\demo
..\src\pfe -q -D tt.dic tt.app
..\src\pfe -d tt.dic

rm tt.dic
cd ..\test

@echo off

g++ .\src\cmd\repo.test.cpp .\src\repo\*.hpp -o .\out\repo.test.exe

.\out\repo.test.exe
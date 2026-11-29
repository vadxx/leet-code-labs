@echo off
set "ROOT=%~dp0"
set "BASH=C:\Program Files\Git\bin\bash.exe"
"%BASH%" "%ROOT%clangd-wrapper.sh" %*

@echo off

echo on

if "%SolutionDir%" == "" call ".\BFW_ESP32_Path.bat"

@echo off

pushd "%SolutionDir%"

echo on

call ".\Solution Items\Cmd Batches\BFW_ESP32_CreateFolders.bat"

call ".\Solution Items\Cmd Batches\BFW_ESP32_BuildArduinoCore.bat"

call ".\Solution Items\Cmd Batches\BFW_ESP32_BuildFS.bat"

call ".\Solution Items\Cmd Batches\BFW_ESP32_BuildSPI.bat"

call ".\Solution Items\Cmd Batches\BFW_ESP32_BuildSPIFFS.bat"

call ".\Solution Items\Cmd Batches\BFW_ESP32_BuildSD_MMC.bat"

call ".\Solution Items\Cmd Batches\BFW_ESP32_BuildTFT_eSPI.bat"

@echo off

popd

echo on

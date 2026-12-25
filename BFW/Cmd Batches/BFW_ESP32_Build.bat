@echo off

echo on

if "%SolutionDir%" == "" call "..\..\Solution Items\Cmd Batches\BFW_ESP32_Path.bat"

@echo off

pushd "%SolutionDir%"

if not exist ".\Solution Items\Dependencies\ArduinoCore\Lib\ArduinoCore.a" call ".\Solution Items\Cmd Batches\BFW_ESP32_BuildArduinoCore.bat"
if not exist ".\Solution Items\Dependencies\FS\Lib\FS.a" call ".\Solution Items\Cmd Batches\BFW_ESP32_BuildFS.bat"
if not exist ".\Solution Items\Dependencies\SPI\Lib\SPI.a" call ".\Solution Items\Cmd Batches\BFW_ESP32_BuildSPI.bat"
if not exist ".\Solution Items\Dependencies\SPIFFS\Lib\SPIFFS.a" call ".\Solution Items\Cmd Batches\BFW_ESP32_BuildSPIFFS.bat"
if not exist ".\Solution Items\Dependencies\SD_MMC\Lib\SD_MMC.a" call ".\Solution Items\Cmd Batches\BFW_ESP32_BuildSD_MMC.bat"
if not exist ".\Solution Items\Dependencies\TFT_eSPI\Lib\TFT_eSPI.a" call ".\Solution Items\Cmd Batches\BFW_ESP32_BuildTFT_eSPI.bat"

set Compiler=xtensa-esp32s3-elf-g++
set Linker=xtensa-esp32s3-elf-ar
set Files=BFW_Assets BFW_Assets_Images BFW_Assets_ScriptLib BFW_Assets_ShaderProgram BFW_Assets_Sounds BFW_Assets_TextureAtlas BFW_Assets_WaveFront BFW_Assets_Web BFW_Cryptography BFW_Debug BFW_ECS BFW_EntryPoint BFW_Graphics BFW_GUI BFW_GUID BFW_Input BFW_Log BFW_Math BFW_Math_Matrix BFW_Math_Quaternion BFW_Math_Random BFW_Math_Vector BFW_MultiProcessing BFW_Rasterizer BFW_Renderer BFW_RunTime BFW_String BFW_Time
set Headers=BFW BFW_Animation BFW_Assets BFW_Cryptography BFW_Debug BFW_Dependencies BFW_ECS BFW_Graphics BFW_GUI BFW_GUID BFW_Heap BFW_Input BFW_Log BFW_Macros BFW_Math BFW_MultiProcessing BFW_Rasterizer BFW_Rasterizer_Storage BFW_Renderer BFW_Resources BFW_RunTime BFW_SmartPointers BFW_String BFW_Templates BFW_Time BFW_Trie BFW_Vector BFW_WinTargetVer
set CompileFlags=-DBFW_ESP32_PLATFORM -DBFW_LITTLE_ENDIAN -DBFW_BUILD_STATIC -DBFW_X86 -std=c++20 -w -Os -Werror=return-type \"@%ESPPack%tools\esp32s3-libs\%ArduLibVer%\flags\cpp_flags\" -DF_CPU=240000000L -DARDUINO=10607 -DARDUINO_ESP32S3_DEV -DARDUINO_ARCH_ESP32 -DARDUINO_BOARD=\\\"ESP32S3_DEV\\\" -DARDUINO_VARIANT=\\\"esp32s3\\\" -DARDUINO_PARTITION_huge_app -DARDUINO_HOST_OS=\\\"windows\\\" -DARDUINO_FQBN=\\\"esp32:esp32:esp32s3:UploadSpeed=921600,USBMode=hwcdc,CDCOnBoot=cdc,MSCOnBoot=default,DFUOnBoot=dfu,UploadMode=default,CPUFreq=240,FlashMode=qio,FlashSize=16M,PartitionScheme=huge_app,DebugLevel=none,PSRAM=opi,LoopCore=1,EventsCore=1,EraseFlash=none,JTAGAdapter=builtin,ZigbeeMode=default\\\" -DESP32=ESP32 -DCORE_DEBUG_LEVEL=0 -DARDUINO_RUNNING_CORE=1 -DARDUINO_EVENT_RUNNING_CORE=1 -DBOARD_HAS_PSRAM -DARDUINO_USB_MODE=1 -DARDUINO_USB_CDC_ON_BOOT=1 -DARDUINO_USB_MSC_ON_BOOT=0 -DARDUINO_USB_DFU_ON_BOOT=1 \"@%ESPPack%tools\esp32s3-libs\%ArduLibVer%\flags\defines\" -iprefix \"%ESPPack%tools\esp32s3-libs\%ArduLibVer%\include\\\\\" \"@%ESPPack%tools\esp32s3-libs\%ArduLibVer%\flags\includes\" \"-I%ESPPack%tools\esp32s3-libs\%ArduLibVer%\qio_opi\include\\\\\" \"-I%ESPPack%hardware\esp32\%ArduLibVer%\cores\esp32\\\\\" \"-I%ESPPack%hardware\esp32\%ArduLibVer%\variants\esp32s3\\\\\" \"-I%ESPPack%hardware\esp32\%ArduLibVer%\libraries\FS\src\\\\\" \"-I%ESPPack%hardware\esp32\%ArduLibVer%\libraries\SPI\src\\\\\" \"-I%ESPPack%hardware\esp32\%ArduLibVer%\libraries\SPIFFS\src\\\\\" \"-I%ESPPack%hardware\esp32\%ArduLibVer%\libraries\SD_MMC\src\\\\\" \"-I%USERPROFILE%\Documents\Arduino\libraries\TFT_eSPI\\\\\"

if "%Configuration%" == "Debug" set CompileFlags=%CompileFlags% -DBFW_DEBUG
if "%Configuration%" == "Release" set CompileFlags=%CompileFlags%

if not exist ".\Binaries\BFW_STATIC\ESP32\%Configuration%\" mkdir ".\Binaries\BFW_STATIC\ESP32\%Configuration%\"
if not exist ".\Objects\BFW_STATIC\ESP32\%Configuration%\" mkdir ".\Objects\BFW_STATIC\ESP32\%Configuration%\"

echo on

"C:\Windows\System32\WindowsPowerShell\v1.0\powershell.exe" -NoLogo -NoProfile -ExecutionPolicy Bypass -File ".\BFW\Cmd Batches\BFW_ESP32_Build.ps1" -Compiler "%Compiler%" -CompileFlags "%CompileFlags%" -Files "%Files%" -Headers "%Headers%" -Configuration "%Configuration%"

@echo off

setlocal enabledelayedexpansion

for %%i in (%Files%) do (
	set AllObj=!AllObj! ".\Objects\BFW_STATIC\ESP32\%Configuration%\%%i.o"
)

set Link=

if not exist ".\Binaries\BFW_STATIC\ESP32\%Configuration%\BFW_STATIC.a" (
	set Link=true
) else (
	for %%i in (".\Binaries\BFW_STATIC\ESP32\%Configuration%\BFW_STATIC.a") do (
		set LibTime=%%~ti
	)
	for %%i in (%AllObj%) do (
		if exist %%i if "!LibTime!" LSS "%%~ti" set Link=true
	)
	set LibTime=
)

setlocal disabledelayedexpansion

echo on

if "%Link%" == "true" for %%i in (%Files%) do (
	%Linker% rcs ".\Binaries\BFW_STATIC\ESP32\%Configuration%\BFW_STATIC.a" ".\Objects\BFW_STATIC\ESP32\%Configuration%\%%i.o"
)

@echo off

set Link=
set Compiler=
set Linker=
set Files=
set CompileFlags=

popd

echo on

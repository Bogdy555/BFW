param
(
	[string] $ESPPack,
	[string] $ArduLibVer,
	[string] $Compiler,
	[string] $CompileFlags,
	[string[]] $Files
)

$Files = $Files[0] -split ' '

$CurrentDir = Get-Location

$Jobs= @()

foreach ($File in $Files)
{
	$Jobs += Start-Job -ScriptBlock {
		param
		(
			$ESPPack, $ArduLibVer, $Compiler, $CompileFlags, $File, $CurrentDir
		)
		Set-Location $CurrentDir
		$Command = $Compiler
		$Command += ' '
		$Command += $CompileFlags
		$Command += ' -c "'
		$Command += $env:USERPROFILE
		$Command += '\Documents\Arduino\libraries\TFT_eSPI\'
		$Command += $File
		$Command += '.cpp" -o ".\Solution Items\Dependencies\TFT_eSPI\Lib\'
		$Command += $File
		$Command += '.o"'
		& cmd /c $Command
	} -ArgumentList $ESPPack, $ArduLibVer, $Compiler, $CompileFlags, $File, $CurrentDir
}

$Jobs | Receive-Job -Wait

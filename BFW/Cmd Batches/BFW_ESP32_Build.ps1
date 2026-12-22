param
(
	[string] $Compiler,
	[string] $CompileFlags,
	[string[]] $Files,
	[string[]] $Headers,
	[string] $Configuration
)

$Files = $Files[0] -split ' '
$Headers = $Headers[0] -split ' '

$CurrentDir = Get-Location

$Jobs= @()

foreach ($File in $Files)
{
	$Jobs += Start-Job -ScriptBlock {
		param
		(
			$Compiler, $CompileFlags, $Configuration, $File, $Headers, $CurrentDir
		)

		Set-Location $CurrentDir

		$Compile = $false

		if (!(Test-Path ('.\Objects\BFW_STATIC\ESP32\' + $Configuration + '\' + $File + '.o')))
		{
			$Compile = $true
		}
		else
		{
			if ((Get-Item ('.\BFW\Sources\' + $File + '.cpp')).LastWriteTimeUtc -gt (Get-Item ('.\Objects\BFW_STATIC\ESP32\' + $Configuration + '\' + $File + '.o')).LastWriteTimeUtc)
			{
				$Compile = $true
			}

			foreach ($Header in $Headers)
			{
				if ((Get-Item ('.\BFW\Headers\' + $Header + '.hpp')).LastWriteTimeUtc -gt (Get-Item ('.\Objects\BFW_STATIC\ESP32\' + $Configuration + '\' + $File + '.o')).LastWriteTimeUtc)
				{
					$Compile = $true
				}
			}
		}

		if ($Compile)
		{
			$Command = $Compiler
			$Command += ' '
			$Command += $CompileFlags
			$Command += ' -c ".\BFW\Sources\'
			$Command += $File
			$Command += '.cpp" -o ".\Objects\BFW_STATIC\ESP32\'
			$Command += $Configuration
			$Command += '\'
			$Command += $File
			$Command += '.o"'
			& cmd /c $Command
		}
		else
		{
			Write-Host ('Compilation skipped for "' + $File + '.cpp"!')
		}
	} -ArgumentList $Compiler, $CompileFlags, $Configuration, $File, $Headers, $CurrentDir
}

$Jobs | Receive-Job -Wait

# build.ps1
# CertificatePath and Password is only required for external modules
# It must fulfill the requirements impose by the Add-AppDevPackage.ps1 script
# Certificates must use a private key (e.g. .pfx) protected with a password
# in order to be installed by normal users.
Param(
    [ValidateSet("Debug", "Release", "RelWithDebInfo")]
    [Parameter(ParameterSetName = "Normal")]
    [Parameter(ParameterSetName = "External")]
    [String]$Config="Debug",

    [ValidateSet("x64", "Win32", "ARM")]
    [Parameter(ParameterSetName = "Normal")]
    [Parameter(ParameterSetName = "External")]
    [String]$Platform="x64",

    [Parameter(ParameterSetName = "Normal")]
    [Parameter(ParameterSetName = "External")]
    [Switch]$OutProc = $false,

    [Parameter(ParameterSetName = "External")]
    [Switch]$External = $false,

    [Parameter(Mandatory, ParameterSetName = "External")]
    [String]$CertificatePath = $null,

    [Parameter(Mandatory, ParameterSetName = "External")]
    [String]$CertificatePassword = $null
)

$ErrorActionPreference = "Stop"

if(-not (Get-Command msbuild -ErrorAction SilentlyContinue))
{
    $vswhere = "${Env:ProgramFiles(x86)}\Microsoft Visual Studio\Installer\vswhere.exe";
    & $vswhere -find **/Microsoft.VisualStudio.DevShell.dll | Import-Module;
    Enter-VsDevShell -SetDefaultWindowTitle -InstallPath (& $vswhere -property installationPath) -StartInPath $pwd -Arch amd64 -HostArch amd64
}
if ($pwd.Path -notmatch "Samples.CppWinRTComponent.cppwinrt")
{
    cd C:/localrepos/Windows-universal-samples/Samples/CppWinRTComponent/cppwinrt
}

$type = if ($OutProc) { "-p:OutOfProcessComponent=true" } else { "" }
$package = if ($External) { "-p:ExternalServer=true" } else { "" }
$cpath = if ($External) { "-p:PackageCertificateKeyFile=$CertificatePath" } else { "" }
$cpass = if ($External) { "-p:PackageCertificatePassword=$CertificatePassword" } else { "" }
msbuild -p:Platform=$Platform -p:Configuration=$config -p:RestorePackagesConfig=true $type $package $cpath $cpass -t:"Restore;Build" CppWinRTComponent.slnx

if (-not (Test-Path $Env:TMP/Execute-AppxRecipe.ps1))
{
    iwr -Uri https://gist.githubusercontent.com/MiguelBarro/6c993b519e1b2a0c2406357194f66489/raw/1d7a20861e43a07fbd501eb01971058730cb7756/Execute-AppxRecipe.ps1 -OutFile $Env:TMP/Execute-AppxRecipe.ps1
}

# registering C++/CX client
$params = @{
    AppxRecipePath = "$PSScriptRoot/$Platform/$config/CppWinRTComponent_client_cpp/CppWinRTComponent_client_cpp.build.appxrecipe"
    LayoutPath = "$PSScriptRoot/$Platform/$config/CppWinRTComponent_client_cpp/AppX"
    Force = $true
}
& $env:TMP/Execute-AppxRecipe.ps1 @params
pushd $params.LayoutPath
Add-AppxPackage -Register AppxManifest.xml
popd

# registering C++/WinRT client
$params = @{
    AppxRecipePath = "$PSScriptRoot/$Platform/$config/CppWinRTComponent_client_cppwinrt/CppWinRTComponent_client_cppwinrt.build.appxrecipe"
    LayoutPath = "$PSScriptRoot/$Platform/$config/CppWinRTComponent_client_cppwinrt/AppX"
    Force = $true
}
& $env:TMP/Execute-AppxRecipe.ps1 @params
pushd $params.LayoutPath
Add-AppxPackage -Register AppxManifest.xml
popd

# $publisherid = (Get-AppxPackage Microsoft.SDKSamples.CppWinRTComponent*).PublisherId | select -First 1
# # C++/CX client
# cdbx64 -plmPackage Microsoft.SDKSamples.CppWinRTComponent.CPP_1.0.0.0_x64__$publisherid -plmApp Microsoft.SDKSamples.CppWinRTComponent.CPP
# explorer.exe shell:appsFolder\Microsoft.SDKSamples.CppWinRTComponent.CPP_$publisherid!Microsoft.SDKSamples.CppWinRTComponent.CPP
# start shell:appsFolder\Microsoft.SDKSamples.CppWinRTComponent.CPP_$publisherid!Microsoft.SDKSamples.CppWinRTComponent.CPP
# Start-Process shell:appsFolder\Microsoft.SDKSamples.CppWinRTComponent.CPP_$publisherid!Microsoft.SDKSamples.CppWinRTComponent.CPP
# # C++/WinRT client
# cdbx64 -plmPackage Microsoft.SDKSamples.CppWinRTComponent.CPPWINRT_1.0.0.0_x64__$publisherid -plmApp Microsoft.SDKSamples.CppWinRTComponent.CPPWINRT
# explorer.exe shell:appsFolder\Microsoft.SDKSamples.CppWinRTComponent.CPPWINRT_$publisherid!Microsoft.SDKSamples.CppWinRTComponent.CPPWINRT
# start shell:appsFolder\Microsoft.SDKSamples.CppWinRTComponent.CPPWINRT_$publisherid!Microsoft.SDKSamples.CppWinRTComponent.CPPWINRT
# Start-Process shell:appsFolder\Microsoft.SDKSamples.CppWinRTComponent.CPPWINRT_$publisherid!Microsoft.SDKSamples.CppWinRTComponent.CPPWINRT

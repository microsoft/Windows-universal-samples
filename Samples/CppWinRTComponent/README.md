---
page_type: sample
languages:
- cppwinrt
products:
- windows
- windows-uwp
urlFragment: CppWinRTComponent
extendedZipContent:
- path: SharedContent
  target: SharedContent
- path: LICENSE
  target: LICENSE
description: "Shows how to create an in-process or out-of-process component in C++ using C++/WinRT and consume it from C++/WinRT."
---

<!---
   category: PlatformArchitecture
  samplefwlink: http://go.microsoft.com/fwlink/p/?LinkId=620630
--->

# C++/WinRT component authoring sample

Shows how to create an in-process or out-of-process component in C++ using C++/WinRT and consume it from C++/WinRT.

**Note:** The Windows Universal Samples require Visual Studio to build and Windows 10 to run.
 
For information about Windows 10 development, see the [Windows Dev Center](http://go.microsoft.com/fwlink/?LinkID=532421).

For information about Microsoft Visual Studio and the tools for developing Windows apps, see [Visual Studio](http://go.microsoft.com/fwlink/?LinkID=532422).

## Motivation

This example demonstrates that RPC proxy and stub generation is no longer required for Windows Runtime components:

+ Out-of-process components (`.exe`) are marshaled automatically through *Metadata-Based Marshaling*, also known as
  [MBM](https://blogs.windows.com/windowsdeveloper/2017/07/06/calling-winrt-components-win32-process-via-desktop-bridge).

+ In-process components (`.dll`) do not require marshaling (and do not use MBM) because they are expected to be
  [agile](https://learn.microsoft.com/en-us/windows/apps/develop/cpp-winrt/agile-objects).
  Components that cannot be agile, such as components that deal with STA UI objects, require a custom marshaler
  supplied through a custom proxy/stub.

  This differs from the traditional COM model, in which marshaling used registered `.tlb` libraries
  (the equivalent of modern `.winmd` files) for both in-process and out-of-process components.

  Microsoft encourages developers to create agile components whenever possible. Components that cannot be agile
  require a custom marshaler (as a penalty?). The proxy/stub code can be generated automatically by `midlrt.exe`.

### Related Samples

* [WRLInProcessWinRTComponent](/Samples/WRLInProcessWinRTComponent) contains an in-process Windows Runtime component
  written in C++ using the Windows Runtime C++ Template Library (WRL).
* [WRLOutOfProcessWinRTComponent](/Samples/WRLOutOfProcessWinRTComponent) contains an out-of-process Windows Runtime
  component written in C++ using the Windows Runtime C++ Template Library (WRL).
* [LinguisticServices](/Samples/LinguisticServices/) contains an in-process Windows Runtime component written in C++/WinRT.

## System requirements

**Client:** Windows 10

**Server:** Windows Server 2016 Technical Preview

**Phone:** Windows 10

## Build the sample

1. Clone or download the sample repository to your local machine.

2. The `build.ps1` script builds the sample and registers the component. It also builds and registers the clients
   that consume the component. The script accepts the following options:
   + `Config`: `Debug`, `Release`, or `RelWithDebInfo`. The default is `Debug`.
   + `OutProc`: A switch that specifies whether the component is a `.dll` or `.exe`. When omitted, the component is a `.dll`.
   + `External`: A switch that specifies whether the component is a
     [Framework package](https://learn.microsoft.com/en-us/windows/apps/desktop/modernize/framework-packages/framework-packages-overview).
     Framework packages are independent of the client package and can be used by multiple clients.
     When omitted, the component is included in the client package.
   The `External` switch requires two additional parameters:
   + `CertificatePath`: The path to the certificate used to sign the component package. The certificate must
     include the private key (e.g. a `.pfx` file).
   + `CertificatePassword`: The password used to access the private key in the certificate file.

   The certificate must meet the following constraints: it must be a code-signing certificate, use the leaf-certificate
   extension, and have a subject that matches the package publisher.

   For this example, you can generate a certificate from an elevated PowerShell prompt with:
   ```powershell
   > $cert = New-SelfSignedCertificate `
       -FriendlyName UWP_Samples `
       -Type CodeSigningCert `
       -TextExtension '2.5.29.19={text}CA=0' `
       -Subject "CN=Microsoft Corporation, O=Microsoft Corporation, L=Redmond, S=Washington, C=US" `
       -CertStoreLocation "Cert:\CurrentUser\My" `
       -KeyExportPolicy Exportable `
       -Provider "Microsoft Enhanced RSA and AES Cryptographic Provider"
   ```
   Export the certificate with:
   ```powershell
    > $password = ConvertTo-SecureString "top-secret" -AsPlainText -Force
    > Export-PfxCertificate -Cert $cert -FilePath DevCert.pfx -Password $password
   ```
   Import the certificate into the Trusted People store with:
   ```powershell
    > Import-PfxCertificate -CertStoreLocation Cert:\LocalMachine\TrustedPeople -FilePath ./DevCert.pfx -Password $password
   ``` 
   Then build it as follows:
   ```powershell
   # In-process component (`.dll`) that shares a package with the client
   > .\build.ps1
   # Out-of-process component (`.exe`) that shares a package with the client
   > .\build.ps1 -OutProc
   # In-process component (`.dll`) that uses an independent Framework package
   > .\build.ps1 -External -CertificatePath DevCert.pfx -CertificatePassword top-secret
   # Out-of-process component (`.exe`) that uses an independent Framework package
   > .\build.ps1 -OutProc -External -CertificatePath DevCert.pfx -CertificatePassword top-secret
   ```

If you build directly in Visual Studio, use the
[Property Manager](https://learn.microsoft.com/en-us/cpp/build/create-reusable-property-configurations?view=msvc-180)
to specify the deployment options (`Out-of-process Server`, `External Server`, `Certificate Path`,
and `Certificate Password`) for the component project.
Otherwise, the settings will not be shared between the server and client projects.


> [!NOTE]
> Only [UWP framework packages](https://learn.microsoft.com/en-us/windows/apps/desktop/modernize/framework-packages/framework-packages-overview)
> can be activated by other UWP apps. A server must be packaged as a *framework package* to be activated by a client
> outside its own package. The `External` switch in the `build.ps1` script, or the `External Server` option in the
> IDE property sheet, builds the component as a *framework package*. The `AppxManifest.xml` file of a *framework
> package* has the `Framework` attribute set to `true` in the `<Package>` element and cannot declare dependencies
> on other packages.

## Run the sample

From a PowerShell prompt:
```powershell
> $publisherid = (Get-AppxPackage Microsoft.SDKSamples.CppWinRTComponent.CPP).PublisherId
# C++/CX client
> Start-Process shell:appsFolder\Microsoft.SDKSamples.CppWinRTComponent.CPP_$publisherid!Microsoft.SDKSamples.CppWinRTComponent.CPP
# C++/WinRT client
> Start-Process shell:appsFolder\Microsoft.SDKSamples.CppWinRTComponent.CPPWINRT_$publisherid!Microsoft.SDKSamples.CppWinRTComponent.CPPWINRT
```

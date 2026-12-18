#include "pch.h"
#include "WRLInProcessWinRTComponent.CustomExceptionWRL.h"
#include "WRLInProcessWinRTComponent.CustomExceptionWRL.g.cpp"

using namespace Microsoft::WRL;
using namespace Microsoft::WRL::Wrappers;

namespace winrt::SDKTemplate::WRLInProcessWinRTComponent::implementation
{
    CustomExceptionWRL::CustomExceptionWRL()
    {
        InitializeComponent();
    }

    void CustomExceptionWRL::Start_Click(
        winrt::Windows::Foundation::IInspectable const&,
        winrt::Windows::UI::Xaml::RoutedEventArgs const&)
    {
        ComPtr<ABI::Microsoft::SDKSamples::Kitchen::IOven> myOven;
        HRESULT hr = ABI::Windows::Foundation::ActivateInstance(HStringReference(
            RuntimeClass_Microsoft_SDKSamples_Kitchen_Oven).Get(), &myOven);
        if (SUCCEEDED(hr))
        {
            // Intentionally pass an invalid value
            hr = myOven->ConfigurePreheatTemperature((ABI::Microsoft::SDKSamples::Kitchen::OvenTemperature)5);
            if (hr == E_INVALIDARG)
            {
                CustomExceptionWRLOutput().Text(CustomExceptionWRLOutput().Text()
                        + L"Error handled. Please attach a debugger and enable first chance native exceptions to view exception details.\n");
            }
        }
    }
}

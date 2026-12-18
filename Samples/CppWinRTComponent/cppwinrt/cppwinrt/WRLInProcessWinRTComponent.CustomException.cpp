#include "pch.h"
#include "WRLInProcessWinRTComponent.CustomException.h"
#include "WRLInProcessWinRTComponent.CustomException.g.cpp"

namespace winrt::SDKTemplate::WRLInProcessWinRTComponent::implementation
{
    CustomException::CustomException()
    {
        InitializeComponent();
    }

    void CustomException::Start_Click(
        winrt::Windows::Foundation::IInspectable const&,
        winrt::Windows::UI::Xaml::RoutedEventArgs const&)
    {
        // Component Creation
        auto myOven = winrt::Microsoft::SDKSamples::Kitchen::Oven({ 1,1,1 });

        try
        {
            // Intentionally pass an invalid value
            myOven.ConfigurePreheatTemperature(static_cast<winrt::Microsoft::SDKSamples::Kitchen::OvenTemperature>(5));
        }
        catch (winrt::hresult_invalid_argument const&)
        {
            CustomExceptionOutput().Text(L"Exception caught. Please attach a debugger and enable first chance native exceptions to view exception details.\n");
        }
    }
}

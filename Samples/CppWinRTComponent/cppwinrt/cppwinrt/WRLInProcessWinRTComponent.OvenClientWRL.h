#pragma once
#include "WRLInProcessWinRTComponent.OvenClientWRL.g.h"

#include "MainPage.h"

#include "../Server/Microsoft.SDKSamples.Kitchen.h"

namespace winrt::SDKTemplate::WRLInProcessWinRTComponent::implementation
{
    struct OvenClientWRL : OvenClientWRLT<OvenClientWRL>
    {
        OvenClientWRL();

        void Start_Click(
            winrt::Windows::Foundation::IInspectable const& sender,
            winrt::Windows::UI::Xaml::RoutedEventArgs const& e);

        SDKTemplate::MainPage rootPage{ MainPage::Current() };
        // This scenario uses the Oven as an event source so its lifetime must be maintained
        ::Microsoft::WRL::ComPtr<ABI::Microsoft::SDKSamples::Kitchen::IOven> _myOven;
    };
}
namespace winrt::SDKTemplate::WRLInProcessWinRTComponent::factory_implementation
{
    struct OvenClientWRL : OvenClientWRLT<OvenClientWRL, implementation::OvenClientWRL>
    {
    };
}
